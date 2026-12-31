/*
 * td_setup.c - finds the player's own copy of the game before it starts.
 *
 * The player puts a disc image (.iso) of the European game, or a folder
 * extracted from one, into "game file" beside the program. An image is
 * unpacked there once, with a progress bar; a folder is played as it is. The
 * game then gets the folder in RECOMP_GAME_FILES. "game_files" beside the
 * program, the older place, needs none of this.
 */
#define _WIN32_WINNT 0x0A00
#include "td_setup.h"

#include <bcrypt.h>
#include <shellapi.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "td_files.h"

#define FOLDER   L"game file"
#define UNPACKED L"game file\\unpacked"
#define MARK     L"\\unpacked by Project TD2002.txt"
#define PARTIAL  L"game file\\unpacked.part"
#define FILES    (sizeof k_files / sizeof k_files[0])
#define PATH_MAX_W 1024

enum { NOT_FOUND, FOUND, USA, UNKNOWN, INCOMPLETE };

static wchar_t s_found[PATH_MAX_W];     /* the folder or image it is about      */
static wchar_t s_missing[160];

/* ── telling the versions apart ───────────────────────────────────────── */

static int sha256(const void *data, size_t size, unsigned char out[32])
{
    return BCryptHash(BCRYPT_SHA256_ALG_HANDLE, NULL, 0, (PUCHAR)data, (ULONG)size, out, 32) == 0;
}

/* Which game a default.xbe or TDGame.xbe is of. */
static int version_of(const unsigned char *xbe, size_t size, const unsigned char want[32])
{
    unsigned char h[32];
    uint32_t base, cert;

    if (size < 0x200 || memcmp(xbe, "XBEH", 4))
        return UNKNOWN;
    if (sha256(xbe, size, h) && !memcmp(h, want, 32))
        return FOUND;
    memcpy(&base, xbe + 0x104, 4);
    memcpy(&cert, xbe + 0x118, 4);
    cert -= base;
    if (cert < size && size - cert >= 0xB0) {
        uint32_t title, region;

        memcpy(&title, xbe + cert + 8, 4);
        memcpy(&region, xbe + cert + 0xA0, 4);
        if (title == 0x49470007u && region == 1)
            return USA;
    }
    return UNKNOWN;
}

static unsigned char *read_all(const wchar_t *path, size_t *size)
{
    FILE *f = _wfopen(path, L"rb");
    unsigned char *b = NULL;
    long n;

    if (!f)
        return NULL;
    if (!fseek(f, 0, SEEK_END) && (n = ftell(f)) > 0 && n < 64 << 20 && !fseek(f, 0, SEEK_SET)
            && (b = malloc((size_t)n)) != NULL && fread(b, 1, (size_t)n, f) != (size_t)n) {
        free(b);
        b = NULL;
    }
    *size = b ? (size_t)n : 0;
    fclose(f);
    return b;
}

/* The other languages' voices and films, and the demo runs: not needed. */
static int optional(const char *n)
{
    return strstr(n, "/french/") || strstr(n, "/german/") || strstr(n, "/italian/")
        || strstr(n, "/spanish/") || !strncmp(n, "movies/transition_", 18) || !strncmp(n, "demo/", 5);
}

static int check_folder(const wchar_t *dir)
{
    static const wchar_t *const names[] = { L"default.xbe", L"TDGame.xbe" };
    wchar_t p[PATH_MAX_W];
    size_t i, n;

    for (i = 0; i < 2; i++) {
        unsigned char *b;
        int v;

        swprintf(p, PATH_MAX_W, L"%ls\\%ls", dir, names[i]);
        if (GetFileAttributesW(p) == INVALID_FILE_ATTRIBUTES)
            return NOT_FOUND;
        b = read_all(p, &n);
        v = b ? version_of(b, n, i ? k_sha_tdgame : k_sha_default) : UNKNOWN;
        free(b);
        if (v != FOUND)
            return v;
    }
    for (i = 0; i < FILES; i++) {
        WIN32_FILE_ATTRIBUTE_DATA a;

        swprintf(p, PATH_MAX_W, L"%ls\\%hs", dir, k_files[i].name);
        if (optional(k_files[i].name)
                || (GetFileAttributesExW(p, GetFileExInfoStandard, &a) && !a.nFileSizeHigh
                    && a.nFileSizeLow == k_files[i].size))
            continue;
        swprintf(s_missing, 160, L"%hs", k_files[i].name);
        return INCOMPLETE;
    }
    return FOUND;
}

