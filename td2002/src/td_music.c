/* See td_music.h. The game keeps playing music its own way: it opens one of
 * its songs, and each 8 KB block it would decode is asked from tdm_fill
 * instead. So volume, pause and fades stay the game's. Windows' Media
 * Foundation decodes on a thread of its own, a few seconds ahead. */
#include "td_music.h"

#define COBJMACROS
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <propsys.h>
#include <shobjidl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL_audio.h>

#define RATE 44100
#define FRAME 4u
#define RING (1u << 19)                 /* 3 s                               */
#define SONGS_MAX 5000

struct song { wchar_t path[520]; };
struct mark { int on, index; uint64_t at; struct tdm_song info; };

static CRITICAL_SECTION s_lock;
static INIT_ONCE s_once = INIT_ONCE_STATIC_INIT;
static HANDLE s_wake;
static struct song *s_song;
static int s_n, s_custom, s_index, s_known;
static LONG s_gen;                      /* one more at every tdm_play        */
static uint8_t s_ring[RING];
static uint64_t s_rd, s_wr;
static struct mark s_mark;              /* where the next song starts        */
static struct tdm_song s_info;

static DWORD WINAPI worker(void *unused);

static BOOL CALLBACK set_up(INIT_ONCE *o, void *p, void **c)
{
    (void)o; (void)p; (void)c;
    InitializeCriticalSection(&s_lock);
    s_wake = CreateEventW(NULL, FALSE, FALSE, NULL);
    return TRUE;
}

static void lock(void)
{
    InitOnceExecuteOnce(&s_once, set_up, NULL, NULL);
    EnterCriticalSection(&s_lock);
}

static void unlock(void) { LeaveCriticalSection(&s_lock); }

/* ── The folder ─────────────────────────────────────────────────────────── */

static int by_path(const void *a, const void *b)
{
    return CompareStringEx(LOCALE_NAME_USER_DEFAULT, NORM_IGNORECASE | SORT_DIGITSASNUMBERS,
                           ((const struct song *)a)->path, -1, ((const struct song *)b)->path, -1,
                           NULL, NULL, 0) - CSTR_EQUAL;
}

static int is_song(const wchar_t *name)
{
    static const wchar_t *const ext[] = { L".mp3", L".m4a", L".aac", L".mp4", L".flac", L".wav", L".wma",
                                          L".ogg", L".oga", L".opus" };
    const wchar_t *dot = wcsrchr(name, L'.');
    size_t i;

    for (i = 0; dot && i < sizeof ext / sizeof ext[0]; i++)
        if (!_wcsicmp(dot, ext[i]))
            return 1;
    return 0;
}

static void look(const wchar_t *dir, int deep, struct song **l, int *n, int *room)
{
    WIN32_FIND_DATAW f;
    wchar_t p[520];
    HANDLE h;

    if (wcslen(dir) > 500)
        return;
    _snwprintf_s(p, 520, _TRUNCATE, L"%ls\\*", dir);
    if ((h = FindFirstFileW(p, &f)) == INVALID_HANDLE_VALUE)
        return;
    do {
        if (f.cFileName[0] == L'.' || wcslen(dir) + wcslen(f.cFileName) > 510)
            continue;
        _snwprintf_s(p, 520, _TRUNCATE, L"%ls\\%ls", dir, f.cFileName);
        if (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (deep < 4)
                look(p, deep + 1, l, n, room);
        } else if (is_song(f.cFileName) && *n < SONGS_MAX) {
            if (*n == *room) {
                int r = *room ? *room * 2 : 64;
                struct song *g = realloc(*l, (size_t)r * sizeof *g);

                if (!g)
                    break;
                *l = g;
                *room = r;
            }
            wcscpy((*l)[(*n)++].path, p);
        }
    } while (FindNextFileW(h, &f));
    FindClose(h);
}

