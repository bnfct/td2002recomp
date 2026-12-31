/*
 * xbox_sdl_host.h - which host layer a build has: SDL3 or Win32.
 *
 *   XBOX_SDL_HOST  1: the window, audio and input go through SDL3 -- every
 *                  POSIX host, and Windows with XBOXRECOMP_WIN_SDL3.
 *                  0: the Win32 host (GDI/D3D11 window, XAudio2, XInput).
 *   XBOX_SDL_SWAP  1: the SDL presenter lends its window to the D3D11
 *                  backend's swap chain -- Linux over dxvk-native (the
 *                  SDL_Window * in place of an HWND) and Windows with
 *                  XBOXRECOMP_WIN_SDL3 (the window's HWND).
 */
#ifndef XBOX_SDL_HOST_H
#define XBOX_SDL_HOST_H

#if !defined(_WIN32) || defined(XBOXRECOMP_WIN_SDL3)
#define XBOX_SDL_HOST 1
#else
#define XBOX_SDL_HOST 0
#endif

#if defined(XBOXRECOMP_DXVK_NATIVE) || defined(XBOXRECOMP_WIN_SDL3) \
    || defined(XBOXRECOMP_VK_POSIX)
#define XBOX_SDL_SWAP 1
#else
#define XBOX_SDL_SWAP 0
#endif

#endif /* XBOX_SDL_HOST_H */
