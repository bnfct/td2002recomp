/**
 * Manual function overrides and ICALL diagnostics
 *
 * This file provides:
 *   - recomp_lookup_manual()  : intercept specific Xbox VAs with hand-written code
 *   - recomp_icall_fail_log() : log when an indirect call target can't be resolved
 *   - ICALL trace ring buffer  : globals used by the RECOMP_ICALL macro
 *
 * The recomp pipeline generates an auto-dispatch table (recomp_lookup) that
 * resolves most function addresses. recomp_lookup_manual() is called FIRST,
 * giving you a chance to override any function with a custom implementation.
 *
 * Common reasons to add manual overrides:
 *   - Trace a function to understand call flow (wrap the generated version)
 *   - Fix a function the lifter translated incorrectly
 *   - Stub out a function that crashes (return early, set eax to a safe value)
 *   - Redirect a function to a native implementation (e.g., skip CRT init)
 *   - Intercept D3D/audio calls for custom rendering or sound
 */

#include <stdio.h>
#include "recomp_env.h"
#include <stdint.h>
#include <stddef.h>   /* ptrdiff_t */
#if defined(RECOMP_ENV_HAVE_ENHANCE_KEYS) && defined(__has_include)
#  if __has_include("mod.h")   /* the mod frame, game_mod_frame below */
#    include "mod.h"
#    define GAME_MOD_FRAME 1
#  endif
#endif

/* ── ICALL trace ring buffer ───────────────────────────────── */

/*
 * These globals are written by the RECOMP_ICALL macro (defined in
 * recomp_types.h) every time an indirect call is dispatched. When a
 * crash occurs, the VEH handler or recomp_icall_fail_log() can dump
 * the last 16 call targets to help you trace what happened.
 *
 * The runtime owns them: xbox_kernel defines all three in
 * src/kernel/xbox_memory_layout.c, and recomp_types.h declares them extern.
 * Declare, do not define -- a definition here as well is a duplicate symbol,
 * and a project copied from this template failed to link on all three:
 *
 *   xbox_memory_layout.obj : error LNK2005: g_icall_count already defined
 *                            in recomp_manual.obj
 */
extern volatile uint32_t g_icall_trace[16];
extern volatile uint32_t g_icall_trace_idx;
extern volatile uint64_t g_icall_count;

typedef void (*recomp_func_t)(void);

/* ── Register state (defined in xbox_memory_layout.c) ──────── */

extern __thread uint32_t g_eax;   /* per guest thread, as the runtime defines it */
extern ptrdiff_t g_xbox_mem_offset;

/* ── Manual function overrides ─────────────────────────────── */

/*
 * Return a function pointer to override the given Xbox VA, or NULL
 * to fall through to the auto-generated dispatch table.
 *
 * This is called on every indirect call (RECOMP_ICALL) and every
 * direct call through the dispatch table, so keep it fast. A chain
 * of if-statements on uint32_t compiles to a simple comparison
 * sequence; for large override tables, consider a sorted array
 * with binary search.
 *
 * Examples of common override patterns:
 *
 *   // Trace wrapper: log entry/exit around the generated function
 *   extern void sub_00012345(void);
 *   static void traced_sub_00012345(void) {
 *       fprintf(stderr, "[TRACE] sub_00012345 entered, eax=0x%08X\n", g_eax);
 *       sub_00012345();
 *       fprintf(stderr, "[TRACE] sub_00012345 returned, eax=0x%08X\n", g_eax);
 *   }
 *
 *   // Stub: skip a function entirely (return 0 in eax)
 *   static void stub_00067890(void) {
 *       g_eax = 0;
 *   }
 *
 *   // Fix: replace a broken lifted function with correct C
 *   static void fixed_sub_000ABCDE(void) {
 *       // Read arguments from stack/registers per calling convention
 *       uint32_t arg1 = g_ecx;
 *       uint32_t arg2 = MEM32(g_esp + 4);
 *       // ... correct implementation ...
 *       g_eax = result;
 *   }
 */
recomp_func_t recomp_lookup_manual(uint32_t xbox_va)
{
    /*
     * TODO: Add your overrides here. Examples:
     *
     * if (xbox_va == 0x00012345) return traced_sub_00012345;
     * if (xbox_va == 0x00067890) return stub_00067890;
     * if (xbox_va == 0x000ABCDE) return fixed_sub_000ABCDE;
     */

    (void)xbox_va;
    return (recomp_func_t)0;
}

/* ── The gamma ramp ───────────────────────────────────────────────────────
 *
 * The XDK's D3D writes the title's gamma ramp (D3DDevice_SetGammaRamp, and
 * again at each mode set) into the RAMDAC palette, 256 entries of red,
 * green and blue through the DAC data port at PRMDIO 0x6813C9. On the
 * console the scanout runs every pixel through that table; the D3D11
 * presenter never sees those port writes. sub_000EE9A2 is the XDK routine
 * that writes them (ecx the device, [esp+4] the ramp: red[256], green[256],
 * blue[256]): the wrapper hands the ramp to the presenter, then runs the
 * generated body for the port writes. */
#if defined(_MSC_VER)
#  define TD_TLS __declspec(thread)
#else
#  define TD_TLS __thread
#endif
extern TD_TLS uint32_t g_esp;
extern void xbox_PresentGammaRamp(const uint8_t ramp[3][256]);
extern void sub_000EE9A2_gen(void);

void sub_000EE9A2(void)
{
    uint32_t va = *(volatile uint32_t *)((uintptr_t)(g_esp + 4u) + g_xbox_mem_offset);
    uint8_t ramp[3][256];
    int c, i;

    for (c = 0; c < 3; c++)
        for (i = 0; i < 256; i++)
            ramp[c][i] = *(volatile uint8_t *)((uintptr_t)(va + (uint32_t)(c * 256 + i))
                                               + g_xbox_mem_offset);
    xbox_PresentGammaRamp((const uint8_t (*)[256])ramp);
    sub_000EE9A2_gen();
}

/* ── The camera's side culling planes ─────────────────────────────────────
 *
 * With a wide display.aspect the renderer shows more of the world at the
 * sides, but the game still culls every model at its own 4:3 view's edge.
 * sub_00078900 (ecx: the camera) builds the projection at +0x280 and from it
 * the two unit normals each model is tested against: the sides' at +0x190
 * (m00 and -1, normalised) and the top and bottom's at +0x198. Rebuild the
 * sides' from the projection the player sees: m00 over the frame's widening,
 * and a little more so nothing shows up right at the edge. */
#include <math.h>
#include <stdlib.h>
extern uint32_t nv2a_host_pad_ratio(uint32_t w, uint32_t h);   /* nv2a_backend_common.h */
extern TD_TLS uint32_t g_ecx;
extern void sub_00078900_gen(void);
#define TD_F32(va) (*(volatile float *)((uintptr_t)(uint32_t)(va) + g_xbox_mem_offset))

/* What the 4:3 x scale is multiplied by to cover the frame the player sees;
 * 1 at 4:3. */
static float td_view_scale(void)
{
    uint32_t pad = nv2a_host_pad_ratio(640, 480);

    if (!pad)
        return 1.0f;
    static int nocull = -1;
    if (nocull < 0)
        nocull = getenv("TD_TEST_NOCULL") != NULL;
    if (nocull)   /* tests: compare with nothing culled at the sides */
        return 0.02f;
    return 640.0f / ((640.0f + 2.0f * (float)pad) * 1.02f);
}

void sub_00078900(void)
{
    uint32_t cam = g_ecx;
    float k = td_view_scale(), m00, s;

    sub_00078900_gen();
    if (k == 1.0f)
        return;
    m00 = TD_F32(cam + 0x280) * k;
    s = 1.0f / sqrtf(m00 * m00 + 1.0f);
    TD_F32(cam + 0x190) = m00 * s;
    TD_F32(cam + 0x194) = -s;
}

/* The second test, for a model whose sphere crosses a plane above:
 * sub_000736C0(matrix, box min, box max) takes the box's corners to clip
 * space and drops it when all are past one side of the 4:3 frame. Seven
 * drawing functions use it. Narrow the matrix's x column for the test
 * (row vectors: elements 0, 4, 8, 12) and put it back after. */
extern void sub_000736C0_gen(void);
void sub_000736C0(void)
{
    uint32_t m = *(volatile uint32_t *)((uintptr_t)(g_esp + 4u) + g_xbox_mem_offset);
    float k = td_view_scale(), x[4];
    uint32_t i;

    if (k == 1.0f) {
        sub_000736C0_gen();
        return;
    }
    for (i = 0; i < 4; i++) {
        x[i] = TD_F32(m + i * 16u);
        TD_F32(m + i * 16u) = x[i] * k;
    }
    sub_000736C0_gen();
    for (i = 0; i < 4; i++)
        TD_F32(m + i * 16u) = x[i];
}