/* ── a disc image ─────────────────────────────────────────────────────── */

struct image {
    HANDLE f;
    uint64_t base, size;
    struct { char name[200]; uint32_t sector, size; } *file;
    int files, room;
};

static int read_at(struct image *im, uint64_t at, void *to, uint32_t n)
{
    LARGE_INTEGER p;
    DWORD got;

    p.QuadPart = (LONGLONG)at;
    return at <= im->size && n <= im->size - at && SetFilePointerEx(im->f, p, NULL, FILE_BEGIN)
        && ReadFile(im->f, to, n, &got, NULL) && got == n;
}

/* A name from the image becomes part of a path: nothing that leaves the folder. */
static int good_name(const char *s, int n)
{
    int i;

    if (n <= 0 || (n == 1 && s[0] == '.') || (n == 2 && s[0] == '.' && s[1] == '.'))
        return 0;
    for (i = 0; i < n; i++)
        if ((unsigned char)s[i] < 32 || (unsigned char)s[i] > 126 || strchr("\\/:*?\"<>|", s[i]))
            return 0;
    return s[n - 1] != '.' && s[n - 1] != ' ';
}

/* One folder of the image: a tree of entries, 4 byte offsets left and right. */
static int read_dir(struct image *im, uint32_t sector, uint32_t size, const char *pre, int deep)
{
    unsigned char *d, *seen;
    uint32_t *todo;
    int n = 0, ok = 1;

    if (!size)
        return 1;
    if (deep > 8 || size > 1 << 20 || !(d = malloc(size)))
        return 0;
    seen = calloc(size / 4 + 1, 1);
    todo = malloc((size / 4 + 2) * 2 * sizeof *todo);
    ok = seen && todo && read_at(im, im->base + (uint64_t)sector * 2048, d, size);
    if (ok)
        todo[n++] = 0;
    while (ok && n) {
        uint32_t at = todo[--n], start, bytes;
        uint16_t l, r;
        char name[200];

        if (at + 14 > size || seen[at / 4])
            continue;
        seen[at / 4] = 1;
        memcpy(&l, d + at, 2);
        memcpy(&r, d + at + 2, 2);
        if (l == 0xFFFF)
            continue;
        memcpy(&start, d + at + 4, 4);
        memcpy(&bytes, d + at + 8, 4);
        if (l)
            todo[n++] = l * 4u;
        if (r && r != 0xFFFF)
            todo[n++] = r * 4u;
        if (at + 14 + d[at + 13] > size || !good_name((char *)d + at + 14, d[at + 13])
                || snprintf(name, sizeof name, "%s%.*s", pre, d[at + 13], (char *)d + at + 14)
                   >= (int)sizeof name - 1) {
            ok = 0;
        } else if (d[at + 12] & 16) {
            strcat(name, "/");
            ok = read_dir(im, start, bytes, name, deep + 1);
        } else {
            if (im->files == im->room) {
                void *more = realloc(im->file, (size_t)(im->room += 256) * sizeof *im->file);

                if (!more) {
                    ok = 0;
                    break;
                }
                im->file = more;
            }
            strcpy(im->file[im->files].name, name);
            im->file[im->files].sector = start;
            im->file[im->files++].size = bytes;
        }
    }
    free(d);
    free(seen);
    free(todo);
    return ok;
}

static void close_image(struct image *im)
{
    if (im->f && im->f != INVALID_HANDLE_VALUE)
        CloseHandle(im->f);
    free(im->file);
    memset(im, 0, sizeof *im);
}

static int find_file(const struct image *im, const char *name)
{
    int i;

    for (i = 0; i < im->files; i++)
        if (!_stricmp(im->file[i].name, name))
            return i;
    return -1;
}