int tdm_scan(void)
{
    static int told = -1;
    wchar_t dir[520], *cut;
    struct song *l = NULL, *old;
    DWORD k;
    int n = 0, room = 0;

    k = GetEnvironmentVariableW(L"TD_MUSIC_DIR", dir, 500);
    if (!k || k >= 500) {
        k = GetModuleFileNameW(NULL, dir, 500);
        if (!k || k >= 500 || !(cut = wcsrchr(dir, L'\\')))
            return tdm_count();
        wcscpy(cut + 1, L"Custom Music");
    }
    CreateDirectoryW(dir, NULL);
    look(dir, 0, &l, &n, &room);
    if (n)
        qsort(l, (size_t)n, sizeof *l, by_path);
    lock();
    old = s_song;
    s_song = l;
    s_n = n;
    s_known = 1;
    unlock();
    free(old);
    if (told != n)
        fprintf(stderr, "[MUSIC] %d songs in Custom Music\n", n);
    told = n;
    return n;
}

int tdm_count(void)
{
    int n, known;

    lock();
    n = s_n;
    known = s_known;
    unlock();
    return known ? n : tdm_scan();
}

/* ── What to write about a song ─────────────────────────────────────────── */

/* The game's letters are the plain ones: accents go, what is left over too. */
static void plain(const wchar_t *w, char *out, size_t room)
{
    static const struct { wchar_t w; const char *s; } k[] = {   /* the game's fonts lack these */
        { L'&', "and" }, { L'[', "(" }, { L']', ")" }, { L'{', "(" }, { L'}', ")" }, { L'+', "and" },
        { L'=', "-" }, { L'~', "-" }, { L'`', "'" }, { L'#', "" }, { L'^', "" },
        { 0xDF, "ss" }, { 0xC6, "AE" }, { 0xE6, "ae" }, { 0xD8, "O" }, { 0xF8, "o" }, { 0x141, "L" }, { 0x142, "l" },
        { 0x110, "D" }, { 0x111, "d" }, { 0x152, "OE" }, { 0x153, "oe" }, { 0x131, "i" }, { 0x2018, "'" },
        { 0x2019, "'" }, { 0x201C, "\"" }, { 0x201D, "\"" }, { 0x2013, "-" }, { 0x2014, "-" }, { 0x2026, "..." } };
    wchar_t d[400];
    size_t n = 0, i, j;

    out[0] = 0;
    if (!w || !FoldStringW(MAP_COMPOSITE, w, -1, d, 400))
        return;
    for (i = 0; d[i]; i++) {
        char one[2] = { (char)d[i], 0 };
        const char *s = d[i] == L'%' ? "" : d[i] >= 32 && d[i] < 127 && !wcschr(L"&[]{}+=~`#^", d[i]) ? one : NULL;

        for (j = 0; !s && j < sizeof k / sizeof k[0]; j++)
            if (k[j].w == d[i])
                s = k[j].s;
        if (!s || (s[0] == ' ' && (!n || out[n - 1] == ' ')) || n + strlen(s) >= room)
            continue;
        strcpy(out + n, s);
        n += strlen(s);
    }
    while (n && out[n - 1] == ' ')
        out[--n] = 0;
}

/* "01 - Artist - Title.mp3" */
static void from_name(const wchar_t *path, struct tdm_song *s)
{
    const wchar_t *name = wcsrchr(path, L'\\');
    wchar_t w[400], *t = w, *cut;

    memset(s, 0, sizeof *s);
    wcsncpy_s(w, 400, name ? name + 1 : path, _TRUNCATE);
    if ((cut = wcsrchr(w, L'.')))
        *cut = 0;
    for (cut = w; *cut; cut++)
        if (*cut == L'_')
            *cut = L' ';
    for (cut = w; *cut >= L'0' && *cut <= L'9'; cut++)
        ;
    if (cut > w && cut - w <= 3 && (*cut == L'.' || *cut == L' ' || *cut == L'-')) {
        while (*cut == L'.' || *cut == L' ' || *cut == L'-')
            cut++;
        if (*cut)
            t = cut;
    }
    if ((cut = wcsstr(t, L" - "))) {
        *cut = 0;
        plain(t, s->artist, sizeof s->artist);
        t = cut + 3;
    }
    plain(t, s->title, sizeof s->title);
    if (!s->title[0])
        strcpy(s->title, "Unknown title");
}

