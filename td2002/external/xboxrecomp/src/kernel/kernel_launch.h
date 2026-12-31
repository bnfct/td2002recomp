/*
 * kernel_launch.h - titles made of more than one XBE (XLaunchNewImage).
 *
 * On the console a title switches images by filling the launch data page
 * and rebooting (HalReturnToFirmware(2)); the next image reads the page back
 * through XGetLaunchInfo. A port recompiles each image into an executable
 * of its own, so the hand-off becomes: write the page into the child's
 * environment, start the executable that holds the named image, and exit.
 * The child copies the page into its own guest memory at kernel init, so
 * the new image sees what it would have seen after the reboot.
 *
 * Nothing happens unless the game maps an image (xbox_LaunchMapImage): a
 * single-image title exits on HalReturnToFirmware as before.
 */
#ifndef KERNEL_LAUNCH_H
#define KERNEL_LAUNCH_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The environment variable the page travels in (hex, trailing zero bytes
 * left out). */
#define XBOX_LAUNCH_ENV "XBOXRECOMP_LAUNCH_DATA"

/* Map an XBE file name (the part after the ';' of the launch path, compared
 * without case: "TDGame.xbe") to the executable that holds that image, a
 * file name beside the running executable ("tdgame_recomp.exe"). One image
 * can be mapped more than once (a packaged name and a build tree's name):
 * the first whose file is there is started. Up to 8 maps; call before the
 * guest starts.
 *
 * "@name" is an image linked into this same executable: it counts only when
 * the program's entry point set XBOX_LAUNCH_SINGLE_ENV, and the child is this
 * executable again with XBOX_LAUNCH_IMAGE_ENV=name. */
#define XBOX_LAUNCH_SINGLE_ENV "XBOXRECOMP_SINGLE_EXE"
#define XBOX_LAUNCH_IMAGE_ENV  "XBOXRECOMP_IMAGE"
void xbox_LaunchMapImage(const char *xbe_name, const char *exe_name);

/* Called by HalReturnToFirmware with the guest's launch data page (0 for
 * none). 1: the mapped executable was started with the page and this
 * process should exit; 0: no map for that image, or no page. */
int xbox_LaunchHandOff(uint32_t page_va);

/* The window across the hand-off (Windows, the SDL presenter): the presenter
 * sets this to write its window's place ("x y w h fullscreen maximized").
 * The child opens its window hidden at that place, shows it with its first
 * frame and signals the event named in XBOX_LAUNCH_EVENT_ENV; until then the
 * old process keeps its own window up with the last frame, so the player
 * sees one window throughout. */
#define XBOX_LAUNCH_WINDOW_ENV "XBOXRECOMP_LAUNCH_WINDOW"
#define XBOX_LAUNCH_EVENT_ENV  "XBOXRECOMP_LAUNCH_EVENT"
extern int (*g_xbox_launch_window_state)(char *out, unsigned n);
/* Linux: the variable holds the number of an inherited pipe's write end
 * instead of an event's name. The new image's presenter calls this once its
 * window is up; the child's death closes the pipe and ends the wait too. */
void xbox_LaunchShown(void);

/* The picture across the hand-off (Windows). On the console a title calls
 * D3DDevice_PersistDisplay before XLaunchNewImage and memory survives the
 * quick reboot, so the next image can draw over the last picture without a
 * clear: Test Drive Overdrive plays Pong on the dashboard its menu's loading
 * movie ends on. The render backend sets the hook to return its last
 * presented target (malloc'd B8G8R8A8 rows of hw pixels; NULL for none); it
 * travels in a shared memory block named in XBOX_LAUNCH_PICTURE_ENV (on
 * Linux an inherited memfd, by number), which
 * lives until the new image has presented. xbox_LaunchPicture is the new
 * image's end: a malloc'd copy, once, NULL when there was none. */
struct xbox_launch_picture {
    uint32_t w, h;      /* guest size */
    uint32_t pad, n;    /* hor+ pad, guest pixels a side; host pixels per guest pixel */
    uint32_t hw, hh;    /* host size: the pixels' */
};
#define XBOX_LAUNCH_PICTURE_ENV "XBOXRECOMP_LAUNCH_PICTURE"
extern uint32_t *(*g_xbox_launch_picture)(struct xbox_launch_picture *out);
uint32_t *xbox_LaunchPicture(struct xbox_launch_picture *out);

/* Kernel init: the page this process was started with, copied into a fresh
 * contiguous page (0 when there was none). Clears the variable so it is not
 * inherited further. */
uint32_t xbox_LaunchBootPage(void);

#ifdef __cplusplus
}
#endif

#endif /* KERNEL_LAUNCH_H */
