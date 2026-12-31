/*
 * vk_dxc.c - HLSL to SPIR-V through dxcompiler.dll (vk_dxc.h).
 *
 * The interfaces are called through their vtables by slot: mingw has no
 * dxcapi.h, and three methods are all that is used.
 */
#if (defined(_WIN32) && defined(XBOXRECOMP_WIN_SDL3)) || defined(XBOXRECOMP_VK_POSIX)
#if defined(_WIN32)
#include <windows.h>
#else
#include <dlfcn.h>
#include <limits.h>
#include <stdint.h>
#include <sys/stat.h>
#include <unistd.h>
#include <wchar.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vk_dxc.h"

#define LOGP "[vulkan] "

#if !defined(_WIN32)
/* DXC's own Linux types (its WinAdapter.h): 32-bit HRESULT and ULONG, no
 * stdcall, 4-byte wchar_t. */
typedef int32_t  HRESULT;
typedef uint32_t ULONG, UINT;
typedef size_t   SIZE_T;
typedef struct { uint32_t a; uint16_t b, c; uint8_t d[8]; } GUID;
typedef const GUID *REFCLSID, *REFIID;
#define WINAPI
#define E_FAIL       ((HRESULT)0x80004005u)
#define SUCCEEDED(h) ((h) >= 0)
#define FAILED(h)    ((h) < 0)
#endif

typedef HRESULT (WINAPI *create_fn)(REFCLSID, REFIID, void **);
typedef struct { const void *p; SIZE_T n; UINT cp; } DxcBuf;
#define VT(o) (*(void ***)(o))

static const GUID s_clsid = { 0x73e22d93, 0xe6ce, 0x47f3,
                              { 0xb5, 0xbf, 0xf0, 0x66, 0x4f, 0x39, 0xc1, 0xb0 } };
static const GUID s_iid_compiler3 = { 0x228b4687, 0x5a6a, 0x4730,
                                      { 0x90, 0x0c, 0x97, 0x02, 0xb2, 0x20, 0x3f, 0x54 } };
static const GUID s_iid_result = { 0x58346cda, 0xdde7, 0x4497,
                                   { 0x94, 0x61, 0x6f, 0x87, 0xaf, 0x5e, 0x06, 0x59 } };

static void *s_comp;
static char  s_id[64];

static void obj_release(void *o)
{
    if (o)
        ((ULONG (WINAPI *)(void *))VT(o)[2])(o);
}

/* Raw DXC on text as it stands. */
static void *dxc_run(const char *src, size_t n, int ps, size_t *len, char *msg, size_t msgn)
{
    static const wchar_t *const common[] = {
        L"-E", L"main", L"-spirv", L"-fspv-target-env=vulkan1.3", L"-fvk-use-dx-layout",
        L"-HV", L"2018", L"-O3", L"-Wno-parentheses-equality", L"-Wno-conversion",
    };
    const wchar_t *a[32];
    UINT k = 0;
    DxcBuf b = { src, n, 65001 };
    void *res = NULL, *blob = NULL, *out = NULL;
    HRESULT hr, st = E_FAIL;

    for (; k < sizeof common / sizeof common[0]; k++)
        a[k] = common[k];
    a[k++] = L"-T";
    a[k++] = ps ? L"ps_6_0" : L"vs_6_0";
    if (ps) {
        /* VK_DXC_PS_*; SV_Position.w as D3D has it */
        static const wchar_t *const sh[] = { L"-fvk-b-shift", L"4", L"0", L"-fvk-t-shift", L"8",
                                             L"0", L"-fvk-s-shift", L"16", L"0",
                                             L"-fvk-use-dx-position-w" };
        UINT i;
        for (i = 0; i < sizeof sh / sizeof sh[0]; i++)
            a[k++] = sh[i];
    }
    msg[0] = 0;
    hr = ((HRESULT (WINAPI *)(void *, DxcBuf *, const wchar_t **, UINT, void *, REFIID, void **))
          VT(s_comp)[3])(s_comp, &b, a, k, NULL, &s_iid_result, &res);
    if (FAILED(hr) || !res) {
        snprintf(msg, msgn, "Compile hr=0x%08lX", (unsigned long)hr);
        return NULL;
    }
    ((HRESULT (WINAPI *)(void *, HRESULT *))VT(res)[3])(res, &st);
    /* GetResult on success, GetErrorBuffer on failure */
    ((HRESULT (WINAPI *)(void *, void **))VT(res)[SUCCEEDED(st) ? 4 : 5])(res, &blob);
    if (blob) {
        const char *p = (const char *)((void *(WINAPI *)(void *))VT(blob)[3])(blob);
        size_t m = (size_t)((SIZE_T (WINAPI *)(void *))VT(blob)[4])(blob);
        if (FAILED(st)) {
            snprintf(msg, msgn, "%.*s", (int)(m < msgn ? m : msgn - 1), p);
        } else if (m >= 20 && *(const unsigned *)p == 0x07230203u && (out = malloc(m)) != NULL) {
            memcpy(out, p, m);
            *len = m;
        } else {
            snprintf(msg, msgn, "no SPIR-V in the result (%zu bytes)", m);
        }
        obj_release(blob);
    }
    obj_release(res);
    return out;
}

