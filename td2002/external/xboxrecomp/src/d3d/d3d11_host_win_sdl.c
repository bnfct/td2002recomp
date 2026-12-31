/**
 * The D3D11 backend's Windows host over SDL3 (d3d11_host.h), built with
 * XBOXRECOMP_WIN_SDL3 in place of d3d11_host_win32.c.
 *
 * The window is the SDL presenter's (fb_present_sdl.c), as on Linux over
 * dxvk-native (d3d11_host_sdl.c): its event loop, keyboard, mouse, gamepads,
 * title and present.fullscreen stay on the main thread, where SDL wants
 * them, and the swap chain is made on the window's HWND. The backend runs on
 * the NV2A ack thread and only reads the drawable size the main thread last
 * saw; a size it wants is a request the main thread carries out.
 *
 * What is Windows' own stays as d3d11_host_win32.c has it: the QPC clocks,
 * d3dcompiler_47 for HLSL and CreateDirectoryA.
 */
#if defined(_WIN32) && defined(XBOXRECOMP_WIN_SDL3)

#define COBJMACROS
#include <windows.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "d3d11_host.h"
#include "video/fb_present_swap.h"

#define LOGP "[d3d11] "

/* ---- clocks ------------------------------------------------------------- */

double d3d11_host_now_ms(void)
{
    static LARGE_INTEGER f;
    LARGE_INTEGER c;
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
}

uint64_t d3d11_host_now_us(void)
{
    static LARGE_INTEGER f;
    LARGE_INTEGER c;
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (uint64_t)(c.QuadPart * 1000000.0 / (double)f.QuadPart);
}

uint64_t d3d11_host_ticks_ms(void)
{
    return (uint64_t)GetTickCount64();
}

/* ---- thread ------------------------------------------------------------- */

void d3d11_host_yield(void)
{
    SwitchToThread();
}

void d3d11_host_cpu_relax(void)
{
    YieldProcessor();
}

/* ---- HLSL compiler (d3dcompiler_47, as d3d11_host_win32.c) -------------- */

typedef HRESULT (WINAPI *compile_fn)(LPCVOID, SIZE_T, LPCSTR,
                                     const D3D_SHADER_MACRO *, ID3DInclude *,
                                     LPCSTR, LPCSTR, UINT, UINT,
                                     ID3DBlob **, ID3DBlob **);
typedef HRESULT (WINAPI *create_blob_fn)(SIZE_T, ID3DBlob **);

static HMODULE        s_dll;
static compile_fn     s_compile;
static create_blob_fn s_create_blob;

int d3d11_host_compiler_load(void)
{
    s_dll = LoadLibraryA("d3dcompiler_47.dll");
    if (s_dll)
        s_compile = (compile_fn)(void (*)(void))GetProcAddress(s_dll, "D3DCompile");
    if (!s_compile) {
        fprintf(stderr, LOGP "no D3DCompile in d3dcompiler_47.dll\n");
        return 0;
    }
    s_create_blob = (create_blob_fn)(void (*)(void))GetProcAddress(s_dll, "D3DCreateBlob");
    return 1;
}

/* "<path>|<size>|<write time>" of the d3dcompiler_47.dll in use: a new
 * compiler is a new shader cache key. */
int d3d11_host_compiler_id(char *out, size_t n)
{
    char path[MAX_PATH * 3];
    wchar_t wpath[MAX_PATH];
    WIN32_FILE_ATTRIBUTE_DATA fa;
    DWORD len;

    len = GetModuleFileNameW(s_dll, wpath, MAX_PATH);
    if (!s_create_blob || !len || len >= MAX_PATH
     || !GetFileAttributesExW(wpath, GetFileExInfoStandard, &fa)
     || !WideCharToMultiByte(CP_UTF8, 0, wpath, -1, path, (int)sizeof path, NULL, NULL))
        return 0;
    snprintf(out, n, "%s|%08lx%08lx|%08lx%08lx",
             path, (unsigned long)fa.nFileSizeHigh, (unsigned long)fa.nFileSizeLow,
             (unsigned long)fa.ftLastWriteTime.dwHighDateTime,
             (unsigned long)fa.ftLastWriteTime.dwLowDateTime);
    return 1;
}