/* ── Pong on the loading screen ───────────────────────────────────────────
 *
 * The loading thread plays it: a stick takes over a paddle, and once the race
 * is loaded the main thread (sub_0001FFB0) waits in a loop on sub_0007A8E0
 * for as long as someone plays, until START or A. Each frame's update
 * (sub_0007B020) first clears its count of connected players' pads (0x1B2AE0)
 * and the START/A flag (0x1B2B80), then reads the pads. On the console's one
 * CPU the waiting thread hardly ever saw the cleared count; here it runs
 * beside the loading thread, saw it at once and cut the game off as the race
 * was ready. So the answer comes from the values of the last finished
 * update.
 *
 * The console also loaded for long enough to play; a PC is done in half a
 * second, before the first serve. So with nobody playing the loaded race
 * still waits until Pong has been up for TD_PONG_MS; START or A ends that
 * wait too. */
#define TD_PONG_MS 5000
#if defined(_WIN32)
#include <windows.h>
#else
#include "win32_compat.h"
#endif
#define TD_U32(va) (*(volatile uint32_t *)((uintptr_t)(uint32_t)(va) + g_xbox_mem_offset))
static volatile LONG s_pong_pads, s_pong_quit;
static volatile DWORD s_pong_thread;
static volatile DWORD s_pong_start;     /* tick of its first frame */
static volatile LONG s_pong_released;   /* START and A seen up: the menu's press is over */

extern void sub_0007B020_gen(void);
void sub_0007B020(void)
{
    if (!s_pong_start)
        s_pong_start = GetTickCount() | 1u;
    s_pong_thread = GetCurrentThreadId();
    sub_0007B020_gen();
    if (TD_U32(0x1B2AE0) && !TD_U32(0x1B2B80))
        s_pong_released = 1;
    InterlockedExchange(&s_pong_quit, (LONG)TD_U32(0x1B2B80));
    InterlockedExchange(&s_pong_pads, (LONG)TD_U32(0x1B2AE0));
}

/* 1 while the race should wait for Pong. 0x1B2580: 0 plain loading, 1 loaded
 * and waiting, 2 told to end. */
void sub_0007A8E0(void)
{
    uint32_t state = TD_U32(0x1B2580), wait = 1;
    int loader = GetCurrentThreadId() == s_pong_thread;

    if (!TD_U32(0x1B2620) || !s_pong_pads)
        wait = !loader && s_pong_start && state != 2
            && GetTickCount() - s_pong_start < TD_PONG_MS
            && !(s_pong_released && s_pong_quit);
    else if (!state)
        TD_U32(0x1B2580) = 1;
    else if (s_pong_quit)
        TD_U32(0x1B2580) = 2;
    else if (state == 2)
        wait = 0;
    g_eax = wait;
    g_esp += 4; /* ret */
    if (wait && !loader)
        Sleep(1);   /* the main thread's loop has nothing else to do */
}

/* A paddle's stick (ecx: the pad): -1 up, 1 down, 0 neither. The original
 * reads the two sticks only; the d-pad moves it too, for the keyboard's
 * arrows. */
extern void sub_0007A7E0_gen(void);
void sub_0007A7E0(void)
{
    uint32_t pad = 0x1B2680 + g_ecx * 0x34;

    sub_0007A7E0_gen();
    if (g_eax || !TD_U32(pad + 0x30))
        return;
    if (*(volatile uint8_t *)((uintptr_t)(pad + 0x2C) + g_xbox_mem_offset))
        g_eax = 0xFFFFFFFFu;
    else if (*(volatile uint8_t *)((uintptr_t)(pad + 0x2D) + g_xbox_mem_offset))
        g_eax = 1;
}

/* ── The keyboard in a race ───────────────────────────────────────────────
 *
 * sub_0008E400 reads the pads into 0x1D2348 (0x34 each, a byte per input code
 * from +0x10); sub_0004CAE0 copies them to 0x1E3FA0 and makes the pressed
 * (0x1E3F80) and held (0x1E4080) bits. The menu keys go into the first, for
 * the pause menu, the results and Pong. sub_00024C90 makes a player's driving
 * word (0x1ED490) from the pad and its button set-up: there the menu keys are
 * taken out again and the driving keys put in, so a bound key does its own
 * action whatever the controller's buttons are set to. */
#include "td_controls.h"
#include "keyboard.h"

enum { TDR_A, TDR_B, TDR_Y, TDR_X, TDR_START = 10, TDR_BACK, TDR_UP = 28, TDR_DOWN, TDR_LEFT, TDR_RIGHT };
#define TDR(c) (1u << (c))
#define TD_PAUSED 0x0018D9C8u

static uint32_t s_key_bits;            /* codes only the keyboard holds     */
static uint32_t s_act_down, s_act_new; /* the driving keys, by TDK_*        */

static volatile uint8_t *td_mem8(uint32_t va)
{
    return (volatile uint8_t *)((uintptr_t)va + g_xbox_mem_offset);
}

static uint32_t td_race_mouse(void);

static void td_race_keys(void)
{
    static const struct { uint8_t vk, code; } k[] = {
        { XBOX_VK_UP, TDR_UP }, { XBOX_VK_DOWN, TDR_DOWN }, { XBOX_VK_LEFT, TDR_LEFT },
        { XBOX_VK_RIGHT, TDR_RIGHT }, { XBOX_VK_RETURN, TDR_A }, { XBOX_VK_BACK, TDR_B },
    };
    uint32_t pad = 0x001D2348u + 0x34u * (uint32_t)tdc_key_port(), m = 0, down = 0;
    size_t i;
    int c;

    tdc_race_icons();
    for (c = 0; c < 4 * 32; c++)        /* before the keys' own are written */
        if (*td_mem8(0x001D2348u + 0x34u * (uint32_t)(c / 32) + 0x10u + (uint32_t)(c % 32)) > 64
                && (1u << c % 32 & (TDR(TDR_UP) | TDR(TDR_DOWN) | TDR(TDR_LEFT) | TDR(TDR_RIGHT) | TDR(TDR_A)
                                    | TDR(TDR_B) | TDR(TDR_START))))
            tdc_pad_used(c / 32);
    tdc_device_frame();
    for (i = 0; i < sizeof k / sizeof k[0]; i++)
        if (tdc_vk(k[i].vk))
            m |= TDR(k[i].code);
    if (tdc_down(TDK_PAUSE))
        m |= TDR(TDR_START);
    else if (tdc_vk(XBOX_VK_ESCAPE) && TD_U32(TD_PAUSED))
        m |= TDR(TDR_B);
    m |= td_race_mouse();
    s_key_bits = 0;
    for (c = 0; c < 32; c++)
        if ((m & TDR(c)) && !*td_mem8(pad + 0x10u + (uint32_t)c)) {
            *td_mem8(pad + 0x10u + (uint32_t)c) = 0xFF;
            s_key_bits |= TDR(c);
        }
    for (c = 0; c < TDK_COUNT; c++)
        if (tdc_down(c))
            down |= 1u << c;
    s_act_new = down & ~s_act_down;
    s_act_down = down;
}

extern void sub_00024C90_gen(void);
void sub_00024C90(void)
{
    static float steer;
    uint32_t p = TD_U32(g_esp + 8) & 0xFFFFu, bits, press, held, w;
    int c, left, right;
    float to, step;

    if (p != (uint32_t)tdc_key_port()) {
        sub_00024C90_gen();
        return;
    }
    bits = s_key_bits;
    press = TD_U32(0x1E3F80 + p * 4);
    held = TD_U32(0x1E4080 + p * 4);
    TD_U32(0x1E3F80 + p * 4) = press & ~bits;
    TD_U32(0x1E4080 + p * 4) = held & ~bits;
    for (c = 0; c < 32; c++)
        if (bits & TDR(c))
            *td_mem8(0x1E3FB0 + p * 0x34 + (uint32_t)c) = 0;
    sub_00024C90_gen();
    TD_U32(0x1E3F80 + p * 4) = press;
    TD_U32(0x1E4080 + p * 4) = held;
    for (c = 0; c < 32; c++)
        if (bits & TDR(c))
            *td_mem8(0x1E3FB0 + p * 0x34 + (uint32_t)c) = 0xFF;

    w = TD_U32(0x1ED490 + p * 4);
#define HELD(a) ((s_act_down >> (a)) & 1u)
#define NEW(a)  ((s_act_new >> (a)) & 1u)
    if (HELD(TDK_ACCEL))
        w |= 0xF00u;
    if (HELD(TDK_BRAKE))
        w |= 0xF000u;
    w |= HELD(TDK_HANDBRAKE) << 4 | HELD(TDK_REVCAM) | HELD(TDK_HORN) << 5 | NEW(TDK_HORN) << 6
       | NEW(TDK_CAM) << 1 | NEW(TDK_GEARUP) << 2 | NEW(TDK_GEARDOWN) << 3 | NEW(TDK_LIGHTS) << 7;
    /* A key is all or nothing: smooth turns the wheel over a sixth of a
     * second and lets it back twice as fast. */
    left = (int)HELD(TDK_LEFT);
    right = (int)HELD(TDK_RIGHT);
    to = 127.0f * (float)(right - left);
    step = to == 0.0f || to * steer < 0.0f ? 26.0f : 13.0f;
    if (tdc_get(TDC_STEER))
        step = 255.0f;
    steer = steer < to ? (steer + step > to ? to : steer + step)
                       : (steer - step < to ? to : steer - step);
    if (left || right || (steer != 0.0f && !(w & 0xFF0000u)))
        w = (w & ~0xFF0000u) | ((uint32_t)(int32_t)steer & 0xFFu) << 16;
    s_act_new = 0;
    TD_U32(0x1ED490 + p * 4) = w;
}