#if !defined(_WIN32)
/* The library loaded from path, and a compile that shows it can do SPIR-V. */
static int try_so(const char *path)
{
    static const char probe[] = "float4 main() : SV_Target { return 1; }";
    void *m = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    create_fn f = m ? (create_fn)dlsym(m, "DxcCreateInstance") : NULL;
    char msg[256];
    size_t n = 0;
    void *spv;
    Dl_info di;
    struct stat st;

    if (!f || FAILED(f(&s_clsid, &s_iid_compiler3, &s_comp)) || !s_comp) {
        fprintf(stderr, LOGP "%s: %s\n", path, m ? "no usable DxcCreateInstance" : dlerror());
        return 0;
    }
    spv = dxc_run(probe, sizeof probe - 1, 1, &n, msg, sizeof msg);
    if (!spv) {
        fprintf(stderr, LOGP "%s: %s\n", path, msg);
        obj_release(s_comp);
        s_comp = NULL;
        return 0;
    }
    free(spv);
    if (dladdr((void *)f, &di) && di.dli_fname && !stat(di.dli_fname, &st))
        snprintf(s_id, sizeof s_id, "dxc-spirv 1 so %llx", (unsigned long long)st.st_size);
    return 1;
}

int vk_dxc_load(void)
{
    char p[PATH_MAX + 32], *cut;
    ssize_t n;

    if (s_comp)
        return 1;
    n = readlink("/proc/self/exe", p, PATH_MAX);
    if (n > 0) {
        p[n] = 0;
        if ((cut = strrchr(p, '/')) != NULL) {
            strcpy(cut + 1, "lib/libdxcompiler.so");
            if (try_so(p))
                return 1;
            strcpy(cut + 1, "libdxcompiler.so");
            if (try_so(p))
                return 1;
        }
    }
    if (try_so("libdxcompiler.so"))
        return 1;
    fprintf(stderr, LOGP "no libdxcompiler.so with SPIR-V support beside the game\n");
    return 0;
}
#else
static int try_dll(const wchar_t *path)
{
    static const char probe[] = "float4 main() : SV_Target { return 1; }";
    HMODULE m = LoadLibraryW(path);
    create_fn f = m ? (create_fn)(void (*)(void))GetProcAddress(m, "DxcCreateInstance") : NULL;
    char msg[256];
    size_t n = 0;
    void *spv;

    if (!f || FAILED(f(&s_clsid, &s_iid_compiler3, &s_comp)) || !s_comp)
        return 0;
    spv = dxc_run(probe, sizeof probe - 1, 1, &n, msg, sizeof msg);
    if (!spv) {     /* a build without the SPIR-V back end (the Windows SDK's) */
        obj_release(s_comp);
        s_comp = NULL;
        return 0;
    }
    free(spv);
    {
        wchar_t w[MAX_PATH];
        WIN32_FILE_ATTRIBUTE_DATA fa;
        DWORD len = GetModuleFileNameW(m, w, MAX_PATH);
        if (len && len < MAX_PATH && GetFileAttributesExW(w, GetFileExInfoStandard, &fa))
            snprintf(s_id, sizeof s_id, "dxc-spirv 1 %08lx%08lx",
                     (unsigned long)fa.nFileSizeHigh, (unsigned long)fa.nFileSizeLow);
    }
    return 1;
}

int vk_dxc_load(void)
{
    wchar_t w[MAX_PATH + 32];
    DWORD n;
    wchar_t *s;

    if (s_comp)
        return 1;
    n = GetModuleFileNameW(NULL, w, MAX_PATH);
    if (n && n < MAX_PATH && (s = wcsrchr(w, L'\\')) != NULL) {
        wcscpy(s + 1, L"dxcompiler.dll");
        if (try_dll(w))
            return 1;
    }
    if (try_dll(L"dxcompiler.dll"))
        return 1;
    fprintf(stderr, LOGP "no dxcompiler.dll with SPIR-V support beside the exe\n");
    return 0;
}

#endif

const char *vk_dxc_id(void)
{
    return s_id;
}

/* The text the D3D11 backend compiles, as DXC's SPIR-V side takes it: a
 * vertex input's location is its NV2A attribute slot, and PSIZE is an
 * ordinary varying (as a built-in it would leave the pixel shader's later
 * inputs one location off). */
void *vk_dxc_compile(const char *what, const char *src, int ps, size_t *len)
{
    size_t n = strlen(src), cap = n + 1024, o = 0;
    char *t = (char *)malloc(cap), msg[2048];
    const char *p = src;
    void *spv;

    if (!t || !s_comp) {
        free(t);
        return NULL;
    }
    while (*p) {
        int slot, used = 0;
        if (o + 64 >= cap) {
            char *g = (char *)realloc(t, cap *= 2);
            if (!g) {
                free(t);
                return NULL;
            }
            t = g;
        }
        if (!ps && !strncmp(p, "float4 v", 8)
                && sscanf(p, "float4 v%d : ATTR%*d;%n", &slot, &used) == 1 && used) {
            o += (size_t)sprintf(t + o, "[[vk::location(%d)]] float4 v%d : ATTR%d;", slot, slot,
                                 slot);
            p += used;
        } else if (!strncmp(p, ": PSIZE;", 8)) {
            o += (size_t)sprintf(t + o, ": TEXCOORD7;");
            p += 8;
        } else {
            t[o++] = *p++;
        }
    }
    t[o] = 0;
    spv = dxc_run(t, o, ps, len, msg, sizeof msg);
    if (!spv)
        fprintf(stderr, LOGP "compile %s failed: %s\n", what, msg);
    free(t);
    return spv;
}
#endif