static int check_image(const wchar_t *path, struct image *im)
{
    /* the game's part of a trimmed image, and of the kinds of full ones */
    static const uint64_t bases[] = { 0, 0x18300000, 0xFD90000, 0x2080000 };
    unsigned char head[28];
    uint32_t root[2];
    LARGE_INTEGER n;
    int i, k, v = UNKNOWN;

    memset(im, 0, sizeof *im);
    im->f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (im->f == INVALID_HANDLE_VALUE || !GetFileSizeEx(im->f, &n)) {
        close_image(im);
        return UNKNOWN;
    }
    im->size = (uint64_t)n.QuadPart;
    for (i = 0; i < 4; i++)
        if (read_at(im, bases[i] + 0x10000, head, sizeof head) && !memcmp(head, "MICROSOFT*XBOX*MEDIA", 20))
            break;
    if (i < 4) {
        im->base = bases[i];
        memcpy(root, head + 20, 8);
        if (read_dir(im, root[0], root[1], "", 0))
            v = FOUND;
    }
    for (i = 0; i < 2 && v == FOUND; i++) {
        unsigned char *b = NULL;

        k = find_file(im, i ? "tdgame.xbe" : "default.xbe");
        v = UNKNOWN;
        if (k >= 0 && im->file[k].size < 64u << 20 && (b = malloc(im->file[k].size + 1)) != NULL
                && read_at(im, im->base + (uint64_t)im->file[k].sector * 2048, b, im->file[k].size))
            v = version_of(b, im->file[k].size, i ? k_sha_tdgame : k_sha_default);
        free(b);
    }
    for (i = 0; i < (int)FILES && v == FOUND; i++)
        if (!optional(k_files[i].name)
                && ((k = find_file(im, k_files[i].name)) < 0 || im->file[k].size != k_files[i].size
                    || im->base + (uint64_t)im->file[k].sector * 2048 + im->file[k].size > im->size)) {
            swprintf(s_missing, 160, L"%hs", k_files[i].name);
            v = INCOMPLETE;
        }
    if (v != FOUND)
        close_image(im);
    return v;
}

/* ── unpacking, with a progress bar ───────────────────────────────────── */

static struct {
    struct image *im;
    uint64_t all;
    volatile LONG64 done;
    volatile LONG stop;
    int result;                         /* 1 done, 0 stopped, -1 cannot write, -2 cannot read */
    HWND wnd;
} s_job;

static void make_dirs(const wchar_t *file)
{
    wchar_t p[PATH_MAX_W];
    size_t i;

    for (i = 0; file[i] && i < PATH_MAX_W - 1; i++) {
        p[i] = file[i];
        if (file[i] == L'\\') {
            p[i] = 0;
            CreateDirectoryW(p, NULL);
            p[i] = L'\\';
        }
    }
}

static int unpack(void)
{
    enum { PIECE = 4 << 20 };
    unsigned char *b = malloc(PIECE);
    int i, r = b ? 1 : -1;

    for (i = 0; i < s_job.im->files && r == 1; i++) {
        uint64_t at = s_job.im->base + (uint64_t)s_job.im->file[i].sector * 2048;
        uint32_t left = s_job.im->file[i].size;
        wchar_t p[PATH_MAX_W], *c;
        HANDLE f;

        swprintf(p, PATH_MAX_W, L"%ls\\%hs", PARTIAL, s_job.im->file[i].name);
        for (c = p; *c; c++)
            if (*c == L'/')
                *c = L'\\';
        make_dirs(p);
        f = CreateFileW(p, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (f == INVALID_HANDLE_VALUE)
            r = -1;
        while (r == 1 && left) {
            DWORD n = left < PIECE ? left : PIECE, w;

            if (s_job.stop)
                r = 0;
            else if (!read_at(s_job.im, at, b, n))
                r = -2;
            else if (!WriteFile(f, b, n, &w, NULL) || w != n)
                r = -1;
            at += n;
            left -= n;
            InterlockedAdd64(&s_job.done, n);
        }
        if (f != INVALID_HANDLE_VALUE && !CloseHandle(f) && r == 1)
            r = -1;
    }
    free(b);
    if (r == 1) {                       /* only a folder with this in it is ever removed */
        FILE *f = _wfopen(PARTIAL MARK, L"w");

        if (!f || fputs("Made from the disc image beside this folder. It can be deleted: it is made again.\n", f) < 0)
            r = -1;
        if (f && fclose(f))
            r = -1;
    }
    return r;
}

static DWORD WINAPI unpack_thread(void *arg)
{
    (void)arg;
    s_job.result = unpack();
    PostMessageW(s_job.wnd, WM_APP, 0, 0);
    return 0;
}

void td_setup_paint(HDC dc, int w, int h, int dpi, double part)
{
    RECT all = { 0, 0, w, h }, r;
    HBRUSH back = CreateSolidBrush(RGB(16, 16, 16)), bar = CreateSolidBrush(RGB(48, 48, 48)),
           full = CreateSolidBrush(RGB(255, 190, 60));
    HFONT font = CreateFontW(-MulDiv(12, dpi, 72), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                             CLEARTYPE_QUALITY, 0, L"Segoe UI"), old = SelectObject(dc, font);
    int m = MulDiv(28, dpi, 96);

    FillRect(dc, &all, back);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(235, 235, 235));
    SetRect(&r, m, MulDiv(26, dpi, 96), w - m, h);
    DrawTextW(dc, L"Getting the game ready. This happens only once.", -1, &r, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);
    SetRect(&r, m, MulDiv(66, dpi, 96), w - m, MulDiv(74, dpi, 96));
    FillRect(dc, &r, bar);
    r.right = r.left + (int)((r.right - r.left) * part);
    FillRect(dc, &r, full);
    SelectObject(dc, old);
    DeleteObject(font);
    DeleteObject(back);
    DeleteObject(bar);
    DeleteObject(full);
}