/* ── The mouse in the race's menus ────────────────────────────────────────
 *
 * Every text goes through sub_0004D290 (x, y, text id, string or 0). The
 * pause menu (0x1EBC90, drawn by sub_0003B490) has its selection at +0xB8,
 * its count at +0xBE and 0x14 bytes an entry from +0x14: text id, action,
 * submenu, a volume's address, ...; the results' menu (0x1EBC38, drawn by
 * sub_0003E5B0) its selection at +0x98 and pairs of text id and action at
 * *(+0xA0). An entry under the pointer is made the selected one; a click
 * is A, on a volume the level under it. */
#define TD_MENU  0x001EBC90u
#define TD_MENU2 0x001EBC38u
struct race_row { float x, y; uint32_t id; int n; };
static struct race_row s_row[2][24];
static int s_rows[2], s_rows_now, s_rows_menu, s_row_seen;
static float s_slide_x, s_slide_y[16];

static float td_float(uint32_t va)
{
    union { uint32_t u; float f; } v;

    v.u = TD_U32(va);
    return v.f;
}

/* Called by sub_0004D290 below, before the text is moved for the window. */
static void td_race_text(void)
{
    if (s_rows[s_rows_now] < 24) {
        struct race_row *r = &s_row[s_rows_now][s_rows[s_rows_now]++];

        r->x = td_float(g_esp + 4);
        r->y = td_float(g_esp + 8);
        r->id = TD_U32(g_esp + 12);
        r->n = -1;
        if (s_rows_menu == 1 && r->x == 0.5f && r->y > 0.41f
                && s_row_seen < 8 && r->id == TD_U32(TD_U32(TD_MENU) + 0x14 + (uint32_t)s_row_seen * 0x14))
            r->n = s_row_seen++;
        else if (s_rows_menu == 2 && s_row_seen < 6
                && r->id == TD_U32(TD_U32(TD_U32(TD_MENU2) + 0xA0) + (uint32_t)s_row_seen * 8))
            r->n = s_row_seen++;
        if (tdc_trace() && s_rows_menu)
            fprintf(stderr, "[UI] race menu %d text %.3f %.3f id %X row %d\n", s_rows_menu, r->x, r->y,
                    r->id, r->n);
    }
}

/* A volume's bar: (entry, x, y). */
extern void sub_0003B310_gen(void);
void sub_0003B310(void)
{
    uint32_t n = TD_U32(g_esp + 4);

    if (n < 16) {
        s_slide_x = td_float(g_esp + 8);
        s_slide_y[n] = td_float(g_esp + 12);
        if (tdc_trace())
            fprintf(stderr, "[UI] race volume %u at %.1f %.1f\n", n, s_slide_x, s_slide_y[n]);
    }
    sub_0003B310_gen();
}

static void td_now_playing(void);
extern void sub_0003B490_gen(void);
void sub_0003B490(void)
{
    s_rows_menu = TD_U32(0x18DE88) && TD_U32(TD_MENU) ? 1 : 0;
    s_row_seen = 0;
    sub_0003B490_gen();
    if (s_rows_menu) {
        s_rows_menu = 0;                /* its lines are not the menu's     */
        td_now_playing();
    }
}

/* ── Music: Custom Music, and the song's name on the Pause screen ─────────
 *
 * The race's half of what td2002/src/recomp_manual.c does for the menus; the
 * profile is *0x197770 here. */
#include <stdio.h>
#include <string.h>
#include "../../td2002/src/td_music.h"
#define TD_PROFILE TD_U32(0x00197770u)
extern uint32_t recomp_guest_alloc(uint32_t size, uint32_t align);
extern void sub_00060280_gen(void);
extern void sub_0007C1E0_gen(void);
extern void sub_0007C390_gen(void);

/* The race's song: (its number). */
void sub_00060280(void)
{
    if (!tdm_count())
        TD_U32(TD_PROFILE + 0x4BCu) &= ~1u;
    sub_00060280_gen();
}

/* A song by its path. */
void sub_0007C1E0(void)
{
    tdm_default((const char *)((uintptr_t)TD_U32(g_esp + 4u) + g_xbox_mem_offset));
    sub_0007C1E0_gen();
}

/* A soundtrack's songs: (its id). */
void sub_0007C2E0(void)
{
    g_eax = (uint32_t)tdm_count();
    g_esp += 4;
}

static uint32_t s_kept_n, s_kept_at;    /* see sub_0007C490 */

/* Plays (soundtrack, song). */
void sub_0007C240(void)
{
    static uint32_t path;

    if (!path && (path = recomp_guest_alloc(32, 16)))
        strcpy((char *)((uintptr_t)path + g_xbox_mem_offset), "music\\AB-MILK.wma");
    if (path) {
        tdm_play((int)TD_U32(g_esp + 8u));
        s_kept_n = s_kept_at = 0;
        TD_U32(g_esp + 4u) = path;
        sub_0007C1E0_gen();
        return;
    }
    g_esp += 4;
}

/* A paused race stops an own song where it is. The game only turns the volume
 * down (0x1B6B58 is set from then until it goes on) and lets its stream of
 * sixteen 8 KB blocks run. So what waits in the stream is kept, silence goes
 * round meanwhile, and the kept blocks go back in when the race does. */
#define TD_BLOCKS 16u
#define TD_BLOCK  0x2000u
static uint8_t s_kept[TD_BLOCKS][TD_BLOCK];
static uint32_t s_block_no[TD_BLOCKS], s_block_next;
static int s_song_held;

static uint8_t *td_block(uint32_t i)
{
    return (uint8_t *)((uintptr_t)(TD_U32(0x001B3558u) + i * TD_BLOCK) + g_xbox_mem_offset);
}

/* The blocks the stream has yet to finish, in playing order. */
static uint32_t td_waiting(uint32_t *l)
{
    uint32_t i, k, n = 0;

    for (i = 0; i < TD_BLOCKS; i++) {
        if (TD_U32(0x001B2F98u + i * 4u) != 0x8000000Au)
            continue;
        for (k = n++; k && (int32_t)(s_block_no[l[k - 1]] - s_block_no[i]) > 0; k--)
            l[k] = l[k - 1];
        l[k] = i;
    }
    return n;
}

/* The stream's turn, once a frame. */
extern void sub_0007C490_gen(void);
void sub_0007C490(void)
{
    int hold = tdm_custom() && TD_U32(0x001B6B58u);
    uint32_t l[TD_BLOCKS], i, n;

    if (hold != s_song_held && (TD_U32(0x001B355Cu) & 1u) && TD_U32(0x001B3558u)) {
        n = td_waiting(l);
        if (hold) {
            /* paused again before all was back: that comes after these */
            uint32_t left = s_kept_n - s_kept_at;

            if (left > TD_BLOCKS - n)
                left = TD_BLOCKS - n;
            memmove(s_kept[n], s_kept[s_kept_at], left * TD_BLOCK);
            for (i = 0; i < n; i++) {
                memcpy(s_kept[i], td_block(l[i]), TD_BLOCK);
                memset(td_block(l[i]), 0, TD_BLOCK);
            }
            s_kept_n = n + left;
            s_kept_at = 0;
        } else {
            for (i = 1; i < n && s_kept_at < s_kept_n; i++)     /* 0 is being played */
                memcpy(td_block(l[i]), s_kept[s_kept_at++], TD_BLOCK);
        }
        fprintf(stderr, "[MUSIC] custom song %s, %u blocks\n", hold ? "held" : "goes on", s_kept_n);
    }
    s_song_held = hold;
    sub_0007C490_gen();
}