int32_t d3d11_host_compile(const void *src, size_t len, const char *name,
                           const char *entry, const char *target,
                           unsigned flags1, unsigned flags2,
                           struct ID3D10Blob **code, struct ID3D10Blob **err)
{
    return (int32_t)s_compile(src, len, name, NULL, NULL, entry, target,
                              flags1, flags2, code, err);
}

int d3d11_host_blob(size_t n, struct ID3D10Blob **out)
{
    return SUCCEEDED(s_create_blob(n, out));
}

/* ---- window ------------------------------------------------------------- */

static HWND s_hwnd;

/* The presenter opened the SDL window before the guest started, at its own
 * size (present.window_scale); a windowed start keeps it. Only
 * present.surface=internal asks for the frame's size. */
int d3d11_host_window_open(int popup, unsigned w, unsigned h)
{
    SDL_Window *win = (SDL_Window *)xbox_FramebufferWindowSwap();
    unsigned cw = 0, ch = 0;

    if (!win) {
        fprintf(stderr, LOGP "no window to present to: the SDL presenter did "
                "not open one for the D3D11 backend\n");
        return 0;
    }
    s_hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(win),
                                          SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
    if (!s_hwnd) {
        fprintf(stderr, LOGP "the SDL window has no HWND (%s)\n", SDL_GetError());
        return 0;
    }
    xbox_FramebufferWindowSwapSize(&cw, &ch);
    if (!popup && xbox_FramebufferWindowSwapInternal() && w && h && (cw != w || ch != h))
        xbox_FramebufferWindowSwapResize(w, h);
    fprintf(stderr, LOGP "SDL3 window (HWND %p), client %ux%u\n", (void *)s_hwnd, cw, ch);
    return 1;
}

void *d3d11_host_window(void)
{
    return s_hwnd;
}

/* SDL owns fullscreen (present.fullscreen, Alt+Enter is a game key with
 * the keyboard on): DXGI must not switch to exclusive mode behind its back. */
void d3d11_host_swap_chain_made(void *swap)
{
    IDXGISwapChain *sc = (IDXGISwapChain *)swap;
    IDXGIFactory *f = NULL;

    if (SUCCEEDED(IDXGISwapChain_GetParent(sc, &IID_IDXGIFactory, (void **)&f)) && f) {
        IDXGIFactory_MakeWindowAssociation(f, s_hwnd, DXGI_MWA_NO_ALT_ENTER
                                                      | DXGI_MWA_NO_WINDOW_CHANGES);
        IDXGIFactory_Release(f);
    }
}

/* The presenter's loop runs the events, input, title and the timed quit on
 * the main thread (and its quit hook is the close button's). */
void d3d11_host_ready(void) {}
void d3d11_host_pump(void) {}
void d3d11_host_title(void) {}

void d3d11_host_present_begin(void)
{
    xbox_FramebufferWindowSwapPresentBegin();
}

void d3d11_host_present_end(void)
{
    xbox_FramebufferWindowSwapPresentEnd();
}

void d3d11_host_shown(void)
{
    xbox_FramebufferWindowSwapShown();
}

int d3d11_host_closing(void)
{
    return xbox_FramebufferWindowSwapClosing();
}

void d3d11_host_work_begin(void)
{
    xbox_FramebufferWindowSwapWorkBegin();
}

void d3d11_host_work_end(void)
{
    xbox_FramebufferWindowSwapWorkEnd();
}

/* A resize asked of the main thread lands a few frames later; until the
 * drawable shows it, the client size reads as its target (as on Linux). */