static LRESULT CALLBACK wnd_proc(HWND w, UINT m, WPARAM a, LPARAM b)
{
    if (m == WM_PAINT) {
        PAINTSTRUCT ps;
        RECT r;
        HDC dc = BeginPaint(w, &ps), mem = CreateCompatibleDC(dc);
        HBITMAP bmp;
        HGDIOBJ old;

        GetClientRect(w, &r);
        bmp = CreateCompatibleBitmap(dc, r.right, r.bottom);
        old = SelectObject(mem, bmp);
        td_setup_paint(mem, r.right, r.bottom, GetDeviceCaps(dc, LOGPIXELSX),
                       s_job.all ? (double)s_job.done / (double)s_job.all : 0);
        BitBlt(dc, 0, 0, r.right, r.bottom, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(w, &ps);
        return 0;
    }
    if (m == WM_ERASEBKGND)
        return 1;
    if (m == WM_TIMER)
        InvalidateRect(w, NULL, FALSE);
    if (m == WM_CLOSE) {                /* the thread ends first, then the window */
        s_job.stop = 1;
        return 0;
    }
    if (m == WM_APP) {
        DestroyWindow(w);
        return 0;
    }
    if (m == WM_DESTROY)
        PostQuitMessage(0);
    return DefWindowProcW(w, m, a, b);
}

static void remove_tree(const wchar_t *dir)
{
    wchar_t p[PATH_MAX_W];
    WIN32_FIND_DATAW d;
    HANDLE h;

    swprintf(p, PATH_MAX_W, L"%ls\\*", dir);
    h = FindFirstFileW(p, &d);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        if (!wcscmp(d.cFileName, L".") || !wcscmp(d.cFileName, L".."))
            continue;
        swprintf(p, PATH_MAX_W, L"%ls\\%ls", dir, d.cFileName);
        if (d.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
            continue;
        if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            remove_tree(p);
        else
            DeleteFileW(p);
    } while (FindNextFileW(h, &d));
    FindClose(h);
    RemoveDirectoryW(dir);
}

static int say(const wchar_t *text, UINT icon)
{
    if (GetEnvironmentVariableW(L"TD_SETUP_QUIET", NULL, 0)) {      /* tests */
        FILE *f = _wfopen(L"setup_message.txt", L"w");

        if (f) {
            fprintf(f, "%ls\n", text);
            fclose(f);
        }
        return 0;
    }
    MessageBoxW(NULL, text, TD_TITLE_W, MB_OK | icon | MB_SETFOREGROUND);
    return 0;
}

static int unpack_image(HINSTANCE inst, struct image *im)
{
    WNDCLASSW c = { .lpfnWndProc = wnd_proc, .hInstance = inst, .lpszClassName = L"td_setup" };
    ULARGE_INTEGER room;
    wchar_t text[400];
    HANDLE thread;
    HDC dc;
    MSG m;
    int i, dpi, w, h;
    RECT r;

    s_job.im = im;
    for (i = 0; i < im->files; i++)
        s_job.all += im->file[i].size;
    remove_tree(PARTIAL);
    if (GetDiskFreeSpaceExW(FOLDER, &room, NULL, NULL) && room.QuadPart < s_job.all + (64u << 20)) {
        swprintf(text, 400, L"There is not enough free space on this drive. The game needs %.1f GB.",
                 (double)s_job.all / 1e9 + .1);
        return say(text, MB_ICONWARNING);
    }
    c.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    RegisterClassW(&c);
    dc = GetDC(NULL);
    dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    SetRect(&r, 0, 0, MulDiv(460, dpi, 96), MulDiv(104, dpi, 96));
    AdjustWindowRect(&r, WS_CAPTION | WS_SYSMENU, FALSE);
    w = r.right - r.left;
    h = r.bottom - r.top;
    s_job.wnd = CreateWindowExW(0, L"td_setup", TD_TITLE_W, WS_CAPTION | WS_SYSMENU,
                                (GetSystemMetrics(SM_CXSCREEN) - w) / 2, (GetSystemMetrics(SM_CYSCREEN) - h) / 2,
                                w, h, NULL, NULL, inst, NULL);
    if (s_job.wnd) {
        ShowWindow(s_job.wnd, SW_SHOWNORMAL);
        SetTimer(s_job.wnd, 1, 50, NULL);
        thread = CreateThread(NULL, 0, unpack_thread, NULL, 0, NULL);
        while (thread && GetMessageW(&m, NULL, 0, 0) > 0)
            DispatchMessageW(&m);
        if (thread) {
            WaitForSingleObject(thread, INFINITE);
            CloseHandle(thread);
        }
    } else {
        s_job.result = unpack();
    }
    close_image(im);
    if (s_job.result == 1 && MoveFileExW(PARTIAL, UNPACKED, 0))
        return 1;
    remove_tree(PARTIAL);
    if (s_job.result == 0)
        return 0;                       /* the player closed it */
    if (s_job.result == -2)
        return say(L"The disc image cannot be read to its end. It may be damaged or only partly copied.",
                   MB_ICONWARNING);
    return say(L"The game cannot be unpacked into the \"game file\" folder.\n\n"
               L"Move this folder to a place where you can save files, such as your desktop, and start again.",
               MB_ICONWARNING);
}

/* ── looking around ───────────────────────────────────────────────────── */

/* What is best in dir and below: a game to play, else what was wrong. */
static int look(const wchar_t *dir, int deep, struct image *im)
{
    int best = check_folder(dir), v, pass;
    wchar_t p[PATH_MAX_W];
    WIN32_FIND_DATAW d;
    HANDLE h;

    if (best != NOT_FOUND) {
        wcscpy(s_found, dir);
        return best;
    }
    for (pass = 0; pass < 2; pass++) {  /* folders first: they need no unpacking */
        swprintf(p, PATH_MAX_W, L"%ls\\*", dir);
        h = FindFirstFileW(p, &d);
        if (h == INVALID_HANDLE_VALUE)
            break;
        do {
            const wchar_t *dot = wcsrchr(d.cFileName, L'.');

            if (d.cFileName[0] == L'.' || wcslen(dir) + wcslen(d.cFileName) + 80 > PATH_MAX_W)
                continue;
            swprintf(p, PATH_MAX_W, L"%ls\\%ls", dir, d.cFileName);
            v = NOT_FOUND;
            if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!pass && deep && _wcsicmp(p, PARTIAL))
                    v = look(p, deep - 1, im);
            } else if (pass && dot && (!_wcsicmp(dot, L".iso") || !_wcsicmp(dot, L".xiso"))) {
                if ((v = check_image(p, im)) != NOT_FOUND)
                    wcscpy(s_found, p);
            }
            if (v == FOUND) {
                FindClose(h);
                return v;
            }
            if (v != NOT_FOUND)
                best = v;
        } while (FindNextFileW(h, &d));
        FindClose(h);
    }
    return best;
}