/* One 8 KB block: (its number). */
void sub_0007C390(void)
{
    uint32_t i = TD_U32(g_esp + 4u);

    if (i < TD_BLOCKS)
        s_block_no[i] = s_block_next++;
    if (!tdm_custom()) {
        sub_0007C390_gen();
        return;
    }
    if (s_song_held)
        memset(td_block(i), 0, TD_BLOCK);
    else if (s_kept_at < s_kept_n)
        memcpy(td_block(i), s_kept[s_kept_at++], TD_BLOCK);
    else
        tdm_fill(td_block(i), TD_BLOCK);
    if (TD_U32(TD_PROFILE + 0x4BCu) & 1u)
        TD_U32(TD_PROFILE + 0x4BCu) = (TD_U32(TD_PROFILE + 0x4BCu) & ~0x1FFFEu)
                                    | ((uint32_t)tdm_index() & 0xFFFFu) << 1;
    g_eax = 0;
    g_esp += 4;
}

extern void sub_0004D0A0(void);
extern void sub_0004D0B0(void);
extern void sub_0004D0E0(void);
extern void sub_0004D140(void);
extern void sub_0004D150(void);
extern void sub_0004D290(void);

static uint32_t td_call(void (*fn)(void), int n, const uint32_t *arg)
{
    uint32_t esp = g_esp;
    int i;

    for (i = n - 1; i >= 0; i--) {
        g_esp -= 4;
        TD_U32(g_esp) = arg[i];
    }
    g_esp -= 4;
    TD_U32(g_esp) = 0;
    fn();
    g_esp = esp;
    return g_eax;
}

static uint32_t td_bits(float f)
{
    union { float f; uint32_t u; } v;

    v.f = f;
    return v.u;
}

static void td_line(float x, float y, float scale, uint32_t colour, const char *text)
{
    static uint32_t room;
    uint32_t a[4] = { td_bits(x), td_bits(y), 0, 0 }, sc = td_bits(scale);
    char *to;

    if (!text[0] || (!room && !(room = recomp_guest_alloc(128, 16))))
        return;
    to = (char *)((uintptr_t)room + g_xbox_mem_offset);
    snprintf(to, 128, "%s", text);
    if (strlen(to) > 40)
        strcpy(to + 37, "...");
    a[3] = room;
    td_call(sub_0004D140, 1, &sc);
    td_call(sub_0004D0A0, 1, &colour);
    td_call(sub_0004D290, 4, a);
}

/* Title, artist and album, small, in the lower right corner: under the
 * button prompts, its last line always at the same height. */
static float td_hud_corner(void);
static void td_now_playing(void)
{
    struct tdm_song s;
    uint32_t keep[24], style = 1, right = 1;
    /* the corner the race HUD keeps to: display.hud picks it */
    float x = 0.93f + td_hud_corner(), y;
    int i;

    if (!tdm_info(&s))
        return;
    for (i = 0; i < 24; i++)
        keep[i] = TD_U32(0x00197B70u + 4u * (uint32_t)i);
    td_call(sub_0004D150, 1, &style);
    td_call(sub_0004D0E0, 1, &right);
    y = 0.968f - (s.album[0] ? 0.089f : s.artist[0] ? 0.063f : 0.030f);
    td_line(x, y, 0.45f, 0xFFCB8500u, "NOW PLAYING");
    td_line(x, y + 0.030f, 0.6f, 0xFFFFFFFFu, s.title);
    td_line(x, y + 0.063f, 0.5f, 0xFFC8C8C8u, s.artist);
    td_line(x, y + 0.089f, 0.45f, 0xFF909090u, s.album);
    for (i = 0; i < 24; i++)
        TD_U32(0x00197B70u + 4u * (uint32_t)i) = keep[i];
}

extern void sub_0003E5B0_gen(void);
void sub_0003E5B0(void)
{
    s_rows_menu = 2;
    s_row_seen = 0;
    sub_0003E5B0_gen();
    s_rows_menu = 0;
}

static uint32_t td_race_mouse(void)
{
    static uint32_t inject;
    static int hold, level = -1, level_row;
    struct race_row *l = s_row[s_rows_now];
    struct tdc_mouse m;
    int i, n = s_rows[s_rows_now], menu = 0, prompt = 0;
    uint32_t menu1 = TD_U32(TD_MENU), menu2 = TD_U32(TD_MENU2);

    if (hold && --hold > 2)
        return inject;
    if (!n && !TD_U32(TD_PAUSED))
        n = 0;
    for (i = 0; i < n; i++) {
        menu |= l[i].n >= 0;
        prompt |= l[i].id == 0x2C || l[i].id == 0x2B;
    }
    tdc_mouse_take(&m, menu || prompt);
    s_rows_now ^= 1;
    s_rows[s_rows_now] = 0;
    if (hold)
        return 0;
    inject = 0;
    if (level >= 0 && TD_U32(0x18DE88) && menu1) {      /* a volume on its way */
        uint32_t at = TD_U32(menu1 + 0x20 + (uint32_t)level_row * 0x14);
        int now = at ? *(volatile uint16_t *)((uintptr_t)at + g_xbox_mem_offset) : level;

        if (now == level)
            level = -1;
        else
            inject = TDR(now < level ? TDR_RIGHT : TDR_LEFT);
    } else if (m.right && (menu || prompt)) {
        inject = TDR(TDR_B);
    } else if (m.wheel && menu) {
        inject = TDR(m.wheel > 0 ? TDR_UP : TDR_DOWN);
    } else if (m.inside && (m.moved || m.left)) {
        for (i = 0; i < n; i++) {
            float half = l[i].n >= 0 ? 0.17f : 0.1f, x = l[i].x;
            float tall = TD_U32(0x18DE88) && menu1 ? 0.025f : 0.0208f;

            if (l[i].n >= 0 && x < 0.45f)
                x += half;                              /* from its left edge */
            if (l[i].n >= 0 && m.y > l[i].y - tall && m.y <= l[i].y + tall
                    && m.x > x - half && m.x < x + half) {
                volatile uint16_t *sel = (volatile uint16_t *)((uintptr_t)
                    (TD_U32(0x18DE88) && menu1 ? menu1 + 0xB8 : menu2 + 0x98) + g_xbox_mem_offset);

                if (!(TD_U32(0x18DE88) && menu1) || TD_U32(menu1 + 0x18 + (uint32_t)l[i].n * 0x14)) {
                    *sel = (uint16_t)l[i].n;
                    if (m.left)
                        inject = TDR(TDR_A);
                }
            }
            if (m.left && l[i].n < 0 && m.y > l[i].y - 0.035f && m.y < l[i].y + 0.035f
                    && m.x > l[i].x - 0.05f && m.x < l[i].x + 0.15f)
                inject |= l[i].id == 0x2C ? TDR(TDR_A) : l[i].id == 0x2B ? TDR(TDR_B) : 0;
        }
        if (TD_U32(0x18DE88) && menu1)
            for (i = 0; i < 8 && i < *(volatile uint16_t *)((uintptr_t)(menu1 + 0xBE) + g_xbox_mem_offset); i++) {
                uint32_t at = TD_U32(menu1 + 0x20 + (uint32_t)i * 0x14);
                float y = s_slide_y[i] / 480.0f;

                if (at && m.x > 0.40f && m.x < 0.60f && m.y > y - 0.02f && m.y < y + 0.03f) {
                    *(volatile uint16_t *)((uintptr_t)(menu1 + 0xB8) + g_xbox_mem_offset) = (uint16_t)i;
                    if (m.left) {
                        level_row = i;
                        level = (int)((m.x - 270.0f / 640.0f) / (100.0f / 640.0f) * 10.0f + 0.5f);
                        level = level < 0 ? 0 : level > 10 ? 10 : level;
                    }
                    inject = 0;
                }
            }
    }
    if (inject)
        hold = 5;                       /* two polls down, two up           */
    return inject;
}

/* A pad the game missed: sub_0008E400 opens a pad only on the one frame its
 * arrival is reported, and never tries again. In 3 of some 25 test starts the
 * race's pad stayed dead through Pong, the USB side having enumerated it (an
 * open that failed or a report lost to an interrupt; not pinned down). A
 * connected port (0xFA7B4) with no handle (0x1D1CD8, 0xDC apart) for a few
 * polls is reported again: its change bit set, its previous bit clear. */
