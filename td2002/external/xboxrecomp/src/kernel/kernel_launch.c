#if !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE        /* memfd_create, pipe2 */
#endif
/*
 * kernel_launch.c - XLaunchNewImage across recompiled executables.
 * See kernel_launch.h.
 */
#include "kernel_launch.h"
#include "xbox_memory_layout.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#if defined(_WIN32)
#include <windows.h>
#else
#include <spawn.h>
#include <unistd.h>
#include <limits.h>
#if defined(__linux__)
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#endif
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
extern char **environ;
#endif

extern ptrdiff_t g_xbox_mem_offset;

#define LAUNCH_PAGE   0x1000u
#define LAUNCH_MAPS   8

static struct {
    char xbe[64];
    char exe[128];
} s_map[LAUNCH_MAPS];
static int s_map_count;

int (*g_xbox_launch_window_state)(char *out, unsigned n);
uint32_t *(*g_xbox_launch_picture)(struct xbox_launch_picture *out);

#if defined(_WIN32)
/* Put the last picture in shared memory under a name in the environment.
 * The handle stays open until this process exits, after the new image's
 * first frame. */
static void picture_send(void)
{
    struct xbox_launch_picture p;
    uint32_t *px = g_xbox_launch_picture ? g_xbox_launch_picture(&p) : NULL;
    char name[64];
    size_t bytes;
    HANDLE map;
    uint8_t *v;

    SetEnvironmentVariableA(XBOX_LAUNCH_PICTURE_ENV, NULL);
    if (!px)
        return;
    bytes = (size_t)p.hw * p.hh * 4u;
    snprintf(name, sizeof name, "Local\\xboxrecomp-picture-%lu",
             (unsigned long)GetCurrentProcessId());
    map = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0,
                             (DWORD)(bytes + sizeof p), name);
    v = map ? (uint8_t *)MapViewOfFile(map, FILE_MAP_WRITE, 0, 0, 0) : NULL;
    if (v) {
        memcpy(v, &p, sizeof p);
        memcpy(v + sizeof p, px, bytes);
        UnmapViewOfFile(v);
        SetEnvironmentVariableA(XBOX_LAUNCH_PICTURE_ENV, name);
    }
    free(px);
}
#elif defined(__linux__)
static int write_all(int fd, const void *p, size_t n)
{
    const uint8_t *b = (const uint8_t *)p;
    while (n) {
        ssize_t k = write(fd, b, n);
        if (k < 0 && errno == EINTR)
            continue;
        if (k <= 0)
            return 0;
        b += k;
        n -= (size_t)k;
    }
    return 1;
}

/* The same through a memfd the child inherits. */
static int picture_send(void)
{
    struct xbox_launch_picture p;
    uint32_t *px = g_xbox_launch_picture ? g_xbox_launch_picture(&p) : NULL;
    char num[16];
    int fd;

    unsetenv(XBOX_LAUNCH_PICTURE_ENV);
    if (!px)
        return -1;
    fd = memfd_create("xboxrecomp-picture", 0);
    if (fd >= 0) {
        if (write_all(fd, &p, sizeof p) && write_all(fd, px, (size_t)p.hw * p.hh * 4u)) {
            snprintf(num, sizeof num, "%d", fd);
            setenv(XBOX_LAUNCH_PICTURE_ENV, num, 1);
        } else {
            close(fd);
            fd = -1;
        }
    }
    free(px);
    return fd;
}

/* An inherited descriptor named in the environment, taken once. */
static int env_fd(const char *name)
{
    const char *s = getenv(name);
    int fd = s && *s >= '0' && *s <= '9' ? atoi(s) : -1;
    unsetenv(name);
    if (fd > 2 && fcntl(fd, F_SETFD, FD_CLOEXEC) == 0)
        return fd;
    return -1;
}

void xbox_LaunchShown(void)
{
    int fd = env_fd(XBOX_LAUNCH_EVENT_ENV);
    if (fd < 0)
        return;
    signal(SIGPIPE, SIG_IGN);       /* the old image may have given up */
    (void)!write(fd, "1", 1);
    close(fd);
}
#else
void xbox_LaunchShown(void) {}
#endif