static void tag(IPropertyStore *ps, const GUID *set, DWORD id, char *out, size_t room)
{
    PROPERTYKEY key = { *set, id };
    PROPVARIANT v;
    char b[96];

    memset(&v, 0, sizeof v);
    if (FAILED(IPropertyStore_GetValue(ps, &key, &v)))
        return;
    b[0] = 0;
    if (v.vt == VT_LPWSTR)
        plain(v.pwszVal, b, sizeof b);
    else if (v.vt == (VT_VECTOR | VT_LPWSTR) && v.calpwstr.cElems)
        plain(v.calpwstr.pElems[0], b, sizeof b);
    if (b[0])
        strcpy_s(out, room, b);
    PropVariantClear(&v);
}

static void from_tags(const wchar_t *path, struct tdm_song *s)
{
    static const GUID ps_id = { 0x886d8eeb, 0x8cf2, 0x4446, { 0x8d, 0x02, 0xcd, 0xba, 0x1d, 0xbd, 0xcf, 0x99 } };
    static const GUID text = { 0xf29f85e0, 0x4ff9, 0x1068, { 0xab, 0x91, 0x08, 0x00, 0x2b, 0x27, 0xb3, 0xd9 } };
    static const GUID music = { 0x56a3372e, 0xce9c, 0x11d2, { 0x9f, 0x0e, 0x00, 0x60, 0x97, 0xc6, 0x86, 0xf6 } };
    typedef HRESULT (WINAPI *open_fn)(PCWSTR, IBindCtx *, GETPROPERTYSTOREFLAGS, REFIID, void **);
    HMODULE h = LoadLibraryW(L"shell32.dll");
    open_fn open = h ? (open_fn)(void *)GetProcAddress(h, "SHGetPropertyStoreFromParsingName") : NULL;
    IPropertyStore *ps = NULL;

    if (!open || FAILED(open(path, NULL, GPS_DEFAULT, &ps_id, (void **)&ps)) || !ps)
        return;
    tag(ps, &text, 2, s->title, sizeof s->title);
    tag(ps, &music, 13, s->artist, sizeof s->artist);  /* the album's, if it has no own */
    tag(ps, &music, 2, s->artist, sizeof s->artist);
    tag(ps, &music, 4, s->album, sizeof s->album);
    IPropertyStore_Release(ps);
}

/* The game's own songs; the menus' program has their titles and artists
 * (0x0013C380), the race has only the files' names. */
static const struct { const char *file, *title, *artist, *album; } k_own[] = {
    { "AB-MILK", "THE MILKY WAY", "AURORA BOREALIS", "" },
    { "AD-AWAY", "GOT TO GET AWAY", "ALICE DEEJAY", "WHO NEEDS GUITARS ANYWAY?" },
    { "BS-UGLY", "UGLY", "BUBBA SPARXXX", "DARK DAYS, BRIGHT NIGHTS" },
    { "CR-REAL", "THIS IS NOT REALITY", "CRUD", "" },
    { "CR-USED", "ALL USED UP", "CRUD", "" },
    { "DX-HERE", "WE RIGHT HERE", "DMX", "THE GREAT DEPRESSION" },
    { "JR-FURY", "FURIOUS", "JA RULE", "THE FAST AND THE FURIOUS" },
    { "JR-LIVR", "LIVIN' IT UP", "JA RULE", "PAIN IS LOVE" },
    { "JX-DANC", "DANCE USA", "JUNKIE XL", "BIG SOUNDS OF THE DRAGS" },
    { "JX-HELL", "FUTURE IN COMPUTER HELL", "JUNKIE XL", "BIG SOUNDS OF THE DRAGS" },
    { "JX-SYNA", "SYNASTHESIA", "JUNKIE XL", "BIG SOUNDS OF THE DRAGS" },
    { "MO-BODY", "BODYROCK", "MOBY", "PLAY" },
    { "MO-OIL1", "OIL 1", "MOBY", "I LIKE TO SCORE" },
    { "SA-BOOM", "CLICK, CLICK, BOOM", "SALIVA", "EVERY SIX SECONDS" },
    { "SA-LACD", "LACKLUSTER (DANCE MIX)", "SALIVA", "" },
    { "SA-LACR", "LACKLUSTER (REMIX)", "SALIVA", "" },
    { "YM-KNOW", "KNOW HOW", "YOUNG MC", "STONE COLD RHYMIN'" },
};