extern void sub_0008E400_gen(void);
void sub_0008E400(void)
{
    static int missed[4];
    uint32_t p;

    for (p = 0; p < 4; p++) {
        if (!(TD_U32(0xFA7B4) & (1u << p)) || TD_U32(0x1D1CD8 + p * 0xDC)
                || (TD_U32(0xFA7B4 + 4) & (1u << p))) {
            missed[p] = 0;
        } else if (++missed[p] >= 6) {
            missed[p] = 0;
            fprintf(stderr, "[td-pad] port %u is connected but not open: reported again\n", p);
            TD_U32(0xFA7B4 + 8) &= ~(1u << p);
            TD_U32(0xFA7B4 + 4) |= 1u << p;
        }
    }
    sub_0008E400_gen();
    td_race_keys();
}

/* Tests: TD_TEST_TRACK=n starts race track n (0..38) in place of the one the
 * menu saved, as one player on the pad instead of the recorded demo, so any
 * city and time of day can be loaded directly. sub_0004CCA0 loads the saved
 * race; 0x197774 points at it. */
extern void sub_0004CCA0_gen(void);
void sub_0004CCA0(void)
{
    const char *t = getenv("TD_TEST_TRACK");

    sub_0004CCA0_gen();
    if (t) {
        uint32_t race = *(volatile uint32_t *)((uintptr_t)0x197774 + g_xbox_mem_offset);
        volatile uint8_t *r = (volatile uint8_t *)((uintptr_t)race + g_xbox_mem_offset);
        fprintf(stderr, "[td-test] track %u -> %s, demo %u, players %u\n",
                *(volatile uint16_t *)(r + 0x10), t, *(volatile uint32_t *)(r + 0xE0),
                *(volatile uint32_t *)(r + 0xC8));
        *(volatile uint16_t *)(r + 0x10) = (uint16_t)atoi(t);
        *(volatile uint32_t *)(r + 0xE0) = 0;
        *(volatile uint32_t *)(r + 0xC8) = 1;
        *(volatile uint32_t *)(r + 0xD8) = 0xFFFFFFFFu;
    }
}

/* ── The HUD on a wide picture ────────────────────────────────────────────
 *
 * The race HUD (sub_000408E0) is laid out for 640 columns. Each element is
 * one function that takes its position; the wrappers below note the side it
 * stands on, and whatever it queues meanwhile moves out to the edge that
 * display.hud picks. Three calls take everything the HUD draws:
 *
 *   sub_000872F0  a picture: x of its two sides at +0x10 and +0x14
 *   sub_000872C0  a turned picture: x of its corners at +0x10..+0x1C
 *   sub_0004D290  text: x, y as fractions of the screen, ...
 *
 * The first two copy the item, so it is put back afterwards. The corner map
 * (sub_00046BA0) draws its streets in a view of its own with a small
 * viewport, which the renderer moves (nv2a_pb_vk.c, set_vp), and the frame
 * around it in the HUD's view (0x18D95C), moved here. sub_00078530 picks the
 * view.
 *
 * Two players side by side (0x18D93C == 2) keep the original places: each
 * half has its own left and right. */
#include "nv2a_backend_common.h"
#include "kernel/recomp_guest_call.h"

extern TD_TLS uint32_t g_ecx, g_edx, g_ebx, g_esi, g_edi;
extern void sub_00078530_gen(void);
extern void sub_000872F0_gen(void);
extern void sub_000872C0_gen(void);
extern void sub_0004D290_gen(void);
extern void sub_00046BA0_gen(void);
extern void sub_000408E0_gen(void);

static uint32_t s_hud_view;
static int s_hud_side;

static volatile uint32_t *td_guest32(uint32_t va)
{
    return (volatile uint32_t *)((uintptr_t)va + g_xbox_mem_offset);
}

/* How far what is queued now goes, in the game's pixels. */
static float td_hud_by(void)
{
    if (s_hud_side == NV2A_HUD_NONE || s_hud_view != *td_guest32(0x0018D95Cu))
        return 0.0f;
    return (float)nv2a_hud_shift(640, 480, nv2a_host_pad(640, 480), s_hud_side);
}

void sub_00078530(void)
{
    s_hud_view = *td_guest32(g_esp + 4u);
    sub_00078530_gen();
}

static void td_hud_item(int n, void (*body)(void))
{
    uint32_t va = *td_guest32(g_esp + 4u);
    float by = td_hud_by(), was[4];
    int i;

    for (i = 0; i < n && by != 0.0f; i++) {
        was[i] = TD_F32(va + 0x10u + 4u * (uint32_t)i);
        TD_F32(va + 0x10u + 4u * (uint32_t)i) = was[i] + by;
    }
    body();
    for (i = 0; i < n && by != 0.0f; i++)
        TD_F32(va + 0x10u + 4u * (uint32_t)i) = was[i];
}

void sub_000872F0(void)
{
    td_hud_item(2, sub_000872F0_gen);
}

void sub_000872C0(void)
{
    td_hud_item(4, sub_000872C0_gen);
}

/* A text that names a button names the key while the keys are in use: its own
 * string (the fourth argument) in place of the table's. */
extern void sub_0004D6E0(void);
static void td_race_words(void)
{
    static uint32_t room;
    char key[32];
    uint32_t eax = g_eax, ecx = g_ecx, edx = g_edx, id = *td_guest32(g_esp + 12), str = 0;

    if (*td_guest32(g_esp + 16) || !tdc_keys_used())
        return;
    if (!room && !(room = recomp_guest_alloc(384, 16)))
        return;
    g_esp -= 8;
    td_guest32(g_esp)[1] = id;
    td_guest32(g_esp)[0] = 0;
    sub_0004D6E0();                     /* the text's address               */
    g_esp += 4;
    str = g_eax;
    g_eax = eax;
    g_ecx = ecx;
    g_edx = edx;
    tdc_key_text(tdc_bound(TDK_PAUSE), key, sizeof key);
    if (str && tdc_key_words((const char *)((uintptr_t)str + g_xbox_mem_offset), key,
                             (char *)((uintptr_t)room + g_xbox_mem_offset), 384))
        *td_guest32(g_esp + 16) = room;
}

void sub_0004D290(void)
{
    td_race_text();
    td_race_words();
    float by = td_hud_by();

    if (by != 0.0f)
        TD_F32(g_esp + 4u) += by / 640.0f;
    sub_0004D290_gen();
}

/* The side of an element whose position (x, y, scale floats) is at va. */
static int td_hud_side(uint32_t va)
{
    float x = TD_F32(va);

    if (*td_guest32(0x0018D93Cu) == 2)
        return NV2A_HUD_NONE;
    return x < 213.0f ? NV2A_HUD_LEFT : x > 427.0f ? NV2A_HUD_RIGHT : NV2A_HUD_NONE;
}

static void td_hud_piece(int side, void (*body)(void))
{
    int was = s_hud_side;

    s_hud_side = side;
    body();
    s_hud_side = was;
}

void sub_00046BA0(void)
{
    td_hud_piece(NV2A_HUD_LEFT, sub_00046BA0_gen);
}

/* The HUD's frame: from here on the renderer lets 2D past the 4:3 columns. */
void sub_000408E0(void)
{
    nv2a_aspect_hud_set(nv2a_hud_fit() != NV2A_HUD_FIT_4_3
                        && *td_guest32(0x0018D93Cu) != 2, 640, 480);
    sub_000408E0_gen();
}

/* How far right of the 4:3 picture that HUD's right side stands, of its width. */
static float td_hud_corner(void)
{
    int on = nv2a_hud_fit() != NV2A_HUD_FIT_4_3 && *td_guest32(0x0018D93Cu) != 2;

    nv2a_aspect_hud_set(on, 640, 480);
    return on ? (float)nv2a_hud_shift(640, 480, nv2a_host_pad(640, 480), NV2A_HUD_RIGHT) / 640.0f : 0.0f;
}

extern void sub_0003DDA0_gen(void);
void sub_0003DDA0(void)
{
    td_hud_piece(td_hud_side(*td_guest32(g_esp + 4u)), sub_0003DDA0_gen);
}

extern void sub_0003DE10_gen(void);
void sub_0003DE10(void)
{
    td_hud_piece(td_hud_side(*td_guest32(g_esp + 4u)), sub_0003DE10_gen);
}

extern void sub_000393B0_gen(void);
void sub_000393B0(void)
{
    td_hud_piece(td_hud_side(g_eax), sub_000393B0_gen);
}

extern void sub_000380B0_gen(void);
void sub_000380B0(void)
{
    td_hud_piece(td_hud_side(g_eax), sub_000380B0_gen);
}

extern void sub_0003A290_gen(void);
void sub_0003A290(void)
{
    td_hud_piece(td_hud_side(g_eax), sub_0003A290_gen);
}