uint32_t *xbox_LaunchPicture(struct xbox_launch_picture *out)
{
#if defined(_WIN32)
    char name[64];
    DWORD n = GetEnvironmentVariableA(XBOX_LAUNCH_PICTURE_ENV, name, sizeof name);
    HANDLE map;
    const uint8_t *v;
    uint32_t *px = NULL;

    SetEnvironmentVariableA(XBOX_LAUNCH_PICTURE_ENV, NULL);
    if (!n || n >= sizeof name)
        return NULL;
    map = OpenFileMappingA(FILE_MAP_READ, FALSE, name);
    if (!map)
        return NULL;
    v = (const uint8_t *)MapViewOfFile(map, FILE_MAP_READ, 0, 0, 0);
    if (v) {
        MEMORY_BASIC_INFORMATION mi;
        size_t bytes;
        memcpy(out, v, sizeof *out);
        bytes = (size_t)out->hw * out->hh * 4u;
        if (out->w && out->h && out->n && out->hw && out->hh && out->hw <= 16384
                && out->hh <= 16384 && VirtualQuery(v, &mi, sizeof mi)
                && mi.RegionSize >= bytes + sizeof *out
                && (px = (uint32_t *)malloc(bytes)) != NULL)
            memcpy(px, v + sizeof *out, bytes);
        UnmapViewOfFile(v);
    }
    CloseHandle(map);
    return px;
#elif defined(__linux__)
    int fd = env_fd(XBOX_LAUNCH_PICTURE_ENV);
    struct stat st;
    uint32_t *px = NULL;
    size_t bytes;

    if (fd < 0)
        return NULL;
    if (fstat(fd, &st) == 0 && (size_t)st.st_size > sizeof *out
            && pread(fd, out, sizeof *out, 0) == (ssize_t)sizeof *out) {
        bytes = (size_t)out->hw * out->hh * 4u;
        if (out->w && out->h && out->n && out->hw && out->hh && out->hw <= 16384
                && out->hh <= 16384 && (size_t)st.st_size >= bytes + sizeof *out) {
            void *v = mmap(NULL, bytes + sizeof *out, PROT_READ, MAP_PRIVATE, fd, 0);
            if (v != MAP_FAILED) {
                if ((px = (uint32_t *)malloc(bytes)) != NULL)
                    memcpy(px, (const uint8_t *)v + sizeof *out, bytes);
                munmap(v, bytes + sizeof *out);
            }
        }
    }
    close(fd);
    return px;
#else
    (void)out;
    return NULL;
#endif
}
#if defined(_WIN32) || defined(__linux__)
extern volatile int g_audio_muted;   /* apu_core.c */
#endif

void xbox_LaunchMapImage(const char *xbe_name, const char *exe_name)
{
    if (!xbe_name || !exe_name || s_map_count >= LAUNCH_MAPS)
        return;
    snprintf(s_map[s_map_count].xbe, sizeof s_map[0].xbe, "%s", xbe_name);
    snprintf(s_map[s_map_count].exe, sizeof s_map[0].exe, "%s", exe_name);
    s_map_count++;
}