void tdm_default(const char *path)
{
    const char *name = strrchr(path, '\\');
    size_t i;

    name = name ? name + 1 : path;
    lock();
    s_custom = 0;
    InterlockedIncrement(&s_gen);
    memset(&s_info, 0, sizeof s_info);
    for (i = 0; i < sizeof k_own / sizeof k_own[0]; i++)
        if (!_strnicmp(name, k_own[i].file, 7)) {
            strcpy(s_info.title, k_own[i].title);
            strcpy(s_info.artist, k_own[i].artist);
            strcpy(s_info.album, k_own[i].album);
        }
    fprintf(stderr, "[MUSIC] game song %s: %s\n", name, s_info.title);
    unlock();
    SetEvent(s_wake);
}

int tdm_info(struct tdm_song *s)
{
    lock();
    *s = s_info;
    unlock();
    return s->title[0] != 0;
}

/* ── Playing ────────────────────────────────────────────────────────────── */

void tdm_play(int index)
{
    static int started;

    if (index < 0 || index >= tdm_count())
        index = 0;
    lock();
    if (!s_n) {
        unlock();
        return;
    }
    s_custom = 1;
    s_index = index;
    s_rd = s_wr = 0;
    s_mark.on = 0;
    from_name(s_song[index].path, &s_info);
    InterlockedIncrement(&s_gen);
    if (!started) {
        HANDLE t = CreateThread(NULL, 0, worker, NULL, 0, NULL);

        started = t != NULL;
        if (t)
            CloseHandle(t);
    }
    unlock();
    SetEvent(s_wake);
}

int tdm_custom(void) { return s_custom; }
int tdm_index(void) { return s_index; }

void tdm_fill(void *pcm, uint32_t bytes)
{
    uint32_t n, at, a;

    lock();
    n = s_wr - s_rd < bytes ? (uint32_t)(s_wr - s_rd) : bytes;
    at = (uint32_t)(s_rd % RING);
    a = n < RING - at ? n : RING - at;
    memcpy(pcm, s_ring + at, a);
    memcpy((uint8_t *)pcm + a, s_ring, n - a);
    memset((uint8_t *)pcm + n, 0, bytes - n);
    s_rd += n;
    if (s_mark.on && s_rd > s_mark.at) {
        s_mark.on = 0;
        s_index = s_mark.index;
        s_info = s_mark.info;
        fprintf(stderr, "[MUSIC] custom song %d: %s / %s / %s\n", s_index, s_info.title, s_info.artist, s_info.album);
    }
    unlock();
    SetEvent(s_wake);
}

/* Room for n bytes, or for a mark (n 0). 0 when another song is wanted. */
static int wait_room(LONG gen, uint32_t n)
{
    for (;;) {
        int ok;

        lock();
        ok = gen == s_gen && (n ? RING - (s_wr - s_rd) >= n : !s_mark.on);
        if (ok)
            return 1;                   /* with the lock held                */
        ok = gen == s_gen;
        unlock();
        if (!ok)
            return 0;
        WaitForSingleObject(s_wake, 200);
    }
}

static int give(LONG gen, SDL_AudioStream *st)
{
    static uint8_t b[16384];
    int n;

    while ((n = SDL_GetAudioStreamData(st, b, sizeof b)) > 0) {
        uint32_t at, a;

        if (!wait_room(gen, (uint32_t)n))
            return 0;
        at = (uint32_t)(s_wr % RING);
        a = (uint32_t)n < RING - at ? (uint32_t)n : RING - at;
        memcpy(s_ring + at, b, a);
        memcpy(s_ring, b + a, (uint32_t)n - a);
        s_wr += (uint32_t)n;
        unlock();
    }
    return gen == s_gen;
}