extern void sub_0003CF40_gen(void);
void sub_0003CF40(void)
{
    td_hud_piece(td_hud_side(*td_guest32(g_esp + 4u)), sub_0003CF40_gen);
}

extern void sub_0003C190_gen(void);
void sub_0003C190(void)
{
    td_hud_piece(td_hud_side(g_ecx), sub_0003C190_gen);
}

extern void sub_0003C500_gen(void);
void sub_0003C500(void)
{
    td_hud_piece(td_hud_side(*td_guest32(g_esp + 4u)), sub_0003C500_gen);
}

extern void sub_0003D570_gen(void);
void sub_0003D570(void)
{
    td_hud_piece(td_hud_side(*td_guest32(g_esp + 4u)), sub_0003D570_gen);
}

extern void sub_00039E70_gen(void);
void sub_00039E70(void)
{
    td_hud_piece(td_hud_side(*td_guest32(g_esp + 4u)), sub_00039E70_gen);
}

extern void sub_00039FD0_gen(void);
void sub_00039FD0(void)
{
    td_hud_piece(td_hud_side(g_edi), sub_00039FD0_gen);
}

extern void sub_000392D0_gen(void);
void sub_000392D0(void)
{
    td_hud_piece(td_hud_side(g_esi), sub_000392D0_gen);
}

/* ── The mod frame ─────────────────────────────────────────── */

/*
 * The toolkit's mods (and the menu's Mods page toggles and settings) run
 * from xbox_mod_frame, which the title's glue must call once per guest
 * frame on the guest's thread. Without that call no mod ever runs, though
 * the layer loads and the menu lists them. The toolkit cannot place it: the
 * frame's end is a game address. Wrap one function the game calls once a
 * frame and call game_mod_frame() from the wrapper:
 *
 *   - D3DDevice_Swap (or Present), after the generated body: every draw of
 *     the frame comes before it, so the call closes the frame;
 *   - or the pad poll, after the generated body, so a mod's writes land
 *     before the update and draws that read them.
 *
 * Find the VA from the XDK library matches or a call trace. Declaring
 * sub_XXXXXXXX_gen below makes the recompiler emit the generated body under
 * that name, with this file as game.toml's [pipeline] exclude_manual (`xbr
 * recomp` again after the edit), so the wrapper owns sub_XXXXXXXX:
 *
 *   extern void sub_XXXXXXXX_gen(void);
 *
 *   void sub_XXXXXXXX(void)
 *   {
 *       sub_XXXXXXXX_gen();
 *       game_mod_frame();
 *   }
 *
 * Built without the layer (-DXBOXRECOMP_ENHANCE=OFF) it does nothing, and
 * the wrapper is the generated call. Not static: until a wrapper calls it,
 * an unused static would warn in every new game.
 */
void game_mod_frame(void);

void game_mod_frame(void)
{
#ifdef GAME_MOD_FRAME
    xbox_mod_frame();
#endif
}

/* ── ICALL failure logging ─────────────────────────────────── */

/*
 * Called when RECOMP_ICALL cannot resolve a target address.
 * This usually means one of:
 *   - A vtable dispatch to an address not in the dispatch table
 *   - A function pointer loaded from uninitialized or corrupt memory
 *   - A kernel thunk address that the bridge doesn't handle
 *
 * During early bring-up you will see many of these. Most are harmless
 * (the ICALL macro pops the dummy return address and continues).
 * Focus on the ones that cause crashes or incorrect behavior.
 */
void recomp_icall_fail_log(uint32_t va)
{
    fprintf(stderr, "[ICALL] Failed to resolve VA 0x%08X (total calls: %llu)\n",
            va, (unsigned long long)g_icall_count);

    /* Dump last 16 call targets from the ring buffer */
    fprintf(stderr, "  Recent ICALL targets:\n");
    for (int i = 0; i < 16; i++) {
        int idx = (g_icall_trace_idx - 16 + i) & 15;
        if (g_icall_trace[idx])
            fprintf(stderr, "    [%2d] 0x%08X\n", i, g_icall_trace[idx]);
    }
    fflush(stderr);
}

/* An indirect call whose target is not code: a null or wild function pointer.
 *
 * Skipping these is right -- calling a data address is worse -- but skipping
 * them *silently* is not. They almost always arrive inside a loop, so the
 * symptom is a hang with no output rather than a diagnosable null vtable call.
 *
 * Rate-limited per address: a spin can produce millions of these, and the
 * useful information is which addresses occur, not how often.
 */
void recomp_icall_not_code_log(uint32_t va)
{
    enum { SLOTS = 16 };
    static uint32_t seen[SLOTS];
    static uint64_t hits[SLOTS];
    static int count;
    int i;

    for (i = 0; i < count; i++)
        if (seen[i] == va)
            break;
    if (i == count) {
        if (count == SLOTS)
            return;
        seen[count] = va;
        hits[count] = 0;
        count++;
    }
    hits[i]++;
    /* Report at 1, 10, 100, 1000 ... rather than once. A single line says a
     * wild pointer was skipped; the progression says it is being skipped in a
     * loop, which is the difference between a curiosity and the reason the
     * title is hung. */
    {
        uint64_t n = hits[i];
        while (n >= 10 && n % 10 == 0)
            n /= 10;
        if (n != 1)
            return;
    }
    fprintf(stderr, "[ICALL] target 0x%08X is not code -- skipped %llu time(s) "
                    "(null or wild function pointer, at call #%llu)\n",
            va, (unsigned long long)hits[i],
            (unsigned long long)g_icall_count);
    fflush(stderr);
}

/* ── Untranslated instructions ───────────────────────────────────────────
 *
 * The lifter emits RECOMP_UNIMPL(text, va) at every instruction it has no
 * translation for, in place of the bare comment it used to leave. The
 * instruction is still a no-op; this only stops the omission being silent.
 * RECOMP_UNIMPL_TRAP=1 aborts at the first hit, at the guest address of the
 * cause rather than wherever the damage surfaces. */
#include <stdlib.h>

void recomp_unimpl(const char *text, uint32_t va)
{
    static int printed;
    const char *trap = recomp_env(RENV_UNIMPL_TRAP);
    int stop = trap && *trap && *trap != '0';

    if (printed < 50 || stop) {
        printed++;
        fprintf(stderr,
                "[UNIMPL] untranslated instruction REACHED: `%s` at 0x%08X"
                " (a no-op; set RECOMP_DEBUG=unimpl_trap to stop here)\n",
                text, va);
        fflush(stderr);
    }
    if (stop) abort();
}

/* D3D KickOff: it stores DMA_PUT as its last act, which nothing else tells
 * the sleeping renderer thread. Wake it for the new commands. */
extern void xbox_Nv2aPutPoke(void);
extern void sub_000EDA20_gen(void);
void sub_000EDA20(void)
{
    sub_000EDA20_gen();
    xbox_Nv2aPutPoke();
}
extern void sub_000EDA90_gen(void);
void sub_000EDA90(void)
{
    sub_000EDA90_gen();
    xbox_Nv2aPutPoke();
}

/* ── The cars' reflections ────────────────────────────────────────────────
 *
 * sub_000799C0 draws the cube map the cars reflect, two of its six faces a
 * frame, so a reflection moved at 20 pictures a second. Three calls draw all
 * of it. It takes one argument and leaves its registers alone; the stack is
 * put back before each. TD_TEST_REFL=1: the console's way, to compare. */
extern void sub_000799C0_gen(void);
void sub_000799C0(void)
{
    static int calls;
    uint32_t esp = g_esp;
    int i;

    if (!calls)
        calls = getenv("TD_TEST_REFL") ? 1 : 3;
    for (i = 0; i < calls; i++) {
        g_esp = esp;
        sub_000799C0_gen();
    }
}

/* Tests: TD_TEST_TALK=1 makes a race a story race with six named drivers and
 * has one of them after another shout, overtaking and overtaken in turn.
 * sub_00062470 loads the lines (driver number at 0x18DA16 + 0x3C * car),
 * sub_00060AA0 plays what is queued at 0x1E3720 + 8 * car {who, which}. */
extern void sub_00062470_gen(void);
extern void sub_00060AA0_gen(void);
#define TD_M32(va) (*(volatile uint32_t *)((uintptr_t)(uint32_t)(va) + g_xbox_mem_offset))
#define TD_M8(va) (*(volatile uint8_t *)((uintptr_t)(uint32_t)(va) + g_xbox_mem_offset))

void sub_00062470(void)
{
    if (getenv("TD_TEST_TALK")) {
        int first = atoi(getenv("TD_TEST_TALK")), i, n = (int)TD_M32(0x18D9D8);

        TD_M32(0x18DE6C) = 1;
        for (i = 1; i < n; i++)
            TD_M8(0x18DA16 + i * 0x3C) = (uint8_t)(2 + (first + i - 1) % 15);
        fprintf(stderr, "[talk] %d cars\n", n);
    }
    sub_00062470_gen();
}