/* The programs read the variable in the system's code page: a folder name that
 * does not fit in it goes by its short name. */
static int use(const wchar_t *dir)
{
    wchar_t s[PATH_MAX_W];
    char a[PATH_MAX_W * 2];
    BOOL lost = FALSE;

    wcscpy(s, dir);
    WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, s, -1, a, sizeof a, NULL, &lost);
    if (lost) {
        if (!GetShortPathNameW(dir, s, PATH_MAX_W))
            wcscpy(s, dir);
        lost = FALSE;
        WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, s, -1, a, sizeof a, NULL, &lost);
        if (lost)
            return say(L"Please give the game's folder inside \"game file\" a name with plain letters only.",
                       MB_ICONINFORMATION);
    }
    SetEnvironmentVariableA("RECOMP_GAME_FILES", a);
    _putenv_s("RECOMP_GAME_FILES", a);
    return 1;
}

/* The rest of the program names its files in the system's code page. In a folder
 * whose name does not fit in it (another alphabet), it starts itself again by
 * the folder's short name. */
int td_setup_place(int show)
{
    wchar_t exe[PATH_MAX_W], s[PATH_MAX_W], cmd[PATH_MAX_W + 2], *name;
    STARTUPINFOW si = { sizeof si };
    PROCESS_INFORMATION pi;
    BOOL lost = FALSE;
    char a[PATH_MAX_W * 2];
    DWORD n = GetModuleFileNameW(NULL, exe, PATH_MAX_W);

    if (!n || n >= PATH_MAX_W)
        return 1;
    WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, exe, -1, a, sizeof a, NULL, &lost);
    if (!lost)
        return 1;
    name = wcsrchr(exe, L'\\');         /* the folder's short name, the program's own */
    *name++ = 0;
    n = GetShortPathNameW(exe, s, PATH_MAX_W);
    lost = !n || n + wcslen(name) + 2 > PATH_MAX_W;
    if (!lost) {
        wcscat(s, L"\\");
        wcscat(s, name);
        WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, s, -1, a, sizeof a, NULL, &lost);
    }
    if (!lost) {
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = (WORD)show;
        swprintf(cmd, PATH_MAX_W + 2, L"\"%ls\"", s);
        if (CreateProcessW(s, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
            AllowSetForegroundWindow(pi.dwProcessId);
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
            return 0;
        }
    }
    return say(L"Please move this folder to a place whose name has plain letters only, "
               L"such as C:\\Games, and start again.", MB_ICONINFORMATION);
}