static const GUID k_audio = { 0x73647561, 0, 0x10, { 0x80, 0, 0, 0xaa, 0, 0x38, 0x9b, 0x71 } };
static const GUID k_float = { 3, 0, 0x10, { 0x80, 0, 0, 0xaa, 0, 0x38, 0x9b, 0x71 } };
static const GUID k_major = { 0x48eba18e, 0xf8c9, 0x4687, { 0xbf, 0x11, 0x0a, 0x74, 0xc9, 0xf9, 0x6a, 0x8f } };
static const GUID k_sub = { 0xf7e34c9a, 0x42e8, 0x4714, { 0xb7, 0x4b, 0xcb, 0x29, 0xd7, 0x2c, 0x35, 0xe5 } };
static const GUID k_hz = { 0x5faeeae7, 0x0290, 0x4c31, { 0x9e, 0x8a, 0xc5, 0x34, 0xf6, 0x8d, 0x9d, 0xba } };
static const GUID k_ch = { 0x37e48bf5, 0x645e, 0x4c5b, { 0x89, 0xde, 0xad, 0xa9, 0xe2, 0x9b, 0x69, 0x6a } };
static const GUID k_len = { 0x6c990d33, 0xbb8e, 0x477a, { 0x85, 0x98, 0x0d, 0x5d, 0x96, 0xfc, 0xd8, 0x8a } };

typedef HRESULT (WINAPI *type_fn)(IMFMediaType **);
typedef HRESULT (WINAPI *reader_fn)(LPCWSTR, IMFAttributes *, IMFSourceReader **);
static type_fn s_mf_type;
static reader_fn s_mf_reader;