void sub_00060AA0(void)
{
    static unsigned tick, k;
    uint32_t car, who, slot, own;

    if (!getenv("TD_TEST_TALK") || TD_M32(0x18D9D8) < 2) {
        sub_00060AA0_gen();
        return;
    }
    car = TD_M32(0x19C9A8);
    slot = 0x1E3720 + car * 8;
    own = TD_M32(TD_M32(0x19C9B4) + 0x520);
    if (++tick % 420 == 0) {
        who = 1 + k / 2 % (TD_M32(0x18D9D8) - 1);
        TD_M32(slot) = who;
        TD_M32(slot + 4) = k & 1;
        TD_M32(0x17D97C) = 0;
        sub_00060AA0_gen();
        fprintf(stderr, "[talk] car %u driver %u %s voice %08X\n", who, TD_M8(0x18DA16 + who * 0x3C),
                k & 1 ? "SP" : "SO", TD_M32(own + 0x3C));
        k++;
        return;
    }
    sub_00060AA0_gen();
}

/* Car shadows stay on the road the car drives on.
 *
 * The title projects a car's silhouette along the sunlight onto every road
 * mesh within 20 units, so a car on a bridge also darkened the road under it.
 * A second texture stage, unused by the shadow shaders, now cuts the shadow
 * per pixel: the vertex program gets one more instruction, oT1.x = dp4 with
 * c[32], the pixel's height above a level TD_SHADOW_DROP units below the
 * car's lowest point (a car is about 5 high), and the pixel shader's stage 1
 * is a clip plane, which drops the pixels where that is negative. The files
 * on disk stay as they are: both programs are changed as they are created. */
#define TD_SHADOW_DROP 8.0f

extern void sub_000E8420_gen(void);
extern void sub_000EB530_gen(void);
extern void sub_00087D70_gen(void);
extern void sub_000E8A60(void);
extern void sub_00084820_gen(void);
extern void sub_00088AB0_gen(void);
extern void sub_00073280_gen(void);

static float td_shadow_y[0x40];

/* CreateVertexShader(declaration, function, handle, usage). The shadow
 * program is the one that takes oT0.x from c[29] and has no use for c[31]. */
void sub_000E8420(void)
{
    uint32_t f = TD_U32(g_esp + 8u), n = 0, i, k, at = 0, esp = g_esp, copy;
    if (f && (TD_U32(f) & 0xFFFFu) == 0x2078u) n = TD_U32(f) >> 16;
    if (n < 64u)
        for (i = 0; i < n; i++) {
            uint32_t w = f + 4u + 16u * i;
            if (TD_U32(w + 4u) == 0x00E3A01Bu && TD_U32(w + 12u) == 0x20708848u) at = w;
            if (TD_U32(w + 4u) == 0x00E3E01Bu) n = 0;
        }
    if (!at || !n) {
        sub_000E8420_gen();
        return;
    }
    copy = g_esp -= 4u + 16u * 65u;
    TD_U32(copy) = TD_U32(f) + 0x10000u;
    for (i = f + 4u, k = copy + 4u; i < f + 4u + 16u * n; i += 4u, k += 4u) {
        if (i == at) { /* dp4 oT1.x, position, c[32] */
            TD_U32(k) = TD_U32(at);
            TD_U32(k + 4u) = 0x00E4001Bu;
            TD_U32(k + 8u) = TD_U32(at + 8u);
            TD_U32(k + 12u) = 0x20708850u;
            k += 16u;
        }
        TD_U32(k) = TD_U32(i);
    }
    g_esp -= 20u;
    for (i = 0; i < 20u; i += 4u) TD_U32(g_esp + i) = TD_U32(esp + i);
    TD_U32(g_esp + 8u) = copy;
    sub_000E8420_gen();
    g_esp = esp + 20u;
}

/* Loads and creates one pixel shader: (file name, number) */
static int td_ps_number = -1;
void sub_00087D70(void)
{
    td_ps_number = (int)TD_U32(g_esp + 8u);
    sub_00087D70_gen();
    td_ps_number = -1;
}

/* CreatePixelShader(definition, handle); number 4 is shaders\shadows.xpu */
void sub_000EB530(void)
{
    uint32_t modes = TD_U32(g_esp + 4u) + 54u * 4u; /* PSTextureModes */
    if (td_ps_number == 4 && !(TD_U32(modes) & 0x3E0u)) TD_U32(modes) |= 5u << 5; /* stage 1: clip plane */
    sub_000EB530_gen();
}

/* The lowest point of an object's boxes, as sub_00084790 walks them: box at
 * +0 and +0x10, matrix +0x30, first child +0x38, next one +0x3A. */
static float td_lowest(uint32_t o, int whole, int depth)
{
    uint32_t w = TD_U32(o + 0x30u), k, nodes;
    float y = td_float(w + 0x34u), v;
    for (k = 0; k < 3; k++) {
        float m = td_float(w + 4u + 16u * k), a = m * td_float(o + 4u * k), b = m * td_float(o + 0x10u + 4u * k);
        y += a < b ? a : b;
    }
    if (whole && depth < 64) {
        nodes = TD_U32(TD_U32(TD_U32(0x1AF690u) + 0xF0128u) + 0x84u);
        for (k = 0; k < 2; k++) {
            uint32_t n = k ? TD_U32(o + 0x38u) >> 16 : TD_U32(o + 0x38u) & 0xFFFFu;
            if (n != 0xFFFFu && (v = td_lowest(nodes + 0x60u * n, 1, depth + 1)) < y) y = v;
        }
    }
    return y;
}

/* The shadow camera of one car: eax = its object, (camera, slot). */
void sub_00084820(void)
{
    uint32_t slot = TD_U32(g_esp + 8u), i = (slot - TD_U32(0x1B9E20u)) >> 8;
    if (i < 0x40u) td_shadow_y[i] = td_lowest(g_eax, (TD_U32(slot + 0xD4u) >> 8) & 0xFFu, 0);
    sub_00084820_gen();
}

/* SetVertexShaderConstant(c[32], ptr, 1) */
static void td_set_c32(uint32_t ptr)
{
    uint32_t esp = g_esp;
    g_esp -= 4; TD_U32(g_esp) = 1;
    g_esp -= 4; TD_U32(g_esp) = ptr;
    g_esp -= 4; TD_U32(g_esp) = (uint32_t)-0x40;
    g_esp -= 4; TD_U32(g_esp) = 0;
    sub_000E8A60();
    g_esp = esp;
}

/* The shadow program's constants, for each road mesh a shadow falls on */
void sub_00088AB0(void)
{
    uint32_t i = (TD_U32(0x1B9F30u) - 0x50u - TD_U32(0x1B9E20u)) >> 8, m, k, esp, row;
    sub_00088AB0_gen();
    if (i >= 0x40u) return;
    esp = g_esp;
    m = TD_U32(TD_U32(0x1AF690u) + 0xF012Cu);
    g_esp -= 16;
    row = g_esp;
    for (k = 0; k < 4; k++) {
        union { float f; uint32_t u; } v;
        v.f = td_float(m + 4u + 16u * k);
        if (k == 3) v.f -= td_shadow_y[i] - TD_SHADOW_DROP;
        TD_U32(row + 4u * k) = v.u;
    }
    td_set_c32(row);
    g_esp = esp;
}

/* Draws the shadows; c[32] then gets back what the title keeps in it. */
void sub_00073280(void)
{
    sub_00073280_gen();
    td_set_c32(0x1820D0u);
}

/* ── Force feedback in the triggers ───────────────────────────────────────
 *
 * sub_000487A0 runs once per game step for a player's car (eax) and mixes
 * the title's two motors at 0x1E7EE0 + port * 24: levels, then an impulse
 * and its steps left for each. An Xbox One pad's triggers get what the same
 * step says about the car, as that generation's racing games do it:
 *   right, the throttle   wheelspin, the rev limiter, each gear change
 *   left, the brake       how hard the car slows; pulses once the tyres lose grip
 *   both                  a collision, and rough ground under a held pedal
 * It goes by the game's steps and not by frames, so the frame rate does not
 * matter. The car's physics block: 0x9F0 apart at [0x18D8C0]; speeds in
 * fifths of a metre per second. */
#include "input/keyboard.h"