int td_setup(HINSTANCE inst)
{
    wchar_t exe[PATH_MAX_W], text[1600], *cut;
    struct image im = { 0 };
    HMODULE user = GetModuleHandleW(L"user32.dll");
    BOOL (WINAPI *aware)(HANDLE) = (void *)GetProcAddress(user, "SetProcessDpiAwarenessContext");
    DWORD n;
    int v;

    if (GetEnvironmentVariableW(L"RECOMP_GAME_FILES", NULL, 0)
            || GetFileAttributesW(L"game_files") != INVALID_FILE_ATTRIBUTES)
        return 1;
    n = GetModuleFileNameW(NULL, exe, PATH_MAX_W);
    if (n && n < PATH_MAX_W && (cut = wcsrchr(exe, L'\\')) != NULL) {
        *cut = 0;
        SetCurrentDirectoryW(exe);
    }
    if (GetFileAttributesW(L"game_files\\default.xbe") != INVALID_FILE_ATTRIBUTES)
        return 1;
    CreateDirectoryW(FOLDER, NULL);
    if (aware)
        aware((HANDLE)-4);              /* per monitor, version 2, as SDL asks for later */

    /* an earlier start's own work first: no need to look at anything else */
    v = check_folder(UNPACKED);
    if (v == FOUND)
        return use(UNPACKED);
    if (GetFileAttributesW(UNPACKED MARK) != INVALID_FILE_ATTRIBUTES)
        remove_tree(UNPACKED);          /* damaged since */
    v = look(FOLDER, 3, &im);
    if (v == FOUND)
        return !im.files ? use(s_found) : unpack_image(inst, &im) ? use(UNPACKED) : 0;
    if (v == USA)
        swprintf(text, 1600, L"This is the USA version of the game (Test Drive):\n%ls\n\n"
                 L"This program plays the European version, TD Overdrive: The Brotherhood of Speed.", s_found);
    else if (v == INCOMPLETE)
        swprintf(text, 1600, L"This copy of the game is not complete:\n%ls\n\nMissing or damaged: %ls\n\n"
                 L"Copy it again from your own disc.", s_found, s_missing);
    else if (v == UNKNOWN)
        swprintf(text, 1600, L"This is not the European Xbox version of TD Overdrive.\nIt may have been changed, or only partly copied:\n%ls",
                 s_found);
    else
        wcscpy(text, L"Put your own copy of TD Overdrive: The Brotherhood of Speed (Xbox, Europe) into the "
               L"\"game file\" folder: the disc image (.iso), or the folder extracted from it.\n\n"
               L"Then start this program again.");
    say(text, MB_ICONINFORMATION);
    if (!GetEnvironmentVariableW(L"TD_SETUP_QUIET", NULL, 0))
        ShellExecuteW(NULL, L"open", FOLDER, NULL, NULL, SW_SHOWNORMAL);
    return 0;
}