#define RESTORE_MS 500.0
static unsigned s_rest_w, s_rest_h, s_rest_from_w, s_rest_from_h;
static double s_rest_t;

void d3d11_host_client_size(unsigned *w, unsigned *h)
{
    xbox_FramebufferWindowSwapSize(w, h);
    if (!s_rest_w)
        return;
    if ((*w == s_rest_w && *h == s_rest_h) || *w != s_rest_from_w || *h != s_rest_from_h
        || d3d11_host_now_ms() - s_rest_t > RESTORE_MS) {
        s_rest_w = s_rest_h = 0;
        return;
    }
    *w = s_rest_w;
    *h = s_rest_h;
}

void d3d11_host_client_rect(unsigned *w, unsigned *h)
{
    RECT cr = {0, 0, 0, 0};
    if (s_hwnd && GetClientRect(s_hwnd, &cr)) {
        *w = (unsigned)(cr.right - cr.left);
        *h = (unsigned)(cr.bottom - cr.top);
        return;
    }
    xbox_FramebufferWindowSwapSize(w, h);
}

void d3d11_host_screen_size(unsigned *w, unsigned *h)
{
    xbox_FramebufferWindowSwapDisplay(w, h);
}

void d3d11_host_monitor_rect(int *x, int *y, unsigned *w, unsigned *h)
{
    MONITORINFO mi;
    mi.cbSize = sizeof mi;
    if (s_hwnd && GetMonitorInfoW(MonitorFromWindow(s_hwnd, MONITOR_DEFAULTTONEAREST), &mi)) {
        *x = (int)mi.rcMonitor.left;
        *y = (int)mi.rcMonitor.top;
        *w = (unsigned)(mi.rcMonitor.right - mi.rcMonitor.left);
        *h = (unsigned)(mi.rcMonitor.bottom - mi.rcMonitor.top);
        return;
    }
    *x = 0;
    *y = 0;
    xbox_FramebufferWindowSwapDisplay(w, h);
}

void d3d11_host_set_client_size(unsigned w, unsigned h, int framed)
{
    (void)framed;
    s_rest_w = s_rest_h = 0;
    xbox_FramebufferWindowSwapResize(w, h);
}

/* Borderless and framed are the presenter's present.fullscreen under SDL;
 * the backend's own style switches become size requests. */
void d3d11_host_popup(int x, int y, unsigned w, unsigned h)
{
    (void)x; (void)y;
    s_rest_w = s_rest_h = 0;
    xbox_FramebufferWindowSwapResize(w, h);
}

void d3d11_host_framed(void) {}

static unsigned s_hold_w, s_hold_h;
static int s_hold_saved;

void d3d11_host_hold_save(void)
{
    d3d11_host_client_size(&s_hold_w, &s_hold_h);
    s_hold_saved = s_hold_w && s_hold_h;
}

void d3d11_host_hold_restore(int restyle)
{
    (void)restyle;
    if (!s_hold_saved)
        return;
    s_hold_saved = 0;
    xbox_FramebufferWindowSwapSize(&s_rest_from_w, &s_rest_from_h);
    s_rest_w = s_hold_w;
    s_rest_h = s_hold_h;
    s_rest_t = d3d11_host_now_ms();
    xbox_FramebufferWindowSwapResize(s_hold_w, s_hold_h);
}

/* present.fullscreen switched live: the presenter's loop applies it to the
 * SDL window (SDL_SetWindowFullscreen) on the main thread. */
void d3d11_host_fullscreen(int full, int internal, unsigned fw, unsigned fh,
                           unsigned dw, unsigned dh)
{
    (void)full; (void)internal; (void)fw; (void)fh; (void)dw; (void)dh;
}

/* ---- files -------------------------------------------------------------- */

void d3d11_host_mkdir(const char *path)
{
    CreateDirectoryA(path, NULL);
}

#endif /* _WIN32 && XBOXRECOMP_WIN_SDL3 */