#define TD_F32(va) (*(volatile float *)((uintptr_t)(uint32_t)(va) + g_xbox_mem_offset))
#define TD_U16(va) (*(volatile uint16_t *)((uintptr_t)(uint32_t)(va) + g_xbox_mem_offset))
#define TD_I8(va)  (*(volatile int8_t *)((uintptr_t)(uint32_t)(va) + g_xbox_mem_offset))
#define FFB_PORT(p) (0x1E7EE0u + (p) * 24u)

static float ffb_clamp(float v, float top)
{
    return v > 0.0f ? (v < top ? v : top) : 0.0f;   /* 0 for a NaN too */
}

struct ffb { uint32_t car; int gear, shift, hit, touch, step; float hits, was, slowing; };

static void td_triggers(struct ffb *f, uint32_t port, uint32_t car, float crash)
{
    uint32_t c = TD_U32(0x18D8C0) + TD_U32(car + 4) * 0x9F0;
    float speed = TD_F32(c + 0x834), gas = TD_F32(c + 0x818), brake = TD_F32(c + 0x81C);
    float rpm = TD_F32(c + 0x968), top = TD_F32(c + 0x8F0);
    float spin = 0.0f, skid = 0.0f, left = 0.0f, right = 0.0f, rough;
    /* the title's own Vibration; its level is meant for the bigger motors */
    float scale = TD_U16(0x18DE5E) ? 1.0f : 0.0f;
    int gear = TD_I8(c + 0x9DE), w;

    if (f->car != car) {
        memset(f, 0, sizeof *f);
        f->car = car;
        f->gear = gear;
        f->hits = crash;
        f->touch = -100;
        f->was = speed;
    }
    f->step++;
    for (w = 0; w < 4; w++) {
        uint32_t t = c + w * 0x200;
        float slip = TD_F32(t + 0x1CC);             /* tread against road */
        float turn = TD_F32(t + 0x1C4) * 1.75f;     /* the tread's own speed */

        if (TD_I8(t + 0x20C) != 1)                  /* rolling, or in the air */
            continue;
        /* a driven wheel turning faster than the car goes */
        if ((gear < 0 ? -turn : turn) > speed + 4.0f && slip > spin)
            spin = slip;
        if (slip > skid)
            skid = slip;
    }

    if (gas > 0.1f) {
        if (spin > 4.0f && brake < 0.1f)
            right = 0.18f + ffb_clamp(spin / 120.0f, 0.42f);
        if (top > 0.0f && rpm > top * 0.97f && (f->step / 3) & 1)
            right += 0.32f;                         /* the limiter cutting in and out */
    }
    if (gear != f->gear) {
        f->gear = gear;
        f->shift = 6;                               /* a tenth of a second */
    }
    if (f->shift > 0) {
        f->shift--;
        if (right < 0.6f)
            right = 0.6f;
    }

    /* braking: a hum as strong as the car really slows (1.3 a step is about
     * 1.6 g), and once grip goes, pulses, faster and harder the further it
     * has gone */
    f->slowing += (ffb_clamp(f->was - speed, 1.3f) - f->slowing) * 0.2f;
    f->was = speed;
    if (brake > 0.1f && speed > 5.0f && gear >= 0)
        left = 0.1f + 0.25f * f->slowing / 1.3f;
    if (brake > 0.1f && speed > 8.0f && skid > 1.5f) {
        float gone = ffb_clamp(skid / (speed * 0.12f + 4.0f), 1.0f);
        int half = gone > 0.6f ? 3 : 4;

        left = (0.35f + 0.4f * gone) * brake;
        if ((f->step / half) & 1)
            left *= 0.15f;
    }

    /* what the title's own mixer has: hits, and the ground's roughness */
    if (crash > f->hits + 0.05f) {                  /* the title adds one per contact */
        if (f->step - f->touch > 18)
            f->hit = 8;                             /* a kick, */
        f->touch = f->step;                         /* then only the scraping */
    }
    f->hits = crash;
    if (f->step - f->touch < 5) {
        left = left > 0.2f ? left : 0.2f;
        right = right > 0.2f ? right : 0.2f;
    }
    if (f->hit > 0) {
        float v = 0.1f * f->hit--;

        left = left > v ? left : v;
        right = right > v ? right : v;
    }
    rough = ffb_clamp(TD_F32(FFB_PORT(port) + 4), 1.0f) * 0.35f;
    if (brake > 0.1f && rough > left)
        left = rough;
    if (gas > 0.1f && rough > right)
        right = rough;

    xbox_InputTriggers(port, (uint16_t)(ffb_clamp(left, 0.85f) * scale * 65535.0f),
                       (uint16_t)(ffb_clamp(right, 0.85f) * scale * 65535.0f));
}

extern void sub_000487A0_gen(void);
extern void sub_00067830(void);

/* What a car, or anything else with a number, is kept in. */
static uint32_t td_object(uint32_t number)
{
    uint32_t eax = g_eax, ecx = g_ecx, edx = g_edx, obj;

    g_esp -= 4;
    TD_U32(g_esp) = number;
    g_esp -= 4;
    sub_00067830();
    g_esp += 4;
    obj = g_eax;
    g_eax = eax;
    g_ecx = ecx;
    g_edx = edx;
    return obj;
}

/* ── The light bar of a PlayStation pad ───────────────────────────────────
 *
 * Red and blue while the police are after this player, or while the player
 * drives a police car (+0x18 == 2) with its siren on; else the player's own
 * colour. +0x3A0 is not 0 in a police car that chases, or whose siren is on,
 * and +0x398 is the car it is after. The police cars are the list at 0x1F0010:
 * the next one, then the car's number at +8.
 *
 * The game leaves +0x3A0 on in a police car that has lost the player, so the
 * chase is over where the lights under the radar go out: farther than the
 * square root of 0x106BC0 (800), as in sub_000377D0. It takes a little less
 * for it to be on again. */
static void td_light(uint32_t port, uint32_t car)
{
    static int s_was[4], s_log = -1, s_step;
    int on = TD_U32(car + 0x18) == 2 && TD_U32(car + 0x3A0) != 0, n = 0;
    float range = TD_F32(0x106BC0) * (s_was[port] ? 1.0f : 0.8f);
    uint32_t at, cop, after;

    if (s_log < 0)
        s_log = getenv("TD_POLICE_LOG") != NULL;
    s_step += s_log;
    for (at = TD_U32(0x1F0010); at && n < 64; at = TD_U32(at), n++) {
        float x, y, z, d;

        cop = td_object(TD_U32(at + 8));
        if (!cop)
            continue;
        x = TD_F32(cop + 0x30) - TD_F32(car + 0x30);
        y = TD_F32(cop + 0x34) - TD_F32(car + 0x34);
        z = TD_F32(cop + 0x38) - TD_F32(car + 0x38);
        d = x * x + y * y + z * z;
        after = TD_U32(cop + 0x398);
        if (s_log && s_step % 60 == 0)
            fprintf(stderr, "[POLICE] step %d car %u state %u after me %d distance %.0f speed %.1f, radar %d hits %u"
                    " arrest %u chasers %u\n", s_step, TD_U32(cop + 0x10), TD_U32(cop + 0x3A0),
                    after && TD_U32(after + 0x10) == TD_U32(car + 0x10), sqrtf(d), TD_F32(cop + 0x280),
                    (int)TD_U32(0x17258C + 4 * TD_I8(car + 8)), TD_U32(car + 0x3AC), TD_U32(car + 0x3A4),
                    TD_U32(car + 0x3BC));
        if (TD_U32(cop + 0x3A0) && after && TD_U32(after + 0x10) == TD_U32(car + 0x10) && d < range)
            on = 1;
    }
    if (on)
        tdc_police_lights(port);
    if (on != s_was[port]) {
        s_was[port] = on;
        fprintf(stderr, "[INPUT] police lights port=%u %s\n", port,
                !on ? "off" : TD_U32(car + 0x18) == 2 ? "on: own siren" : "on: chased");
        fflush(stderr);
    }
}

void sub_000487A0(void)
{
    static struct ffb s_ffb[4];
    uint32_t car = g_eax, port, crash = 0, obj;
    int drive = 0;

    /* the mixer's own conditions: no replay or demo, a pad's car, the race
     * on and not paused */
    if (car && TD_U32(0x18D9CC) != 1 && TD_U16(0x18D910) != 1) {
        port = TD_U16(0x18DA0C + TD_I8(car + 8) * 0x3C);
        obj = td_object(TD_U32(car));
        drive = port < 4 && obj && !TD_U32(obj + 0x990) && !TD_U32(0x18DE7C);
        if (drive)
            crash = TD_U32(FFB_PORT(port) + 8);
    }
    sub_000487A0_gen();
    if (drive) {
        union { uint32_t u; float f; } v = { crash };

        td_triggers(&s_ffb[port], port, car, v.f);
        td_light(port, car);
    }
}
