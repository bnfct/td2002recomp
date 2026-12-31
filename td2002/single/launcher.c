/*
 * launcher.c - the entry point of the single TDOverdrive.exe.
 *
 * The game is two Xbox images at the same guest addresses: the frontend
 * (default.xbe) and the race (TDGame.xbe). scripts/link_single.py links both
 * recompiled programs into one executable, the race's symbols renamed tdr_*
 * and the frontend's entry point tdf_WinMain. When the game switches images
 * the executable starts itself again for the other one, and the new process
 * takes over the window's place with its first frame (kernel_launch.h).
 */
#include <stdlib.h>
#include <string.h>
#if defined(_WIN32)
#include <windows.h>
#include "td_setup.h"

int WINAPI tdf_WinMain(HINSTANCE, HINSTANCE, LPSTR, int);
int WINAPI tdr_WinMain(HINSTANCE, HINSTANCE, LPSTR, int);

int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show)
{
    char image[16] = "", skip[4];
    int handed = GetEnvironmentVariableA("XBOXRECOMP_LAUNCH_DATA", NULL, 0) != 0;

    if (!td_setup_place(show))
        return 0;
    /* One game at a time: two would share the emulated disk's cache files and
     * crash each other while loading. The handle is held until exit; a
     * hand-off passes, since the old process is still up then.
     * TD_ALLOW_MULTI=1 is for tests with a disk folder of their own. */
    CreateMutexA(NULL, FALSE, "Local\\TDOverdrive-running");
    if (GetLastError() == ERROR_ALREADY_EXISTS && !handed
            && !GetEnvironmentVariableA("TD_ALLOW_MULTI", skip, sizeof skip)) {
        HWND w = FindWindowA(NULL, TD_TITLE);
        if (w) {
            if (IsIconic(w))
                ShowWindow(w, SW_RESTORE);
            SetForegroundWindow(w);
        } else {
            MessageBoxA(NULL, TD_TITLE " is already running.", TD_TITLE, MB_ICONINFORMATION);
        }
        return 0;
    }
    SetEnvironmentVariableA("XBOXRECOMP_SINGLE_EXE", "1");
    _putenv("XBOXRECOMP_SINGLE_EXE=1");
    GetEnvironmentVariableA("XBOXRECOMP_IMAGE", image, sizeof image);
    if (!handed && !td_setup(inst))
        return 0;
    if (!strcmp(image, "race"))
        return tdr_WinMain(inst, prev, cmd, show);
    return tdf_WinMain(inst, prev, cmd, show);
}

#else   /* Linux */

#include <fcntl.h>
#include <stdio.h>
#include <sys/file.h>
#include <unistd.h>

int tdf_main(int, char **);
int tdr_main(int, char **);

int main(int argc, char **argv)
{
    const char *image = getenv("XBOXRECOMP_IMAGE");
    const char *run = getenv("XDG_RUNTIME_DIR");

    /* One game at a time, as on Windows: a lock held until exit. A hand-off
     * passes, since the old process is still up then. */
    if (!getenv("XBOXRECOMP_LAUNCH_DATA") && !getenv("TD_ALLOW_MULTI") && run && *run) {
        char path[4096];
        int fd;
        snprintf(path, sizeof path, "%s/tdoverdrive.lock", run);
        fd = open(path, O_CREAT | O_RDWR, 0600);    /* inherited: the race keeps it */
        if (fd >= 0 && flock(fd, LOCK_EX | LOCK_NB) != 0) {
            fprintf(stderr, "Test Drive Overdrive is already running.\n");
            return 0;
        }
    }
    setenv("XBOXRECOMP_SINGLE_EXE", "1", 1);
    return image && !strcmp(image, "race") ? tdr_main(argc, argv) : tdf_main(argc, argv);
}
#endif