/* 1 played, 0 another song is wanted, -1 it cannot be played. */
static int play(LONG gen, int index, const wchar_t *path)
{
    const DWORD first = (DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM;
    IMFSourceReader *r = NULL;
    IMFMediaType *t = NULL;
    SDL_AudioStream *st = NULL;
    SDL_AudioSpec in = { SDL_AUDIO_F32LE, 0, 0 }, out = { SDL_AUDIO_S16LE, 2, RATE };
    UINT32 hz = 0, ch = 0;
    PROPVARIANT v;
    struct tdm_song info;
    const char *why = "Windows cannot open it";
    uint64_t left = (uint64_t)TDM_MINUTES * 60u;
    int res = -1;

    if (FAILED(s_mf_reader(path, NULL, &r)))
        goto done;
    memset(&v, 0, sizeof v);
    if (SUCCEEDED(IMFSourceReader_GetPresentationAttribute(r, (DWORD)MF_SOURCE_READER_MEDIASOURCE, &k_len, &v))) {
        ULONGLONG len = v.vt == VT_UI8 ? v.uhVal.QuadPart : 0;

        PropVariantClear(&v);
        if (len > (ULONGLONG)TDM_MINUTES * 60u * 10000000u + 5000000u) {
            why = "longer than 9 minutes";
            goto done;
        }
    }
    why = "no decoder for it";
    IMFSourceReader_SetStreamSelection(r, (DWORD)MF_SOURCE_READER_ALL_STREAMS, FALSE);
    if (FAILED(IMFSourceReader_SetStreamSelection(r, first, TRUE)) || FAILED(s_mf_type(&t)))
        goto done;
    IMFMediaType_SetGUID(t, &k_major, &k_audio);
    IMFMediaType_SetGUID(t, &k_sub, &k_float);
    if (FAILED(IMFSourceReader_SetCurrentMediaType(r, first, NULL, t)))
        goto done;
    IMFMediaType_Release(t);
    t = NULL;
    if (FAILED(IMFSourceReader_GetCurrentMediaType(r, first, &t))
        || FAILED(IMFMediaType_GetUINT32(t, &k_hz, &hz)) || FAILED(IMFMediaType_GetUINT32(t, &k_ch, &ch))
        || !hz || !ch || ch > 8)
        goto done;
    in.freq = (int)hz;
    in.channels = (int)ch;
    if (!(st = SDL_CreateAudioStream(&in, &out)))
        goto done;
    from_name(path, &info);
    from_tags(path, &info);
    left *= hz;
    res = 0;
    if (!wait_room(gen, 0))
        goto done;
    s_mark.on = 1;
    s_mark.at = s_wr;
    s_mark.index = index;
    s_mark.info = info;
    unlock();
    why = "it ends early";
    for (;;) {
        IMFSample *s = NULL;
        IMFMediaBuffer *b = NULL;
        DWORD flags = 0, n = 0;
        BYTE *p;
        int bad = FAILED(IMFSourceReader_ReadSample(r, first, 0, NULL, &flags, NULL, &s));

        if (s && SUCCEEDED(IMFSample_ConvertToContiguousBuffer(s, &b))) {
            if (SUCCEEDED(IMFMediaBuffer_Lock(b, &p, NULL, &n))) {
                uint64_t f = n / (ch * 4u);

                if (f > left)
                    f = left;
                left -= f;
                SDL_PutAudioStreamData(st, p, (int)(f * ch * 4u));
                IMFMediaBuffer_Unlock(b);
            }
            IMFMediaBuffer_Release(b);
        }
        if (s)
            IMFSample_Release(s);
        if (bad || !left || (flags & (MF_SOURCE_READERF_ENDOFSTREAM | MF_SOURCE_READERF_ERROR
                                      | MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED))) {
            SDL_FlushAudioStream(st);
            res = give(gen, st);
            break;
        }
        if (!give(gen, st))
            break;
    }
done:
    if (res < 0)
        fprintf(stderr, "[MUSIC] left out %ls: %s\n", wcsrchr(path, L'\\') ? wcsrchr(path, L'\\') + 1 : path, why);
    if (t)
        IMFMediaType_Release(t);
    if (r)
        IMFSourceReader_Release(r);
    SDL_DestroyAudioStream(st);
    return res;
}

static DWORD WINAPI worker(void *unused)
{
    typedef HRESULT (WINAPI *start_fn)(ULONG, DWORD);
    HMODULE plat = LoadLibraryW(L"mfplat.dll"), rw = LoadLibraryW(L"mfreadwrite.dll");
    start_fn start = plat ? (start_fn)(void *)GetProcAddress(plat, "MFStartup") : NULL;
    LONG gen = 0;
    int index = 0, failed = 0, idle = 1;

    (void)unused;
    s_mf_type = plat ? (type_fn)(void *)GetProcAddress(plat, "MFCreateMediaType") : NULL;
    s_mf_reader = rw ? (reader_fn)(void *)GetProcAddress(rw, "MFCreateSourceReaderFromURL") : NULL;
    if (!start || !s_mf_type || !s_mf_reader || FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))
        || FAILED(start(MF_VERSION, MFSTARTUP_LITE))) {
        fprintf(stderr, "[MUSIC] Windows' Media Foundation is missing: no custom music\n");
        return 1;
    }
    for (;;) {
        wchar_t path[520];
        int n, res;

        lock();
        if (gen != s_gen) {
            gen = s_gen;
            index = s_index;
            failed = 0;
            idle = !s_custom;
        }
        n = s_n;
        if (!n)
            idle = 1;
        if (!idle) {
            index %= n;
            wcscpy(path, s_song[index].path);
        }
        unlock();
        if (idle) {
            WaitForSingleObject(s_wake, 1000);
            continue;
        }
        res = play(gen, index, path);
        if (res == 0)
            continue;
        failed = res < 0 ? failed + 1 : 0;
        if (failed >= n) {              /* not one of them can be played     */
            lock();
            if (gen == s_gen) {
                memset(&s_info, 0, sizeof s_info);
                strcpy(s_info.title, "No playable songs");
                strcpy(s_info.artist, "See the Custom Music folder");
            }
            unlock();
            idle = 1;
        }
        index++;
    }
}