static int name_eq(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

/* The image name the launch path holds: "<device>;<file>"
 * ("\Device\CdRom0;TDGame.xbe"), or a path without a ';' taken whole; only
 * the last component counts. */
static const char *image_name(const char *path)
{
    const char *name = strrchr(path, ';');
    const char *slash;

    name = name ? name + 1 : path;
    slash = strrchr(name, '\\');
    if (slash)
        name = slash + 1;
    slash = strrchr(name, '/');
    if (slash)
        name = slash + 1;
    return name;
}

static int file_exists(const char *path)
{
#if defined(_WIN32)
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
#else
    return access(path, X_OK) == 0;
#endif
}

/* The directory of the running executable, with its trailing separator. */
static int exe_dir(char *out, size_t n)
{
#if defined(_WIN32)
    DWORD len = GetModuleFileNameA(NULL, out, (DWORD)n);
    char *cut;

    if (!len || len >= n)
        return 0;
    cut = strrchr(out, '\\');
    if (!cut)
        return 0;
    cut[1] = 0;
    return 1;
#else
    char *cut;
#if defined(__APPLE__)
    uint32_t sz = (uint32_t)n;
    if (_NSGetExecutablePath(out, &sz) != 0)
        return 0;
#else
    ssize_t len = readlink("/proc/self/exe", out, n - 1);
    if (len <= 0)
        return 0;
    out[len] = 0;
#endif
    cut = strrchr(out, '/');
    if (!cut)
        return 0;
    cut[1] = 0;
    return 1;
#endif
}

int xbox_LaunchHandOff(uint32_t page_va)
{
    static const char hex[] = "0123456789ABCDEF";
    const uint8_t *page;
    const char *exe;
    char path[64];
    char full[1024];
    char *env;
    uint32_t i, used = 0;

    if (!page_va || !s_map_count)
        return 0;
    page = (const uint8_t *)((uintptr_t)page_va + g_xbox_mem_offset);
    for (i = 0; i < sizeof path - 1 && page[8 + i]; i++)
        path[i] = (char)page[8 + i];
    path[i] = 0;
    /* The first executable mapped to that image that is there: a game can
     * map its packaged name and its build tree's name both. */
    {
        const char *name = image_name(path);
        char dir[1024];
        int k, mapped = 0;

        exe = NULL;
        if (!exe_dir(dir, sizeof dir)) {
            fprintf(stderr, "  [LAUNCH] cannot name this executable's folder\n");
            return 0;
        }
        for (k = 0; k < s_map_count && !exe; k++) {
            if (!name_eq(s_map[k].xbe, name))
                continue;
            mapped = 1;
#if defined(_WIN32)
            if (s_map[k].exe[0] == '@') {
                DWORD len;
                if (!getenv(XBOX_LAUNCH_SINGLE_ENV))
                    continue;
                len = GetModuleFileNameA(NULL, full, sizeof full);
                if (len && len < sizeof full)
                    exe = s_map[k].exe;
                continue;
            }
#elif defined(__linux__)
            if (s_map[k].exe[0] == '@') {
                ssize_t len;
                if (!getenv(XBOX_LAUNCH_SINGLE_ENV))
                    continue;
                len = readlink("/proc/self/exe", full, sizeof full - 1);
                if (len > 0) {
                    full[len] = 0;
                    exe = s_map[k].exe;
                }
                continue;
            }
#endif
            if (strlen(dir) + strlen(s_map[k].exe) + 1 > sizeof full)
                continue;
            snprintf(full, sizeof full, "%s%s", dir, s_map[k].exe);
            if (file_exists(full))
                exe = s_map[k].exe;
        }
        if (!exe) {
            fprintf(stderr, "  [LAUNCH] %s for '%s'\n",
                    mapped ? "no mapped executable is beside this one"
                           : "no executable mapped", path);
            return 0;
        }
    }

    for (i = 0; i < LAUNCH_PAGE; i++)
        if (page[i])
            used = i + 1;
    env = (char *)malloc(used * 2 + 1);
    if (!env)
        return 0;
    for (i = 0; i < used; i++) {
        env[i * 2]     = hex[page[i] >> 4];
        env[i * 2 + 1] = hex[page[i] & 15];
    }
    env[used * 2] = 0;

#if defined(_WIN32)
    {
        STARTUPINFOA si;
        PROCESS_INFORMATION pi;
        char cmd[1100];
        char place[128];
        HANDLE shown = NULL;
        BOOL ok;

        if (!SetEnvironmentVariableA(XBOX_LAUNCH_ENV, env)) {
            free(env);
            return 0;
        }
        free(env);
        SetEnvironmentVariableA(XBOX_LAUNCH_IMAGE_ENV, exe[0] == '@' ? exe + 1 : NULL);
        picture_send();
        if (g_xbox_launch_window_state
                && g_xbox_launch_window_state(place, sizeof place)) {
            char ev[64];
            snprintf(ev, sizeof ev, "xboxrecomp-launch-%lu",
                     (unsigned long)GetCurrentProcessId());
            shown = CreateEventA(NULL, TRUE, FALSE, ev);
            if (shown) {
                SetEnvironmentVariableA(XBOX_LAUNCH_WINDOW_ENV, place);
                SetEnvironmentVariableA(XBOX_LAUNCH_EVENT_ENV, ev);
            }
        }
        /* A debug log (RECOMP_STDIO_LOG) gets a file of its own in the
         * child, which would otherwise truncate this one: "<log>.<exe>". */
        {
            char log[600], child_log[800];
            DWORD n = GetEnvironmentVariableA("RECOMP_STDIO_LOG", log, sizeof log);
            if (n && n < sizeof log) {
                snprintf(child_log, sizeof child_log, "%s.%s", log,
                         exe[0] == '@' ? exe + 1 : exe);
                SetEnvironmentVariableA("RECOMP_STDIO_LOG", child_log);
            } else {
                log[0] = 0;
            }
            memset(&si, 0, sizeof si);
            si.cb = sizeof si;
            snprintf(cmd, sizeof cmd, "\"%s\"", full);
            ok = CreateProcessA(full, cmd, NULL, NULL, FALSE, 0, NULL, NULL,
                                &si, &pi);
            if (log[0])
                SetEnvironmentVariableA("RECOMP_STDIO_LOG", log);
        }
        SetEnvironmentVariableA(XBOX_LAUNCH_ENV, NULL);
        if (!ok) {
            fprintf(stderr, "  [LAUNCH] starting %s failed (error %lu)\n",
                    full, (unsigned long)GetLastError());
            return 0;
        }
        CloseHandle(pi.hThread);
        if (shown) {
            /* This window stays, silent, until the new one covers it. */
            HANDLE w[2] = { shown, pi.hProcess };
            AllowSetForegroundWindow(pi.dwProcessId);
            g_audio_muted = 1;
            if (WaitForMultipleObjects(2, w, FALSE, 20000) != WAIT_OBJECT_0)
                fprintf(stderr, "  [LAUNCH] the new image showed no window in 20 s\n");
            CloseHandle(shown);
        }
        CloseHandle(pi.hProcess);
    }
#else
    {
        pid_t pid;
        char *argv[2];
        int rc;
#if defined(__linux__)
        char place[128], num[16];
        int shown[2] = { -1, -1 }, pic;

        if (exe[0] == '@')
            setenv(XBOX_LAUNCH_IMAGE_ENV, exe + 1, 1);
        else
            unsetenv(XBOX_LAUNCH_IMAGE_ENV);
        pic = picture_send();
        if (g_xbox_launch_window_state && g_xbox_launch_window_state(place, sizeof place)
                && pipe2(shown, O_CLOEXEC) == 0) {
            fcntl(shown[1], F_SETFD, 0);        /* the child's end */
            snprintf(num, sizeof num, "%d", shown[1]);
            setenv(XBOX_LAUNCH_WINDOW_ENV, place, 1);
            setenv(XBOX_LAUNCH_EVENT_ENV, num, 1);
        }
#endif

        setenv(XBOX_LAUNCH_ENV, env, 1);
        free(env);
        argv[0] = full;
        argv[1] = NULL;
        rc = posix_spawn(&pid, full, NULL, NULL, argv, environ);
        unsetenv(XBOX_LAUNCH_ENV);
        if (rc != 0) {
            fprintf(stderr, "  [LAUNCH] starting %s failed (%d)\n", full, rc);
            return 0;
        }
#if defined(__linux__)
        if (pic >= 0)
            close(pic);
        if (shown[0] >= 0) {
            /* This window stays, silent, until the new one covers it. */
            struct timespec t0, t;
            struct pollfd pf = { shown[0], POLLIN, 0 };
            int left = 20000, k;
            close(shown[1]);
            g_audio_muted = 1;
            clock_gettime(CLOCK_MONOTONIC, &t0);
            while ((k = poll(&pf, 1, left)) < 0 && errno == EINTR) {
                clock_gettime(CLOCK_MONOTONIC, &t);
                left = 20000 - (int)((t.tv_sec - t0.tv_sec) * 1000
                                     + (t.tv_nsec - t0.tv_nsec) / 1000000);
                if (left <= 0)
                    break;
            }
            if (k <= 0 || !(pf.revents & POLLIN))
                fprintf(stderr, "  [LAUNCH] the new image showed no window in 20 s\n");
            close(shown[0]);
        }
#endif
    }
#endif
    fprintf(stderr, "  [LAUNCH] '%s' -> %s (%u bytes of launch data)\n",
            path, full, used);
    fflush(stderr);
    return 1;
}

static int hexval(int c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

uint32_t xbox_LaunchBootPage(void)
{
    const char *s = getenv(XBOX_LAUNCH_ENV);
    uint32_t va, i;
    uint8_t *page;

    if (!s || !*s)
        return 0;
    va = xbox_ContiguousAlloc(LAUNCH_PAGE, LAUNCH_PAGE);
    if (!va)
        return 0;
    page = (uint8_t *)((uintptr_t)va + g_xbox_mem_offset);
    memset(page, 0, LAUNCH_PAGE);
    for (i = 0; i < LAUNCH_PAGE && s[i * 2] && s[i * 2 + 1]; i++) {
        int hi = hexval(s[i * 2]), lo = hexval(s[i * 2 + 1]);
        if (hi < 0 || lo < 0)
            break;
        page[i] = (uint8_t)(hi << 4 | lo);
    }
#if defined(_WIN32)
    SetEnvironmentVariableA(XBOX_LAUNCH_ENV, NULL);
#else
    unsetenv(XBOX_LAUNCH_ENV);
#endif
    fprintf(stderr, "  [LAUNCH] started with launch data: type=%u titleid=0x%08X,"
            " %u bytes at 0x%08X\n", *(uint32_t *)page, *(uint32_t *)(page + 4),
            i, va);
    return va;
}
