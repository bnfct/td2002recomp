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

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

/* Thread-local in the runtime: without the qualifier a write lands elsewhere. */
#if defined(_MSC_VER)
extern __declspec(thread) uint32_t g_eax;
#else
extern __thread uint32_t g_eax;
#endif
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
 * presenter never sees those port writes. sub_000B4272 is the XDK routine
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
extern void sub_000B4272_gen(void);

void sub_000B4272(void)
{
    uint32_t va = *(volatile uint32_t *)((uintptr_t)(g_esp + 4u) + g_xbox_mem_offset);
    uint8_t ramp[3][256];
    int c, i;

    for (c = 0; c < 3; c++)
        for (i = 0; i < 256; i++)
            ramp[c][i] = *(volatile uint8_t *)((uintptr_t)(va + (uint32_t)(c * 256 + i))
                                               + g_xbox_mem_offset);
    xbox_PresentGammaRamp((const uint8_t (*)[256])ramp);
    sub_000B4272_gen();
}

/* ── The main menu's EXIT GAME item ───────────────────────────────────────
 *
 * The console game cannot be left from its menu; the 2002 PC version had an
 * exit item. The main menu is a wheel of up to six entries and uses five:
 * quick race, single race, underground, 2 player, extras. The wheel's state
 * (0x17C988, 16 bytes an entry) and its position table (0x13C010) have room
 * for the sixth.
 *
 *   sub_0001B260  sets a wheel up: (screen, text ids, icon names, count, ...)
 *   sub_00029DA0  text id -> string
 *   sub_0001FD00  the main menu's frame; an id it does not know does nothing
 */
#include "recomp_exit_hook.h"
#include "kernel/recomp_guest_call.h"
#include "td_controls.h"

#define TD_MENU_SCREEN   0x0013E3C8u   /* the main menu's screen block      */
#define TD_MENU_ACTION   0x0013E40Cu   /* the button that left the screen   */
#define TD_MENU_LEAVING  0x001833DCu   /* 1 while it animates out           */
#define TD_WHEEL_IDS     0x0017C948u
#define TD_WHEEL_SEL     0x0017C964u
#define TD_WHEEL_ANIM    0x0017C95Cu   /* 0 opening, 2 closing, else at rest */
#define TD_PAD_ACCEPT    0x00041000u
#define TD_TEXT_EXIT     0x00007E17u   /* outside the game's 0x637 texts    */
#define TD_MENU_ITEMS    5
/* x of the wheel's far left icon, the place only a sixth entry takes. The game
 * never fills it, and its number is 6.5 left of the ring drawn around it
 * (0x13BFF8); the other five sit in the middle of theirs. */
#define TD_WHEEL_LEFT_X  0x0013BFC0u
#define TD_WHEEL_LEFT_WAS 0xC3300000u  /* -176.0 */
#define TD_WHEEL_LEFT_NEW 0xC3298000u  /* -169.5 */

extern void sub_0001B260_gen(void);
extern void sub_00029DA0_gen(void);
extern void sub_0001FD00_gen(void);

static uint32_t s_exit_block;          /* guest: 6 ids, 6 names, strings    */

static volatile uint32_t *td_mem32(uint32_t va)
{
    return (volatile uint32_t *)((uintptr_t)va + g_xbox_mem_offset);
}

static void td_put_string(uint32_t va, const char *text)
{
    volatile char *d = (volatile char *)((uintptr_t)va + g_xbox_mem_offset);

    while ((*d++ = *text++) != 0)
        ;
}

static void td_video_wheel(volatile uint32_t *arg);
static uint32_t td_video_text(uint32_t id);

void sub_0001B260(void)
{
    volatile uint32_t *arg = td_mem32(g_esp + 4u);
    int i;

    if (*td_mem32(TD_WHEEL_LEFT_X) == TD_WHEEL_LEFT_WAS)
        *td_mem32(TD_WHEEL_LEFT_X) = TD_WHEEL_LEFT_NEW;
    td_video_wheel(arg);

    if (arg[0] == TD_MENU_SCREEN && arg[3] == TD_MENU_ITEMS) {
        if (!s_exit_block)
            s_exit_block = recomp_guest_alloc(128, 16);
        if (s_exit_block) {
            volatile uint32_t *b = td_mem32(s_exit_block);

            for (i = 0; i < TD_MENU_ITEMS; i++) {
                b[i] = td_mem32(arg[1])[i];
                b[6 + i] = td_mem32(arg[2])[i];
            }
            td_put_string(s_exit_block + 64u, "EXIT GAME");
            td_put_string(s_exit_block + 96u, "Unavailable");
            b[TD_MENU_ITEMS] = TD_TEXT_EXIT;
            b[6 + TD_MENU_ITEMS] = s_exit_block + 96u;
            arg[1] = s_exit_block;
            arg[2] = s_exit_block + 24u;
            arg[3] = TD_MENU_ITEMS + 1;
        }
    }
    sub_0001B260_gen();
}

/* The texts that name a button name the key while the keys are in use. Each has
 * a place of its own, written again when the device changes: a screen keeps the
 * address it was given. English only: the other languages stay as they are. */
#define TD_TEXT_ROOM 384u
static const uint16_t ids[] = { 0x09, 0x14, 0xCD, 0xDA, 0xDC, 0x136, 0x137, 0x13D, 0x16B, 0x16E };
static void td_button_text(uint32_t id, int from_game)
{
    static uint32_t room, src[sizeof ids / sizeof ids[0]];
    uint32_t i;

    for (i = 0; i < sizeof ids / sizeof ids[0] && ids[i] != id; i++)
        ;
    if (from_game) {
        sub_00029DA0_gen();
        if (i == sizeof ids / sizeof ids[0] || !g_eax)
            return;
        if (!room)
            room = recomp_guest_alloc(TD_TEXT_ROOM * (uint32_t)(sizeof ids / sizeof ids[0]), 16);
        if (!room)
            return;
        src[i] = g_eax;
        g_eax = room + TD_TEXT_ROOM * i;
    }
    if (i < sizeof ids / sizeof ids[0] && src[i]) {
        const char *s = (const char *)((uintptr_t)src[i] + g_xbox_mem_offset);
        char *d = (char *)((uintptr_t)(room + TD_TEXT_ROOM * i) + g_xbox_mem_offset);

        if (!tdc_keys_used() || !tdc_key_words(s, "ENTER", d, TD_TEXT_ROOM))
            snprintf(d, TD_TEXT_ROOM, "%s", s);
    }
}

static void td_button_texts(void)
{
    size_t i;

    for (i = 0; i < sizeof ids / sizeof ids[0]; i++)
        td_button_text(ids[i], 0);
}

void sub_00029DA0(void)
{
    if (s_exit_block && *td_mem32(g_esp + 4u) == TD_TEXT_EXIT) {
        g_eax = s_exit_block + 64u;
        g_esp += 4;
        return;
    }
    if (td_video_text(*td_mem32(g_esp + 4u))) {
        g_eax = td_video_text(*td_mem32(g_esp + 4u));
        g_esp += 4;
        return;
    }
    td_button_text(*td_mem32(g_esp + 4u), 1);
}

void sub_0001FD00(void)
{
    static int asked;
    uint32_t anim = *td_mem32(TD_WHEEL_ANIM);

    /* Where the game would go to the chosen screen: left with A, on the
     * exit entry, the closing animation over. */
    if (!asked && s_exit_block && *td_mem32(TD_MENU_LEAVING) == 1
        && *td_mem32(TD_MENU_ACTION) == TD_PAD_ACCEPT && anim != 0 && anim != 2
        && *td_mem32(TD_WHEEL_IDS) == s_exit_block
        && *td_mem32(TD_WHEEL_SEL) == TD_MENU_ITEMS) {
        asked = 1;
        fprintf(stderr, "[MENU] exit game chosen\n");
        if (!recomp_quit_post("exit game")) {   /* no window: a headless run */
            recomp_exit_hook_run("exit game");
            fflush(NULL);
            exit(0);
        }
    }
    sub_0001FD00_gen();
}

/* ── PC SETTINGS: the video settings page ─────────────────────────────────
 *
 * The 2002 PC version kept its video settings in a Windows dialog; here they
 * are a page of the game's own, opened from an extra entry on the Options
 * wheel and drawn with the calls the controller page (sub_00021720) uses.
 * Each row is one of the toolkit's settings (enhance_menu.h), so it applies
 * at once, is saved to config.toml, and is the same setting F10 shows.
 *
 * While the page is open the wheel's frame function does not run, so the
 * wheel is as it was when the page closes.
 *
 *   sub_000214D0  the Options wheel's frame (screen block 0x13F1A8)
 *   sub_00017BE0  font; 17B70 alignment; 17BD0 scale; 17B60; 17B30 colour
 *   sub_00017D60  text: (x, y, text id, string or 0, ...)
 *   sub_0001D4F0  picture: (name, 0, colour, turn, x, y, 0, w, h)
 *   sub_000123B0  a press: (pads, buttons, 2)
 *   sub_000284B0  (screen, widget name) -> widget; 147A0 shows (1) or hides (0) one,
 *                 15940 sets a heading's text: (widget, text id, string or 0)
 */
#ifdef RECOMP_ENV_HAVE_ENHANCE_KEYS
#include "enhance_cfg.h"
#include "enhance_menu.h"
#include "nv2a_backend_common.h"
#include "nv2a_overlay.h"

#define TD_OPT_SCREEN    0x0013F1A8u
#define TD_OPT_LEAVING   0x0018342Cu
#define TD_TEXT_OPTIONS  0x23u         /* the screen's heading              */
#define TD_TEXT_VIDEO    0x00007E18u
#define TD_VID_LINE      256u          /* guest: where a drawn string goes  */

/* The start-up films. sub_00011120 plays the publisher's, loads the menu under
 * it and then waits for its end in a loop that looks at no button; the intro
 * after it is left with any. sub_00033050 is "has the film ended": in that
 * first loop (by the return address) a button says yes too, and the game stops
 * the film itself, as it does for the intro. */
#define TD_FILM1_WAIT 0x000111ABu
extern void sub_00033050_gen(void);
extern void sub_00052470(void);         /* 1 when any pad has a button down */

void sub_00033050(void)
{
    if (*td_mem32(g_esp) == TD_FILM1_WAIT) {
        g_esp -= 4;
        *td_mem32(g_esp) = TD_FILM1_WAIT;
        sub_00052470();
        if (g_eax) {
            fprintf(stderr, "[MOVIE] publisher film left with a button\n");
            g_eax = 1;
            g_esp += 4;
            return;
        }
    }
    sub_00033050_gen();
}

/* ── The keyboard and the mouse in the menus ──────────────────────────────
 *
 * sub_00052250 reads the four pads into 0x1AAF30 (0x34 each): a byte per
 * input code from +0x10, the connected type at +0x30. The menu keys are the
 * PC version's (arrows, Enter, Esc) and go in there after it, so every screen
 * takes them as presses; so do the mouse's clicks, once it is known what was
 * under the pointer: each picture (sub_0001D1D0) and text (sub_00017D60) a
 * frame draws is noted with its place. */
#include "td_controls.h"
#include "keyboard.h"

enum { TDB_UP = 8, TDB_DOWN, TDB_LEFT, TDB_RIGHT, TDB_A, TDB_B, TDB_Y, TDB_X, TDB_BLACK, TDB_WHITE,
       TDB_START, TDB_BACK };
#define TDB(c) (1u << (c))
#define TD_PADS 0x001AAF30u

extern void sub_00052250_gen(void);
extern void sub_0001D1D0_gen(void);
extern void sub_00017D60_gen(void);
extern void sub_000204D0_gen(void);
extern void sub_00027090_gen(void);
extern void sub_00020CC0_gen(void);

static uint32_t s_ui_frame = 100, s_title_at, s_name_at;
static int s_key_capture;              /* the keys page waits for a key     */

struct ui_item { char kind; float x, y, w, h, turn; uint32_t colour, name; char text[28]; };
#define UI_MAX 192
static struct ui_item s_ui[2][UI_MAX];
static int s_ui_n[2], s_ui_now;

static float td_farg(int i)
{
    union { uint32_t u; float f; } v;

    v.u = *td_mem32(g_esp + 4u + 4u * (uint32_t)i);
    return v.f;
}

static void td_get_string(uint32_t va, char *b, size_t n)
{
    size_t i;

    for (i = 0; va && i + 1 < n; i++) {
        b[i] = *(volatile char *)((uintptr_t)(va + i) + g_xbox_mem_offset);
        if (!b[i])
            break;
    }
    b[i] = 0;
}

static struct ui_item *ui_add(char kind)
{
    struct ui_item *u;

    if (s_ui_n[s_ui_now] >= UI_MAX)
        return NULL;
    u = &s_ui[s_ui_now][s_ui_n[s_ui_now]++];
    memset(u, 0, sizeof *u);
    u->kind = kind;
    return u;
}

/* The button a picture shows is the one of the device in use. The controller
 * page lists nine actions, top to bottom: each shows its key. */
extern void sub_00021720_gen(void);
static int s_ctl_rows = -1;             /* the page is drawing: rows so far */
static int s_icon_as_is;                /* our own row of buttons           */
static uint32_t s_start_at;             /* START was last offered (Skip)    */

void sub_00021720(void)
{
    tdc_key_slots(tdc_keys_used());
    s_ctl_rows = 0;
    sub_00021720_gen();
    s_ctl_rows = -1;
}

static uint32_t td_f(float f);

static void td_key_picture(const char *name)
{
    static const uint8_t rows[] = { TDK_ACCEL, TDK_BRAKE, TDK_GEARUP, TDK_GEARDOWN, TDK_HANDBRAKE,
                                    TDK_CAM, TDK_REVCAM, TDK_LIGHTS, TDK_HORN };
    static const struct { const char *name; uint8_t slot; } k[] = {
        { "XboxA", TDS_ENTER }, { "XboxStart", TDS_ESC }, { "XboxB", TDS_ESC }, { "XboxX", TDS_X },
        { "XboxY", TDS_Y }, { "XboxWhite", TDS_PGUP }, { "XboxBlack", TDS_PGDN },
    };
    int i, slot = -1;

    if (!strcmp(name, "XboxStart"))
        s_start_at = s_ui_frame;
    if (s_icon_as_is || !tdc_keys_used())
        return;
    if (s_ctl_rows >= 0) {
        if (td_farg(4) > 0.86f && s_ctl_rows < (int)sizeof rows) {
            slot = rows[s_ctl_rows++];
            *td_mem32(g_esp + 32u) = td_f(0.0375f);     /* some buttons are wider */
        }
    } else
        for (i = 0; i < (int)(sizeof k / sizeof k[0]); i++)
            if (!strcmp(name, k[i].name))
                slot = k[i].slot;
    if (slot >= 0)
        *td_mem32(g_esp + 4u) = *td_mem32(0x0013CB98u + 4u * tdc_key_slot_name[slot]);
}

void sub_0001D1D0(void)
{
    struct ui_item *u = ui_add('p');
    char name[24];

    if (u) {
        u->name = *td_mem32(g_esp + 4u);
        td_get_string(u->name, u->text, sizeof u->text);
        u->colour = *td_mem32(g_esp + 12u);
        u->turn = td_farg(3);
        u->x = td_farg(4);
        u->y = td_farg(5);
        u->w = td_farg(7);
        u->h = td_farg(8);
    }
    td_get_string(*td_mem32(g_esp + 4u), name, sizeof name);
    td_key_picture(name);
    sub_0001D1D0_gen();
}

/* TD_TEXT_LOG=1: the text table once, then every text drawn from a new place,
 * with its caller, its place and its width (both as parts of the screen). */
extern void sub_00017C90(void);
extern TD_TLS double g_fp_stack[8];
extern TD_TLS int g_fp_top;
static float td_text_width(uint32_t str)
{
    uint32_t eax = g_eax;
    float w;

    g_esp -= 8;
    td_mem32(g_esp)[1] = str;
    td_mem32(g_esp)[0] = 0;
    sub_00017C90();
    g_esp += 4;
    g_eax = eax;
    w = (float)g_fp_stack[g_fp_top];
    g_fp_top = (g_fp_top + 1) & 7;
    return w / (float)*td_mem32(0x0017C900u);
}

static void td_text_log(uint32_t id, uint32_t str, const char *text)
{
    static int on = -1;
    static uint32_t seen[4096];
    uint32_t h = 2166136261u, i;
    const char *p;

    if (on < 0) {
        on = getenv("TD_TEXT_LOG") != NULL;
        for (i = 0; on && i < 0x637u; i++) {
            char b[400];

            td_get_string(*td_mem32(0x00185D98u + 4u * i), b, sizeof b);
            fprintf(stderr, "[TABLE] %x %s\n", i, b);
        }
    }
    if (!on)
        return;
    for (p = text; *p; p++)
        h = (h ^ (uint8_t)*p) * 16777619u;
    h ^= *td_mem32(g_esp) * 31u;
    for (i = h % 4096u; seen[i]; i = (i + 1u) % 4096u)
        if (seen[i] == h)
            return;
    seen[i] = h;
    fprintf(stderr, "[TEXT] from %08X id %x at %.3f %.3f w %.3f align %u scale %.2f: %s\n",
            *td_mem32(g_esp), id, td_farg(0), td_farg(1), td_text_width(str),
            *td_mem32(0x0017C8F8u), *(float *)td_mem32(0x0017C8ECu), text);
}

static uint32_t s_next_at, s_next_word; /* A is "Next track" (guest string)  */

void sub_00017D60(void)
{
    struct ui_item *u = ui_add('t');

    if (s_next_word && s_ui_frame - s_next_at <= 1 && !*td_mem32(g_esp + 16u)) {
        if (*td_mem32(g_esp + 12u) == 5u)
            *td_mem32(g_esp + 16u) = s_next_word;       /* for Select        */
        else if (*td_mem32(g_esp + 12u) == 7u)
            *td_mem32(g_esp + 12u) = 8u;                /* Back, for Cancel  */
    }

    if (u) {
        uint32_t str = *td_mem32(g_esp + 16u), id = *td_mem32(g_esp + 12u);

        u->x = td_farg(0);
        u->y = td_farg(1);
        u->colour = *td_mem32(0x0017C8E8u);
        u->w = (float)*td_mem32(0x0017C8F8u);      /* alignment, for now    */
        if (!str) {
            uint32_t eax = g_eax;

            g_esp -= 8;
            td_mem32(g_esp)[1] = id;
            td_mem32(g_esp)[0] = 0;
            sub_00029DA0();
            str = g_eax;
            g_esp += 4;
            g_eax = eax;
        }
        td_get_string(str, u->text, sizeof u->text);
        td_text_log(id, str, u->text);
    }
    sub_00017D60_gen();
}

/* The title screen and the second player's sign-in take START alone. */
void sub_000204D0(void) { s_title_at = s_ui_frame; sub_000204D0_gen(); }

/* The story's conversations: 174 of up to 24 lines (0x28 bytes each from
 * 0x146420: text, speaker, sound file, film, seconds), all played by one
 * screen; the profile's +0x10 says which. TD_TEST_STORY=first:last[:frames]
 * plays that range in a row and logs each line, `frames` at the longest. */
extern void sub_00026820_gen(void);
extern void sub_00026FD0(void);
extern void sub_000288E0(void);
extern void sub_0002A2E0(void);
static int s_story[3] = { -1, -1, 0 };

static uint32_t *td_story_at(void) { return td_mem32(*td_mem32(0x0017C4E8u) + 0x10u); }

/* Each half of the game starts a new log: TD_TEST_LOG=file collects these. */
static void td_story_log(const char *fmt, ...)
{
    const char *f = getenv("TD_TEST_LOG");
    FILE *o = f ? fopen(f, "a") : NULL;
    va_list ap;

    va_start(ap, fmt);
    vfprintf(o ? o : stderr, fmt, ap);
    va_end(ap);
    if (o)
        fclose(o);
}

static void td_story_call(void (*fn)(void))
{
    g_esp -= 4;
    *td_mem32(g_esp) = 0;
    fn();
}

void sub_00026820(void)
{
    const char *e = getenv("TD_TEST_STORY");

    if (e && s_story[0] < 0 && sscanf(e, "%d:%d:%d", &s_story[0], &s_story[1], &s_story[2]) < 2)
        s_story[0] = -1;
    if (s_story[0] >= 0)
        *td_story_at() = (uint32_t)s_story[0];
    if (getenv("TD_TEST_MISSION")) {           /* the first conversation leads to mission n */
        static int once;

        if (!once++) {
            g_esp -= 8;
            td_mem32(g_esp)[0] = 0;
            td_mem32(g_esp)[1] = (uint32_t)atoi(getenv("TD_TEST_MISSION"));
            sub_0002A2E0();
            g_esp += 4;
            td_story_log("[story] mission %u\n", *td_mem32(*td_mem32(0x0017C4E4u) + 0xD8u));
        }
    }
    if (getenv("TD_TEST_LOG"))
        td_story_log("[story] conversation %u, mission %d\n", *td_story_at(),
                     (int)*td_mem32(*td_mem32(0x0017C4E4u) + 0xD8u));
    sub_00026820_gen();
}

/* The result of a story race: TD_TEST_WIN=1 puts the player first. The order
 * is 16-bit car numbers at 0x1BE3E8, each car 0x3C bytes with its driver at
 * 0x1BE012 (1: the player), then per place 1 for finished. */
extern void sub_0002A320_gen(void);
void sub_0002A320(void)
{
    volatile uint16_t *o = (volatile uint16_t *)td_mem32(0x001BE3E8u);
    int i;

    for (i = 0; i < 8; i++)
        if ((*td_mem32(0x001BE012u + o[i] * 0x3Cu) & 0xFFu) == 1u)
            break;
    if (getenv("TD_TEST_WIN") && i < 8) {
        uint16_t t = o[0];

        o[0] = o[i];
        o[i] = t;
        o[8] = 1;                              /* 0x1BE3F8: finished */
    }
    sub_0002A320_gen();
    td_story_log("[story] mission %u: player was %d, passed %u, chapter done %u\n",
            *td_mem32(*td_mem32(0x0017C4E4u) + 0xD8u), i + 1, *td_mem32(*td_mem32(0x0017C4E4u) + 0x1A4u),
            *td_mem32(*td_mem32(0x0017C4E0u) + 0x2E4u));
}

void sub_00027090(void)
{
    static uint32_t last = ~0u, shown;
    uint32_t conv, step, line;

    s_title_at = s_ui_frame;
    sub_00027090_gen();
    if (getenv("TD_TEST_CITY")) {              /* the scene of city 0 to 3, or 4: the ending */
        static int once;

        if (once++ == 60) {
            *td_mem32(0x001BE4C8u) = (uint32_t)atoi(getenv("TD_TEST_CITY"));
            g_esp -= 8;
            td_mem32(g_esp)[0] = 0;
            td_mem32(g_esp)[1] = 0x1Du;
            sub_000288E0();
            g_esp += 4;
        }
    }
    if (s_story[0] < 0)
        return;
    conv = *td_story_at();
    step = *td_mem32(0x00184280u);
    if (step < *td_mem32(0x00184284u) && *td_mem32(0x00184240u) == 1 && last != conv * 24u + step) {
        char wav[32], film[32];

        line = 0x00146420u + (conv * 24u + step) * 0x28u;
        last = conv * 24u + step;
        td_get_string(td_mem32(line)[2], wav, sizeof wav);
        td_get_string(td_mem32(line)[3], film, sizeof film);
        td_story_log("[story] %u.%u of %u: text %u speaker %u %s %s frames %d sound %08X after %u\n",
                conv, step, *td_mem32(0x00184284u), td_mem32(line)[0], td_mem32(line)[1], wav, film,
                (int)*td_mem32(0x001842C8u), *td_mem32(0x00175D84u), shown);
        shown = 0;
        if (s_story[2] && (int)*td_mem32(0x001842C8u) > s_story[2])
            *td_mem32(0x001842C8u) = (uint32_t)s_story[2];
    }
    shown++;
    if (step >= *td_mem32(0x00184284u) && (int)conv < s_story[1]) {
        uint32_t eax = g_eax;

        s_story[0] = (int)conv + 1;
        td_story_call(sub_00026820);
        td_story_call(sub_00026FD0);
        g_eax = eax;
    }
}

static int td_recent(uint32_t at) { return s_ui_frame - at <= 2; }

/* The name entry: letters are typed. The name is at 0x183414 (up to 8), its
 * length at 0x1833F4, 0x1833FC says it is no longer the offered one, and the
 * grid's place goes to its Enter sign so that Enter accepts. */
#define TD_NAME      0x00183414u
#define TD_NAME_LEN  0x001833F4u
#define TD_NAME_OWN  0x001833FCu
#define TD_NAME_STEP 0x001833E8u
void sub_00020CC0(void)
{
    static uint8_t was[256];
    int c;

    if (*td_mem32(TD_NAME_STEP) == 0 && !*td_mem32(0x00183410u)) {
        if (!td_recent(s_name_at))
            memset(was, 1, sizeof was);
        s_name_at = s_ui_frame;
        for (c = XBOX_VK_BACK; c <= XBOX_VK_OEM_MINUS; c++) {
            int down = tdc_vk(c), ch = 0;
            uint32_t n = *td_mem32(TD_NAME_LEN);

            if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
                ch = c;
            else if (c == XBOX_VK_SPACE)
                ch = '_';
            else if (c == XBOX_VK_OEM_MINUS)
                ch = '-';
            else if (c != XBOX_VK_BACK)
                continue;
            if (down && !was[c]) {
                volatile char *name = (volatile char *)((uintptr_t)TD_NAME + g_xbox_mem_offset);

                if (!*td_mem32(TD_NAME_OWN) && ch)
                    n = 0;
                if (ch && n < 8)
                    name[n++] = (char)ch;
                else if (!ch && n)
                    n--;
                name[n] = 0;
                *td_mem32(TD_NAME_LEN) = n;
                *td_mem32(TD_NAME_OWN) = 1;
                *td_mem32(0x0013EF44u) = 2;
                *td_mem32(0x0013EF48u) = 9;
            }
            was[c] = (uint8_t)down;
        }
    }
    sub_00020CC0_gen();
}

static uint32_t td_menu_keys(void)
{
    static const struct { uint8_t vk, code; } k[] = {
        { XBOX_VK_UP, TDB_UP }, { XBOX_VK_DOWN, TDB_DOWN }, { XBOX_VK_LEFT, TDB_LEFT },
        { XBOX_VK_RIGHT, TDB_RIGHT }, { XBOX_VK_RETURN, TDB_A }, { XBOX_VK_ESCAPE, TDB_B },
        { XBOX_VK_SPACE, TDB_A }, { XBOX_VK_BACK, TDB_B }, { 'X', TDB_X }, { 'Y', TDB_Y },
        { XBOX_VK_TAB, TDB_X }, { XBOX_VK_PRIOR, TDB_WHITE }, { XBOX_VK_NEXT, TDB_BLACK },
    };
    uint32_t m = 0;
    size_t i;

    for (i = 0; i < sizeof k / sizeof k[0]; i++)
        if (tdc_vk(k[i].vk) && !(i >= 6 && td_recent(s_name_at)))
            m |= TDB(k[i].code);
    if ((m & TDB(TDB_A)) && td_recent(s_title_at))
        m |= TDB(TDB_START);
    if ((m & TDB(TDB_B)) && td_recent(s_start_at))      /* Skip, beside Continue */
        m |= TDB(TDB_START);
    return m;
}

/* What the mouse is on. A menu is only ever told what a pad could tell it:
 * a click on a button's picture is that button; a click on an entry walks the
 * selection there with presses, a step at a time and watching where it got
 * to, and then presses A. Moving over an entry walks there too.
 *
 * Which entry is selected, a screen shows itself: the wheel has its number,
 * the lists their frame (textback_w), the audio and controller pages an arrow
 * at the left, the track list its window, the rest their brightness. */
#define TD_WHEEL_COUNT_MAX 6

enum { UT_NONE, UT_BUTTON, UT_WHEEL, UT_ROW, UT_TRACK, UT_BARS, UT_LETTER };
struct ui_target { int kind, button, index, then; float x, y; };

static struct tdc_mouse s_mouse;       /* of this frame, for our own pages  */
static struct ui_target s_goto;        /* where the selection is walking    */
static int s_goto_steps, s_goto_click;
static uint32_t s_inject;              /* the buttons held for the mouse    */
static int s_inject_hold, s_inject_rest;
static uint32_t s_inject_port;         /* 1 while player 2 is choosing      */
static int s_vid_open;                 /* one of our pages is on the screen */

static int ui_near(float a, float b, float d) { return a - b < d && b - a < d; }

/* One of a volume's ten bars: 1; the hole drawn over an empty one: -1. */
static int ui_bar(const struct ui_item *u, float y)
{
    if (u->kind != 'p' || strcmp(u->text, "none_alpha") || !ui_near(u->y, y, 0.01f))
        return 0;
    return u->w > 0.0245f ? 1 : -1;
}

static int ui_lum(const struct ui_item *u) { return (int)(u->colour >> 24); }

static const struct ui_item *ui_find(const struct ui_item *l, int n, const char *name)
{
    int i;

    for (i = 0; i < n; i++)
        if (l[i].kind == 'p' && !strcmp(l[i].text, name))
            return &l[i];
    return NULL;
}

/* The selected row's height on the screen, or -1. */
static float ui_row_now(const struct ui_item *l, int n)
{
    const struct ui_item *u = ui_find(l, n, "textback_w");
    int i;

    if (u)
        return u->y;
    for (i = 0; i < n; i++)
        if (l[i].kind == 'p' && !strncmp(l[i].text, "paint", 5) && ui_lum(&l[i]) > 0xA0)
            return l[i].y;
    for (i = 0; i < n; i++)
        if (l[i].kind == 'p' && !strcmp(l[i].text, "larrow") && l[i].x < 0.2f && l[i].turn > 1.0f)
            return l[i].y;
    for (i = 0; i < n; i++)
        if (l[i].kind == 't' && ui_lum(&l[i]) > 0xC0 && l[i].y > 0.2f && l[i].y < 0.86f)
            return l[i].y;
    return -1.0f;
}

static int ui_wheel(const struct ui_item *l, int n, float x, float y, int *count)
{
    int i, k = 0, hit = -1;

    for (i = 0; i < n; i++)
        if (l[i].kind == 'p' && ui_near(l[i].w, 0.069f, 0.004f) && ui_near(l[i].h, 0.092f, 0.005f)) {
            float dx = (x - l[i].x) * 4.0f / 3.0f, dy = y - l[i].y;

            if (dx * dx + dy * dy < 0.055f * 0.055f)
                hit = k;
            k++;
        }
    *count = k;
    return hit;
}

static struct ui_target ui_at(const struct ui_item *l, int n, float x, float y)
{
    static const struct { const char *name; int code; } k[] = {
        { "XboxA", TDB_A }, { "XboxB", TDB_B }, { "XboxX", TDB_X }, { "XboxY", TDB_Y },
        { "XboxBlack", TDB_BLACK }, { "XboxWhite", TDB_WHITE },
        { "XboxStart", TDB_START },
    };
    struct ui_target t = { UT_NONE, 0, 0, 0, 0.0f, 0.0f };
    const struct ui_item *frame = ui_find(l, n, "textback_w");
    float now = ui_row_now(l, n);
    int i, j, count;

    t.x = x;
    /* the prompts along the bottom: picture and word */
    for (i = 0; i < n; i++)
        if (l[i].kind == 'p' && l[i].y > 0.86f && ui_near(l[i].y, y, 0.035f)
            && x > l[i].x - 0.03f && x < l[i].x + 0.15f)
            for (j = 0; j < (int)(sizeof k / sizeof k[0]); j++)
                if (!strcmp(l[i].text, k[j].name)) {
                    t.kind = UT_BUTTON;
                    t.button = k[j].code;
                }
    if (t.kind || s_vid_open)
        return t;
    if (td_recent(s_name_at)) {         /* the name's letters, ten a row    */
        int col = 0;
        float row = -1.0f;

        for (i = 0; i < n; i++) {
            if (l[i].kind != 't' || l[i].y < 0.45f || l[i].y > 0.72f || l[i].w != 0.0f)
                continue;
            col = ui_near(l[i].y, row, 0.01f) ? col + 1 : 0;
            row = l[i].y;
            if (l[i].text[0] > ' ' && x > l[i].x - 0.008f && x < l[i].x + 0.056f && ui_near(y, row, 0.045f)) {
                t.kind = UT_LETTER;
                t.index = (int)((row - 0.5f) / 0.09f + 0.5f) * 10 + col;
                t.then = TDB_A;
            }
        }
        return t;
    }
    for (i = 0; i < n; i++)             /* the paint shop's colours         */
        if (l[i].kind == 'p' && !strncmp(l[i].text, "paint", 5) && ui_near(l[i].x, x, 0.04f)
            && ui_near(l[i].y, y, 0.052f)) {
            t.kind = UT_ROW;
            t.y = l[i].y;
            t.then = TDB_A;
            return t;
        }
    if (ui_find(l, n, "paint_1"))
        return t;
    for (i = 0; i < n; i++)             /* arrows, not the one marking a row */
        if (l[i].kind == 'p' && !strcmp(l[i].text, "larrow") && !(l[i].x < 0.2f && l[i].turn > 1.0f)
            && ui_near(l[i].x, x, 0.032f) && ui_near(l[i].y, y, 0.04f)) {
            t.kind = UT_BUTTON;
            t.button = l[i].turn > 1.0f ? TDB_RIGHT : TDB_LEFT;
            return t;
        }
    /* AUTOMATIC and MANUAL side by side: left and right pick, no wrap. */
    for (i = j = 0; i < n; i++) {
        int gears = l[i].kind == 't' && l[i].w == 2.0f
                  ? !strcmp(l[i].text, "AUTOMATIC") ? TDB_LEFT : !strcmp(l[i].text, "MANUAL") ? TDB_RIGHT : 0 : 0;

        j |= gears;
        if (gears && ui_near(l[i].y, y, 0.045f) && ui_near(l[i].x, x, 0.12f)) {
            t.kind = UT_BUTTON;
            t.button = gears;
            t.then = TDB_A;
        }
    }
    if (!j && ui_find(l, n, "carcorner") && !t.kind && ui_near(y, 0.5f, 0.25f)
        && (x < 0.16f || x > 0.84f)) {  /* the next car, arrow lit or not   */
        t.kind = UT_BUTTON;
        t.button = x < 0.5f ? TDB_LEFT : TDB_RIGHT;
    }
    if (j || ui_find(l, n, "carcorner"))
        return t;                       /* the car's screen: nothing else   */
    for (i = 0; i < n; i++)             /* quick race: the car over the track */
        if (l[i].kind == 'p' && !strncmp(l[i].text, "event_", 6) && l[i].w > 0.3f) {
            if (y > 0.2f && y < 0.86f) {
                t.kind = UT_ROW;
                t.y = y < 0.52f ? 0.246f : 0.596f;
                /* its arrows blink, their places count all the time */
                t.button = x < 0.145f ? TDB_LEFT : x > 0.865f ? TDB_RIGHT : 0;
            }
            return t;
        }
    if (ui_find(l, n, "dial_big")) {
        float dx = (x - 0.5f) * 4.0f / 3.0f, dy = y - 0.5f;

        i = ui_wheel(l, n, x, y, &count);
        if (i >= 0) {
            t.kind = UT_WHEEL;
            t.index = i;
            t.then = TDB_A;
        } else if (dx * dx + dy * dy < 0.2f * 0.2f || (ui_near(x, 0.5f, 0.2f) && ui_near(y, 0.817f, 0.03f))) {
            t.kind = UT_WHEEL;
            t.index = -1;
            t.then = TDB_A;
        }
        return t;
    }
    for (i = 0; i < n; i++)
        if (l[i].kind == 'p' && !strncmp(l[i].text, "event_", 6)
            && ui_near(l[i].x, x, l[i].w * 0.5f) && ui_near(l[i].y, y, l[i].h * 0.5f)) {
            t.kind = UT_TRACK;
            t.x = l[i].x;
            t.y = l[i].y;
            t.then = TDB_A;
            return t;
        }
    for (i = 0; i < n; i++)             /* a volume's ten bars              */
        if (l[i].kind == 'p' && !strcmp(l[i].text, "none_alpha") && ui_near(l[i].y, y, 0.07f)
            && ui_near(l[i].x, x, 0.018f)) {
            int bar = 0;

            for (j = 0; j < n; j++)
                bar += ui_bar(&l[j], l[i].y) == 1 && l[j].x < l[i].x + 0.005f;
            t.kind = UT_BARS;
            t.index = bar;
            t.y = l[i].y;
            return t;
        }
    if (!frame && ui_find(l, n, "speaker")) {
        int name = ui_near(y, 0.75f, 0.03f) && x > 0.53f && x < 0.82f;

        if (name || (ui_near(y, 0.813f, 0.025f) && ui_near(x, 0.5f, 0.22f))) {
            t.kind = UT_ROW;            /* the soundtrack's name: the other */
            t.y = 0.75f;                /* one; the song's: the next song   */
            t.then = name ? TDB_LEFT : TDB_A;
            return t;
        }
    }
    for (i = 0; i < n; i++) {           /* a line of text                   */
        float half = 0.0085f * (float)strlen(l[i].text) + 0.015f, mid = l[i].x;
        int others = 0;

        if (l[i].kind != 't' || l[i].y < 0.2f || l[i].y > 0.86f || !ui_near(l[i].y, y, 0.034f))
            continue;
        if (l[i].w == 0.0f)
            mid += half;
        else if (l[i].w == 1.0f)
            mid -= half;
        if (!ui_near(mid, x, half) && !(frame && ui_near(l[i].x, frame->x, 0.02f)
                                        && ui_near(x, frame->x, frame->w * 0.5f)))
            continue;
        if (!frame && ui_lum(&l[i]) > 0xA0 && !ui_near(l[i].y, now, 0.03f))
            continue;                   /* a heading or a column of facts   */
        if (frame && !ui_near(l[i].y, now, 0.03f)) {
            int row = 0;                /* a list's own line, not its title */

            for (j = 0; j < n; j++)
                row |= l[j].kind == 't' && ui_near(l[j].x, frame->x, 0.02f) && ui_near(l[j].y, l[i].y, 0.01f)
                    && (l[j].colour & 0xFFFFFFu) == 0xC8C8C8u && ui_lum(&l[j]) < 0xFF;
            if (!row)
                continue;
        }
        for (j = 0; j < n; j++)
            others += j != i && ui_near(l[j].y, l[i].y, 0.02f)
                   && (l[j].kind == 't' || !strcmp(l[j].text, "none_alpha"));
        t.kind = UT_ROW;
        t.y = l[i].y;
        if (others && frame && l[i].x > 0.55f)
            t.then = TDB_RIGHT;         /* a setting's value: the next one  */
        else if (!others && (frame || ui_near(l[i].y, now, 0.03f)) && ui_find(l, n, "XboxA")
                 && (frame || ui_find(l, n, "speaker")))
            t.then = TDB_A;
        return t;
    }
    return t;
}

static void ui_press(int code)
{
    s_inject = TDB(code);
    s_inject_hold = 2;
    s_inject_rest = 5;
}

/* One step of the walk, or the button at its end. */
static void ui_walk(const struct ui_item *l, int n)
{
    struct ui_target *t = &s_goto;
    int count = 0, now, arrived = 0, step = 0;

    if (!t->kind)
        return;
    if (++s_goto_steps > 120) {
        t->kind = UT_NONE;
        return;
    }
    if (t->kind == UT_BUTTON) {
        ui_press(t->button);
        t->button = t->then;            /* and the one after it, if any     */
        t->then = 0;
        if (!t->button)
            t->kind = UT_NONE;
        return;
    }
    if (t->kind == UT_LETTER) {         /* its row and column, straight      */
        if (td_recent(s_name_at)) {
            *td_mem32(0x0013EF44u) = (uint32_t)t->index / 10u;
            *td_mem32(0x0013EF48u) = (uint32_t)t->index % 10u;
            if (t->then)
                ui_press(t->then);
        }
        t->kind = UT_NONE;
        return;
    }
    if (t->kind == UT_WHEEL) {
        ui_wheel(l, n, -1.0f, -1.0f, &count);
        now = (int)*td_mem32(TD_WHEEL_SEL);
        arrived = t->index < 0 || count < 2 || now == t->index;
        if (!count)
            t->kind = UT_NONE;          /* the wheel has gone               */
        else if (!arrived)
            step = (t->index - now + count) % count <= count / 2 ? TDB_RIGHT : TDB_LEFT;
    } else if (t->kind == UT_TRACK) {
        const struct ui_item *u = ui_find(l, n, "trk_window");

        if (!u)
            t->kind = UT_NONE;
        else if (ui_near(u->x, t->x, 0.03f) && ui_near(u->y, t->y, 0.05f))
            arrived = 1;
        else if (!ui_near(u->x, t->x, 0.03f))
            step = t->x > u->x ? TDB_RIGHT : TDB_LEFT;
        else
            step = t->y > u->y ? TDB_DOWN : TDB_UP;
    } else {
        float y = ui_row_now(l, n);

        if (y < 0.0f)
            t->kind = UT_NONE;
        else if (!ui_near(y, t->y, 0.03f))
            step = t->y > y ? TDB_DOWN : TDB_UP;
        else if (t->kind == UT_BARS) {
            int i, lit = 0;

            for (i = 0; i < n; i++)
                lit += ui_bar(&l[i], t->y);
            if (lit == t->index)
                arrived = 1;
            else
                step = lit < t->index ? TDB_RIGHT : TDB_LEFT;
        } else
            arrived = 1;
    }
    if (step)
        ui_press(step);
    else if (arrived) {
        if (t->kind == UT_ROW && t->button) {
            if (s_goto_click)
                ui_press(t->button);
        } else if (t->then == TDB_RIGHT) { /* the next value; past the last, back */
            const struct ui_item *a = NULL;
            int i, more = 0;

            for (i = 0; i < n; i++)
                if (l[i].kind == 'p' && !strcmp(l[i].text, "larrow") && l[i].x > 0.2f
                    && ui_near(l[i].y, t->y, 0.04f)) {
                    a = &l[i];
                    more |= a->turn > 1.0f;
                }
            if (!a)
                return;                 /* between two blinks               */
            ui_press(more ? TDB_RIGHT : TDB_LEFT);
        } else if (t->then)
            ui_press(t->then);
        t->kind = UT_NONE;
    }
}

/* Once for each frame drawn, with what it drew. */
static void td_mouse_frame(const struct ui_item *l, int n)
{
    struct ui_target t;

    int i;

    tdc_mouse_take(&s_mouse, 1);
    s_inject_port = 0;
    for (i = 0; i < n; i++)
        s_inject_port |= l[i].kind == 't' && !strcmp(l[i].text, "PLAYER 2");
    if (s_key_capture) {
        s_goto.kind = UT_NONE;
        s_inject = 0;
        return;
    }
    if (s_inject_hold && --s_inject_hold == 0)
        s_inject = 0;
    if (s_inject_rest)
        s_inject_rest--;
    if (s_mouse.right) {
        s_goto.kind = UT_BUTTON;
        s_goto.button = TDB_B;
        s_goto.then = 0;
    } else if (s_mouse.wheel && !s_vid_open) {
        s_goto.kind = UT_BUTTON;
        s_goto.then = 0;
        s_goto.button = ui_find(l, n, "dial_big") || ui_find(l, n, "trk_window")
                      ? (s_mouse.wheel > 0 ? TDB_LEFT : TDB_RIGHT) : (s_mouse.wheel > 0 ? TDB_UP : TDB_DOWN);
    } else if (s_mouse.inside && (s_mouse.left || s_mouse.moved)) {
        t = ui_at(l, n, s_mouse.x, s_mouse.y);
        if (s_mouse.left) {
            if (!t.kind && td_recent(s_title_at)) {
                t.kind = UT_BUTTON;
                t.button = TDB_START;
            }
            if (t.kind) {
                s_goto = t;
                s_goto_steps = 0;
                s_goto_click = 1;
                if (tdc_trace())
                    fprintf(stderr, "[UI] click %.3f %.3f: %d button %d index %d then %d row %.3f\n",
                            s_mouse.x, s_mouse.y, t.kind, t.button, t.index, t.then, t.y);
            }
        } else if (!s_goto.then && !(s_goto.kind && s_goto_click) && s_goto.kind != UT_BUTTON && s_goto.kind != UT_BARS) {
            /* over an entry: the selection follows, nothing is pressed */
            if (t.kind == UT_BUTTON || t.kind == UT_BARS || (t.kind == UT_WHEEL && t.index < 0))
                t.kind = UT_NONE;
            t.then = 0;
            s_goto = t;
            s_goto_steps = 0;
            s_goto_click = 0;
        }
    }
    if (!s_inject_rest)
        ui_walk(l, n);
    if (!s_goto.kind)
        s_goto.then = 0;
}

/* Text boxes too wide for their screen. The game's box breaks a line at a
 * space once it is wider than its style says (+0x10, parts of the screen);
 * these two styles say more than the screen has room for:
 *   Download (0x1447D0): the text ran into the car's picture at 0.52. It is a
 *   line longer when broken, so the box grows down by one (its place is its
 *   middle, given three times: before, on and after the screen);
 *   mission title (0x174DD4): 0.078 + 1.0 went past the right edge. */
static void td_text_boxes(void)
{
    static int done;
    int i;

    if (done++)
        return;
    *(float *)td_mem32(0x00144464u) = 0.420f;
    *(float *)td_mem32(0x00144468u) = 0.590f;
    for (i = 0; i < 3; i++)
        *(float *)td_mem32(0x001446E0u + 8u * (uint32_t)i) = 0.5325f;
    *(float *)td_mem32(0x00174AD4u) = 0.844f;
}

/* TD_TEST_SCREEN=n[:car] opens menu screen n of the table at 0x146218; the car
 * counts as just won, for the Download screen (23). n-m opens each in turn.
 * TD_TEST_CARS=n shows the nth six of the 38 cars (0 to 6) that Quick Race
 * does not offer in the places of the six it does. */
static void td_test_cars(int n)
{
    static const uint8_t place[6] = { 7, 11, 18, 19, 21, 22 };
    uint32_t car[44], *t = td_mem32(0x001255D8u);   /* folder, name, textures, low ones */
    static int done;
    int i, k, from;

    if (done++)
        return;
    for (i = k = 0; i < 44; i++)
        if (!memchr(place, i, 6))
            car[k++] = (uint32_t)i;
    for (i = 0, from = n * 6; i < 6 && from + i < k; i++) {
        memcpy(t + 26 * place[i], t + 26 * car[from + i], 16);
        td_mem32(0x00125460u)[place[i]] = td_mem32(0x00125460u)[car[from + i]];
        *td_mem32(td_mem32(0x00125460u)[place[i]]) = 0;      /* no police car */
        fprintf(stderr, "[CARS] %d: %s\n", i, (const char *)((uintptr_t)t[26 * place[i] + 1] + g_xbox_mem_offset));
    }
}

static void td_test_screen(void)
{
    static int n = -2, last, car = -1;
    const char *e;

    if (n == -2) {
        n = -1;
        if ((e = getenv("TD_TEST_SCREEN")) != NULL && sscanf(e, "%d-%d", &n, &last) < 2) {
            sscanf(e, "%d:%d", &n, &car);
            last = n;
        }
    }
    if (s_ui_frame == 100 && (e = getenv("TD_TEST_CARS")) != NULL)
        td_test_cars(atoi(e));
    if (n < 0 || n > last || s_ui_frame < 400 || s_ui_frame % 200)
        return;
    if (car >= 0)
        *(volatile uint8_t *)((uintptr_t)(*td_mem32(0x0017C4E0u) + 0x2AFu + (uint32_t)car) + g_xbox_mem_offset) = 2;
    fprintf(stderr, "[SCREEN] %d\n", n);
    g_esp -= 8;
    td_mem32(g_esp)[0] = 0;
    td_mem32(g_esp)[1] = (uint32_t)n++;
    sub_000288E0();
    g_esp += 4;
    s_ui_frame++;
}

void sub_00052250(void)
{
    uint32_t m, pad = TD_PADS + 0x34u * (uint32_t)tdc_key_port();
    static int hold;                   /* no key counts until all are up    */
    /* each button's byte in the pad's record: the D-pad's are its last four */
    static const uint8_t at[] = { 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 10, 11 };
    int c;

    td_text_boxes();
    sub_00052250_gen();
    td_test_screen();
    /* The game polls many times a frame: a frame is one that drew something. */
    if (s_ui_n[s_ui_now]) {
        s_ui_frame++;
        for (c = 0; c < 4 * 12; c++)    /* before the keys' own are written */
            if (*(volatile uint8_t *)((uintptr_t)(TD_PADS + 0x34u * (uint32_t)(c / 12) + 0x10u + at[c % 12])
                                      + g_xbox_mem_offset) > 64)
                tdc_pad_used(c / 12);
        td_mouse_frame(s_ui[s_ui_now], s_ui_n[s_ui_now]);
        if (tdc_trace() && s_ui_frame % 60 == 0)
            for (c = 0; c < s_ui_n[s_ui_now]; c++) {
                struct ui_item *u = &s_ui[s_ui_now][c];

                fprintf(stderr, "[UI] %u %c %.3f %.3f %.3f %.3f turn %.2f %08X %s\n", s_ui_frame, u->kind,
                        u->x, u->y, u->w, u->h, u->turn, u->colour, u->text);
            }
        s_ui_now ^= 1;
        s_ui_n[s_ui_now] = 0;
        if (tdc_device_frame())
            td_button_texts();
    }
    m = td_menu_keys();
    if (s_key_capture)
        hold = 1;
    else if (hold && !m)
        hold = 0;
    if (hold)
        m = 0;
    for (c = TDB_UP; c <= TDB_BACK; c++) {
        if (m & TDB(c))
            *(volatile uint8_t *)((uintptr_t)(pad + 0x10u + at[c - TDB_UP]) + g_xbox_mem_offset) = 0xFF;
        if (s_inject & TDB(c))
            *(volatile uint8_t *)((uintptr_t)(TD_PADS + 0x34u * s_inject_port + 0x10u + at[c - TDB_UP])
                                  + g_xbox_mem_offset) = 0xFF;
    }
}

/* "Any button", asked while a film plays: the keys and a click too. */
extern void sub_00052470_gen(void);
void sub_00052470(void)
{
    struct tdc_mouse m;

    sub_00052470_gen();
    tdc_mouse_take(&m, 0);
    if (m.left || tdc_vk(XBOX_VK_RETURN) || tdc_vk(XBOX_VK_SPACE) || tdc_vk(XBOX_VK_ESCAPE))
        g_eax = 1;
}

extern void sub_000214D0_gen(void);
extern void sub_00017BE0(void);
extern void sub_00017B70(void);
extern void sub_00017BD0(void);
extern void sub_00017B60(void);
extern void sub_00017B30(void);
extern void sub_00017D60(void);
extern void sub_0001D4F0(void);
extern void sub_000123B0_gen(void);
static int s_pass_accept;              /* the next question about A is yes  */
#include "td_music.h"
static int s_music_row;                /* the Sound screen's Soundtrack row */
void sub_000123B0(void)
{
    if (s_music_row) {                 /* td_music_keys has had these       */
        uint32_t b = *td_mem32(g_esp + 8u);

        if (b == 0x444u || b == 0x888u) {
            g_eax = 0;
            g_esp += 4;
            return;
        }
        if (b == TD_PAD_ACCEPT)
            *td_mem32(g_esp + 8u) = 0x40000u;           /* START still leaves */
    }
    if (s_pass_accept && *td_mem32(g_esp + 8u) == TD_PAD_ACCEPT) {
        s_pass_accept = 0;
        g_eax = 1;
        g_esp += 4;
        return;
    }
    sub_000123B0_gen();
}
extern void sub_000284B0(void);
extern void sub_000147A0(void);
extern void sub_00015940(void);

static uint32_t s_vid;                 /* guest: ids, names, strings        */
static uint32_t s_vid_entry;           /* our place on the wheel            */
static uint32_t s_vid_first;           /* the controller page's own id      */
static int s_vid_row, s_vid_unsaved;

struct td_vid_row {
    const char *label;
    const char *key;                   /* NULL: a row of its own            */
    const char *const *values;         /* what the player reads, in the     */
    const char *const *config;         /* order of what is set              */
    const char *help;
};

static const char *const k_mode_t[] = { "WINDOW", "FULLSCREEN", NULL };
static const char *const k_bool_c[] = { "false", "true", NULL };
static const char *const k_asp_t[] = { "AUTOMATIC", "4:3", "16:9", "16:10", "21:9", NULL };
static const char *const k_asp_c[] = { "auto", "4:3", "16:9", "16:10", "21:9", NULL };
static const char *const k_gq_t[] = { "AUTOMATIC", "HIGH", "MEDIUM", "LOW", NULL };
static const char *const k_gq_c[] = { "auto", "high", "medium", "low", NULL };
static const char *const k_hud_t[] = { "ORIGINAL 4:3", "16:9", "WINDOW EDGES", NULL };
static const char *const k_hud_c[] = { "4:3", "16:9", "edges", NULL };
static const char *const k_vs_t[] = { "AUTOMATIC", "ON", "OFF", NULL };
static const char *const k_vs_c[] = { "stock", "on", "off", NULL };
static const char *const k_an_t[] = { "STANDARD", "ANISOTROPIC 2X", "ANISOTROPIC 4X",
                                      "ANISOTROPIC 8X", "ANISOTROPIC 16X", NULL };
static const char *const k_an_c[] = { "0", "2", "4", "8", "16", NULL };
static const char *const k_ct_t[] = { "OG", "HIGH RESOLUTION", NULL };
static const char *const k_ct_c[] = { "off", "on", NULL };
static const char *const k_fi_t[] = { "SHARP", "SMOOTH", "WHOLE PIXELS", NULL };
static const char *const k_fi_c[] = { "nearest", "linear", "integer", NULL };
static const char *const k_mo_t[] = { "ORIGINAL", "STRETCH", "ZOOM", NULL };
static const char *const k_mo_c[] = { "black", "fit", "fill", NULL };

static const char *const k_fr_t[] = { "60 (ORIGINAL)", "MATCH DISPLAY", "120", "144", "165",
                                      "240", "360", "UNLIMITED", NULL };
static const char *const k_fr_c[] = { "60", "display", "120", "144", "165", "240", "360",
                                      "unlimited", NULL };

/* The usual PC sizes, and the console's own. render.size in the config. */
static const char *const k_re_t[] = {
    "NATIVE", "640 X 480 (XBOX)", "800 X 600", "1024 X 768",
    "1152 X 864", "1280 X 720", "1280 X 800", "1280 X 960",
    "1280 X 1024", "1366 X 768", "1440 X 900", "1600 X 900",
    "1600 X 1200", "1680 X 1050", "1920 X 1080", "1920 X 1200",
    "2048 X 1536", "2560 X 1080", "2560 X 1440", "2560 X 1600",
    "3440 X 1440", "3840 X 1600", "3840 X 2160", "5120 X 1440",
    "5120 X 2160", "5120 X 2880", "7680 X 4320",
    NULL
};
static const char *const k_re_c[] = {
    "native", "640x480", "800x600", "1024x768",
    "1152x864", "1280x720", "1280x800", "1280x960",
    "1280x1024", "1366x768", "1440x900", "1600x900",
    "1600x1200", "1680x1050", "1920x1080", "1920x1200",
    "2048x1536", "2560x1080", "2560x1440", "2560x1600",
    "3440x1440", "3840x1600", "3840x2160", "5120x1440",
    "5120x2160", "5120x2880", "7680x4320",
    NULL
};

enum { VID_RES = 1, VID_GAMMA = 10, VID_BRIGHT = 11, VID_FPS = 13, VID_RESET = 14, VID_ROWS = 15 };

static const struct td_vid_row k_vid[VID_ROWS] = {
    { "DISPLAY MODE", "present.fullscreen", k_mode_t, k_bool_c,
      "Fullscreen fills the whole screen" },
    { "RESOLUTION", "render.size", k_re_t, k_re_c,
      "Native follows your window or screen" },
    { "GRAPHICS QUALITY", "render.quality", k_gq_t, k_gq_c,
      "Lower is faster, Automatic adapts to your PC" },
    { "ASPECT RATIO", "display.aspect", k_asp_t, k_asp_c,
      "The shape of the picture" },
    { "HUD", "display.hud", k_hud_t, k_hud_c,
      "Where the map, laps and speedometer sit" },
    { "FRAME RATE", "present.fps", k_fr_t, k_fr_c,
      "Smoother motion, the race runs the same" },
    { "VSYNC", "present.vsync", k_vs_t, k_vs_c,
      "On stops the picture from tearing" },
    { "TEXTURE FILTERING", "render.aniso", k_an_t, k_an_c,
      "Sharper roads in the distance" },
    { "CAR TEXTURE", "textures.world", k_ct_t, k_ct_c,
      "High Resolution redraws the cars, OG is original" },
    { "SCREEN SCALING", "present.filter", k_fi_t, k_fi_c,
      "How the picture is fitted to the window" },
    { "GAMMA", "display.gamma", NULL, NULL,
      "Higher lifts the dark parts, 1.00 is the Xbox" },
    { "BRIGHTNESS", "display.brightness", NULL, NULL,
      "100 is the original picture" },
    { "MOVIES", "display.movie", k_mo_t, k_mo_c,
      "How movies fill a wide screen" },
    { "FPS COUNTER", NULL, NULL, NULL,
      "Shown in the top right corner" },
    { "RESTORE DEFAULTS", NULL, NULL, NULL,
      "Puts this page back as it was" },
};

static void td_vid_get(const char *key, char *b, size_t n)
{
    const struct enhance_item *it = enhance_menu_toolkit_item(key);
    const char *v = it ? it->get(it, b, n) : NULL;

    if (!v)
        b[0] = 0;
    else if (v != b)
        snprintf(b, n, "%s", v);
}

static void td_vid_set(const char *key, const char *value)
{
    const struct enhance_item *it = enhance_menu_toolkit_item(key);

    if (it)
        it->set(it, value);
    s_vid_unsaved = 45;                /* frames of rest before the save    */
}

/* As packaging/config.default.toml has it. The console's picture was made for a
 * television in a dark room and is very dark on a monitor. */
#define TD_GAMMA_DEFAULT "140"

/* The resolution being looked for: the window changes once the row rests. */
static int s_res_next = -1;

static void td_res_apply(void)
{
    int at = s_res_next;

    s_res_next = -1;
    if (at < 0)
        return;
    td_vid_set("render.scale", "1");           /* before native, which it ends */
    td_vid_set("render.native", "true");
    td_vid_set("display.aspect", "auto");      /* the picture has its shape   */
    td_vid_set("render.size", k_re_c[at]);
}

static const char *const k_vid_keys[] = {
    "present.fullscreen", "render.native", "render.scale", "display.aspect", "display.hud",
    "present.fps", "present.vsync", "render.aniso", "present.filter", "display.brightness", "display.movie",
    "overlay.stats", "overlay.stats_short", "display.gamma", "render.size", "textures.world",
    "render.quality",
};
/* The TOML text of each: strings in quotes, the rest bare. */
static const char k_vid_quoted[] = { 0, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1, 0, 0, 0, 1, 1, 1 };
static const char *const k_vid_def[] = {
    "false", "true", "1", "auto", "edges", "display", "stock", "0", "nearest", "100", "black",
    "false", "false", TD_GAMMA_DEFAULT, "native", "on", "auto",
};
#define VID_KEYS ((int)(sizeof k_vid_keys / sizeof k_vid_keys[0]))

static void td_vid_save(void)
{
    const char *path = enhance_cfg_user_path(), *vals[VID_KEYS];
    char text[VID_KEYS][48], v[40], err[160] = "";
    int i;

    td_res_apply();
    if (!path || !nv2a_overlay_menu_trylock())
        return;                        /* F10's menu is busy: next frame    */
    for (i = 0; i < VID_KEYS; i++) {
        td_vid_get(k_vid_keys[i], v, sizeof v);
        snprintf(text[i], sizeof text[i], k_vid_quoted[i] ? "\"%s\"" : "%s", v);
        vals[i] = v[0] ? text[i] : NULL;
    }
    if (enhance_cfg_patch(path, k_vid_keys, vals, VID_KEYS, err, sizeof err) != 0)
        fprintf(stderr, "[MENU] video settings not saved: %s\n", err);
    nv2a_overlay_menu_unlock();
    s_vid_unsaved = 0;
}

/* What a row reads now; for a list also its place, and -1 when the config
 * holds a value the page does not offer. */
static int td_vid_value(int row, char *b, size_t n)
{
    const struct td_vid_row *r = &k_vid[row];
    char v[40];
    int i;

    b[0] = 0;
    if (row == VID_RESET)
        return 0;
    if (row == VID_RES) {
        if (s_res_next >= 0) {
            snprintf(b, n, "%s", k_re_t[s_res_next]);
            return s_res_next;
        }
        td_vid_get("render.native", v, sizeof v);
        td_vid_get("render.size", b, n);
        if (strcmp(v, "true") && !strcmp(b, "native")) {   /* F10's Render scale */
            td_vid_get("render.scale", v, sizeof v);
            i = atoi(v) < 1 ? 1 : atoi(v);
            snprintf(b, n, "CUSTOM, %uX", (unsigned)i);
            return 0;
        }
    }
    if (row == VID_FPS) {
        td_vid_get("overlay.stats", v, sizeof v);
        i = !strcmp(v, "true");
        td_vid_get("overlay.stats_short", v, sizeof v);
        if (i && strcmp(v, "true"))
            i = 2;
        snprintf(b, n, "%s", i == 2 ? "DETAILED" : i ? "ON" : "OFF");
        return i;
    }
    td_vid_get(r->key, v, sizeof v);
    snprintf(b, n, "%s", v);
    if (row == VID_GAMMA)
        snprintf(b, n, "%d.%02d", atoi(v) / 100, atoi(v) % 100);
    if (row == VID_BRIGHT || row == VID_GAMMA)
        return atoi(v);
    for (i = 0; r->config[i]; i++)
        if (!strcmp(r->config[i], v)) {
            snprintf(b, n, "%s", r->values[i]);
            return i;
        }
    return -1;
}

/* A step on a row; test only: whether there is one. */
static int td_vid_step(int row, int by, int test)
{
    char v[40];
    int at = td_vid_value(row, v, sizeof v), to = at + by, top, low = 0;

    if (row == VID_RESET)
        return 0;
    if (row == VID_FPS)
        top = 2;
    else if (row == VID_BRIGHT) {
        to = at + 5 * by;
        low = 50;
        top = 150;
    } else if (row == VID_GAMMA) {
        to = at + 5 * by;
        low = 80;
        top = 250;
    } else
        for (top = 0; k_vid[row].config[top + 1]; top++)
            ;
    if (to < low || to > top)
        return 0;
    if (test)
        return 1;
    if (row == VID_RES) {
        s_res_next = to;
        s_vid_unsaved = 45;
    } else if (row == VID_FPS) {
        td_vid_set("overlay.stats_short", to == 1 ? "true" : "false");
        td_vid_set("overlay.stats", to ? "true" : "false");
    } else if (row == VID_BRIGHT || row == VID_GAMMA) {
        snprintf(v, sizeof v, "%d", to);
        td_vid_set(k_vid[row].key, v);
    } else
        td_vid_set(k_vid[row].key, k_vid[row].config[to]);
    return 1;
}

static void td_vid_reset(void)
{
    int i;

    s_res_next = -1;
    td_vid_set("render.scale", "1");           /* before native, which it ends */
    for (i = 0; i < VID_KEYS; i++)
        if (strcmp(k_vid_keys[i], "render.scale"))
            td_vid_set(k_vid_keys[i], k_vid_def[i]);
}

static uint32_t td_f(float f)
{
    union { float f; uint32_t u; } x;

    x.f = f;
    return x.u;
}

/* A cdecl call into the game. */
static uint32_t td_call(void (*fn)(void), int n, const uint32_t *arg)
{
    uint32_t esp = g_esp;
    int i;

    for (i = n - 1; i >= 0; i--) {
        g_esp -= 4;
        *td_mem32(g_esp) = arg[i];
    }
    g_esp -= 4;
    *td_mem32(g_esp) = 0;
    fn();
    g_esp = esp;
    return g_eax;
}

static uint32_t td_call1(void (*fn)(void), uint32_t a)
{
    return td_call(fn, 1, &a);
}

static int td_press(uint32_t buttons)
{
    uint32_t a[3] = { 0xF, buttons, 2 };

    return td_call(sub_000123B0, 3, a) != 0;
}

static void td_text(float x, float y, float scale, uint32_t colour, const char *text)
{
    uint32_t a[4] = { td_f(x), td_f(y), 0, s_vid + TD_VID_LINE };

    td_call1(sub_00017BD0, td_f(scale));
    td_call1(sub_00017B30, colour);
    td_put_string(s_vid + TD_VID_LINE, text);
    td_call(sub_00017D60, 4, a);
}

static void td_arrow(float x, float y, float turn, uint32_t colour)
{
    uint32_t a[9] = { s_vid + 96u, 0, colour, td_f(turn), td_f(x), td_f(y), 0,
                      td_f(0.030f), td_f(0.040f) };

    td_call(sub_0001D4F0, 9, a);
}

/* ── Soundtracks: the game's own and Custom Music ─────────────────────────
 *
 * The game can play the songs a player copied to the Xbox's hard disk ("user
 * soundtracks"), and lists them on the Sound screen after its own. Here that
 * list is one entry long, the Custom Music folder. The profile (*0x17C4E0)
 * says what plays: +0x4BC bit 0 a user soundtrack, bits 1-16 its song, +0x4C8
 * its id, +0x4C0 the game's own song. The race reads the same. */
#define TD_PROFILE (*td_mem32(0x0017C4E0u))
extern void sub_0004A440_gen(void);
extern void sub_0004A720_gen(void);
extern void sub_00022600_gen(void);
extern void sub_0001C470(void);
extern void sub_0002E580(void);

/* A song by its path: the game's own. */
void sub_0004A440(void)
{
    char b[80];

    td_get_string(*td_mem32(g_esp + 4u), b, sizeof b);
    tdm_default(b);
    sub_0004A440_gen();
}

/* The names of the user's soundtracks: (address for the names, longest). */
void sub_0004A540(void)
{
    static uint32_t name;

    if (!name)
        name = recomp_guest_alloc(32, 16);
    if (name) {
        td_put_string(name, tdm_scan() ? "Custom Music" : "Custom (none)");
        *td_mem32(*td_mem32(g_esp + 4u)) = name;
    }
    g_eax = name != 0;
    g_esp += 4;
}

/* The id of one. */
void sub_0004A660(void)
{
    g_eax = TDM_ID;
    g_esp += 4;
}

/* Its songs. */
void sub_0004A670(void)
{
    g_eax = *td_mem32(g_esp + 4u) == TDM_ID ? (uint32_t)tdm_count() : 0;
    g_esp += 4;
}

/* Plays (soundtrack, song). The game opens a song of its own, for the format
 * and the stream, and sub_0004A720 below gives it ours. */
void sub_0004A4A0(void)
{
    uint32_t song = *td_mem32(g_esp + 8u);

    *td_mem32(g_esp + 4u) = 0x000CB238u;                /* MUSIC\\AB-MILK.wma */
    if (tdm_count())
        tdm_play((int)song);
    else
        tdm_default("AB-MILK");
    sub_0004A440_gen();
}

/* One 8 KB block of music: (its number). */
void sub_0004A720(void)
{
    if (!tdm_custom()) {
        sub_0004A720_gen();
        return;
    }
    tdm_fill((void *)((uintptr_t)(*td_mem32(0x0019DE00u) + (*td_mem32(g_esp + 4u) << 13)) + g_xbox_mem_offset),
             0x2000u);
    if (*td_mem32(TD_PROFILE + 0x4BCu) & 1u)           /* the song after it has begun */
        *td_mem32(TD_PROFILE + 0x4BCu) = (*td_mem32(TD_PROFILE + 0x4BCu) & ~0x1FFFEu)
                                       | ((uint32_t)tdm_index() & 0xFFFFu) << 1;
    g_eax = 0;
    g_esp += 4;
}

/* The Sound screen. On Soundtrack left and right pick the soundtrack, which
 * stays picked however the screen is left, and A plays its next song. */
static void td_music_keys(void)
{
    uint32_t p = TD_PROFILE, *now = (uint32_t *)td_mem32(0x001BC060u);
    int pick = td_press(0x888u) || td_press(0x444u), next = td_press(0x1000u);

    if (pick) {
        *now = !*now;
        *td_mem32(0x001BC064u) = *now;
        *td_mem32(p + 0x4C8u) = TDM_ID;
        *td_mem32(p + 0x4BCu) = (*td_mem32(p + 0x4BCu) & ~1u) | *now;
    } else if (!next)
        return;
    if (*now && tdm_count()) {
        int song = (int)(*td_mem32(p + 0x4BCu) >> 1 & 0xFFFFu) + next;

        td_call(sub_0004A4A0, 2, (uint32_t[]){ TDM_ID, (uint32_t)(song % tdm_count()) });
    } else {
        if (next)
            *td_mem32(p + 0x4C0u) = (*td_mem32(p + 0x4C0u) + 1u) % *td_mem32(0x0013C47Cu);
        *td_mem32(p + 0x4BCu) &= ~1u;                   /* an empty folder: the game's own */
        td_call(sub_0001C470, 0, NULL);
        *td_mem32(p + 0x4BCu) |= *now;
    }
    td_call1(sub_0002E580, *td_mem32(p + 0x4B4u));      /* its volume       */
}

static void td_music_draw(void)
{
    struct tdm_song s;
    char b[96];
    int n;

    if (!s_vid || !tdm_info(&s))
        return;
    if (*td_mem32(0x001BC040u) != 2u)
        n = 0x56;
    else
        n = 0xFF;
    td_call1(sub_00017BE0, 5);
    td_call1(sub_00017B60, 0);
    td_call1(sub_00017B70, 2);
    snprintf(b, sizeof b, "%s%s%s", s.artist, s.artist[0] ? " - " : "", s.title);
    if (strlen(b) > 58)
        strcpy(b + 55, "...");
    td_text(0.5f, 0.813f, 0.75f, (uint32_t)n << 24 | 0xC8C8C8u, b);
    td_call1(sub_00017B70, 0);
}

void sub_00022600(void)
{
    if (*td_mem32(0x001BC040u) == 2u) {
        td_music_keys();
        s_music_row = 1;
        s_next_at = s_ui_frame;
        if (!s_next_word && (s_next_word = recomp_guest_alloc(16, 16)))
            td_put_string(s_next_word, "Next track");
    }
    sub_00022600_gen();
    s_music_row = 0;
    td_music_draw();
}

static void td_vid_draw(void)
{
    int i;
    char v[48];

    td_call1(sub_00017BE0, 5);
    td_call1(sub_00017B70, 0);
    td_call1(sub_00017B60, 0);
    for (i = 0; i < VID_ROWS; i++) {
        float y = 0.225f + 0.0388f * (float)i;
        uint32_t c = i == s_vid_row ? 0xFFC8C8C8u : 0x56C8C8C8u;

        td_vid_value(i, v, sizeof v);
        td_text(0.135f, y, 0.9f, c, k_vid[i].label);
        if (v[0])
            td_text(0.575f, y, 0.9f, c, v);
        if (i == s_vid_row && td_vid_step(i, -1, 1))
            td_arrow(0.545f, y, 0.0f, c);
        if (i == s_vid_row && td_vid_step(i, 1, 1))
            td_arrow(0.900f, y, 3.14159f, c);
    }
    td_text(0.135f, 0.812f, 0.75f, 0xFFC8C8C8u, k_vid[s_vid_row].help);
}

/* ── CONTROLS: icons, keys, mouse ─────────────────────────────────────────
 *
 * The Options wheel's first entry, in place of the controller page, which it
 * leads to: the pages are PAGE_CTL, the settings, and PAGE_KEYS, a key for
 * each action as the PC version's Redefine had. */
enum { PAGE_NONE, PAGE_VID, PAGE_CTL, PAGE_KEYS };
enum { CTL_ICONS, CTL_KEYS, CTL_PAD, CTL_STEER, CTL_PLAYER, CTL_MOUSE, CTL_VIBRATE, CTL_LIGHT,
       CTL_LIGHT_LEVEL, CTL_POLICE, CTL_DEAD_L, CTL_DEAD_R, CTL_RESET, CTL_ROWS };
#define KEYS_ROWS (TDK_COUNT + 1)
#define TD_TEXT_CONTROLS 0x00007E19u
#define TD_TEXT_KEYS     0x00007E1Au

static const struct { const char *label, *help; } k_ctl[CTL_ROWS] = {
    { "BUTTON ICONS", "Automatic: those of the controller you use" },
    { "KEYBOARD KEYS", "Choose a key for each action" },
    { "CONTROLLER BUTTONS", "Choose what each button does" },
    { "KEYBOARD STEERING", "Smooth turns the wheel gradually" },
    { "KEYBOARD PLAYS", "Alone, controller 1 becomes player 2" },
    { "MOUSE IN MENUS", "Point and click, right button goes back" },
    { "VIBRATION", "In the grips, and in Xbox One triggers" },
    { "LIGHT BAR", "On PlayStation controllers. Off: always dark" },
    { "LIGHT BAR BRIGHTNESS", "How strongly the light bar shines" },
    { "POLICE LIGHTS", "The light bar flashes with the police" },
    { "LEFT STICK DEAD ZONE", "Raise it if the car pulls to one side" },
    { "RIGHT STICK DEAD ZONE", "Raise it if the stick drifts" },
    { "RESTORE DEFAULTS", "Select it to reset this page" },
};
static int s_key_row = -1;             /* the action waiting for its key    */
static int s_page_row[4];

static int ctl_setting(int row)
{
    return row == CTL_ICONS ? TDC_ICONS : row == CTL_STEER ? TDC_STEER
         : row == CTL_PLAYER ? TDC_KEY_PLAYER : row == CTL_MOUSE ? TDC_MOUSE
         : row == CTL_VIBRATE ? TDC_VIBRATE : row == CTL_DEAD_L ? TDC_DEAD_L
         : row == CTL_DEAD_R ? TDC_DEAD_R : row == CTL_LIGHT ? TDC_LIGHT
         : row == CTL_LIGHT_LEVEL ? TDC_LIGHT_LEVEL : row == CTL_POLICE ? TDC_POLICE : -1;
}

static void td_ctl_value(int row, char *b, size_t n)
{
    int s = ctl_setting(row);

    snprintf(b, n, "%s", s >= 0 ? tdc_choice_name(s, tdc_get(s)) : "");
}

static int td_ctl_step(int row, int by, int test)
{
    int s = ctl_setting(row), to = s >= 0 ? tdc_get(s) + by : -1;

    if (to < 0 || to >= tdc_choices(s))
        return 0;
    if (!test)
        tdc_set(s, to);
    return 1;
}

/* The rows of the page that is open, for all three. */
static int td_page_rows(void)
{
    return s_vid_open == PAGE_VID ? VID_ROWS : s_vid_open == PAGE_CTL ? CTL_ROWS : KEYS_ROWS;
}

static float td_page_y(int row)
{
    return 0.225f + (s_vid_open == PAGE_CTL ? 0.0365f : 0.0388f) * (float)row;
}

static int td_page_step(int row, int by, int test)
{
    return s_vid_open == PAGE_VID ? td_vid_step(row, by, test)
         : s_vid_open == PAGE_CTL ? td_ctl_step(row, by, test) : 0;
}

static void td_page_draw(void)
{
    static const char *const names[] = { "XboxA", "XboxB", "XboxX", "XboxY", "XboxWhite", "XboxBlack",
                                         "XboxLTrig", "XboxRTrig", "lstick", "rstick" };
    static const uint8_t slots[] = { TDS_ENTER, TDS_ESC, TDS_X, TDS_Y, TDS_PGUP, TDS_PGDN,
                                     TDK_BRAKE, TDK_ACCEL, TDS_STEER, TDK_CAM };
    int i, n = td_page_rows();
    char v[48];

    td_call1(sub_00017BE0, 5);
    td_call1(sub_00017B70, 0);
    td_call1(sub_00017B60, 0);
    for (i = 0; i < n; i++) {
        float y = td_page_y(i);
        uint32_t c = i == s_vid_row ? 0xFFC8C8C8u : 0x56C8C8C8u;
        const char *label;

        if (s_vid_open == PAGE_CTL) {
            label = k_ctl[i].label;
            td_ctl_value(i, v, sizeof v);
        } else if (i < TDK_COUNT) {
            label = tdc_action_name[i];
            if (i == s_key_row)
                snprintf(v, sizeof v, "%s", s_ui_frame & 16 ? "PRESS A KEY" : "");
            else
                tdc_key_text(tdc_bound(i), v, sizeof v);
        } else {
            label = "RESTORE DEFAULTS";
            v[0] = 0;
        }
        td_text(0.135f, y, 0.9f, c, label);
        if (v[0])
            td_text(0.575f, y, 0.9f, c, v);
        if (i == s_vid_row && td_page_step(i, -1, 1))
            td_arrow(0.545f, y, 0.0f, c);
        if (i == s_vid_row && td_page_step(i, 1, 1))
            td_arrow(0.900f, y, 3.14159f, c);
    }
    if (s_vid_open == PAGE_CTL) {
        int keys = tdc_keys_used();

        /* The buttons, and under each its key; the row in use is the bright one. */
        tdc_key_slots(1);
        s_icon_as_is = 1;
        for (i = 0; i < 20; i++) {
            uint32_t a[9] = { i < 10 ? s_vid + 160u : *td_mem32(0x0013CB98u + 4u * tdc_key_slot_name[slots[i - 10]]),
                              0, (i >= 10) == keys ? 0xFFC8C8C8u : 0x56C8C8C8u, 0,
                              td_f(0.155f + 0.0555f * (float)(i % 10)), td_f(i < 10 ? 0.7175f : 0.7700f), 0,
                              td_f(0.0375f), td_f(0.050f) };

            if (i < 10)
                td_put_string(s_vid + 160u, names[i]);
            td_call(sub_0001D4F0, 9, a);
        }
        s_icon_as_is = 0;
        td_text(0.135f, 0.822f, 0.75f, 0xFFC8C8C8u, k_ctl[s_vid_row].help);
    } else if (s_key_row >= 0)
        td_text(0.135f, 0.822f, 0.75f, 0xFFC8C8C8u, "Press the new key, or a mouse button to cancel");
    else
        td_text(0.135f, 0.822f, 0.75f, 0xFFC8C8C8u,
                s_vid_row < TDK_COUNT ? "Select it, then press the new key" : "Back to the PC version's keys");
}

/* The entry's name under the wheel is a widget: out of the way meanwhile. */
static void td_vid_show(int open)
{
    uint32_t a[2] = { TD_OPT_SCREEN, s_vid + 104u }, w = td_call(sub_000284B0, 2, a);

    if (w) {
        a[0] = w;
        a[1] = !open;
        td_call(sub_000147A0, 2, a);
    }
    a[0] = TD_OPT_SCREEN;
    a[1] = s_vid + 116u;
    w = td_call(sub_000284B0, 2, a);
    if (w) {
        uint32_t t[3] = { w, open == PAGE_VID ? TD_TEXT_VIDEO : open == PAGE_CTL ? TD_TEXT_CONTROLS
                             : open ? TD_TEXT_KEYS : TD_TEXT_OPTIONS, 0 };

        td_call(sub_00015940, 3, t);
    }
    s_vid_open = open;
    s_vid_row = s_page_row[open];
}

static void td_video_wheel(volatile uint32_t *arg)
{
    uint32_t i, n = arg[3];

    if (arg[0] != TD_OPT_SCREEN || n < 1 || n > 5)
        return;
    s_vid_open = 0;
    if (!s_vid)
        s_vid = recomp_guest_alloc(512, 16);
    if (!s_vid)
        return;
    for (i = 0; i < n; i++) {
        td_mem32(s_vid)[i] = td_mem32(arg[1])[i];
        td_mem32(s_vid)[6 + i] = td_mem32(arg[2])[i];
    }
    td_put_string(s_vid + 48u, "PC SETTINGS");
    td_put_string(s_vid + 80u, "movies");
    td_put_string(s_vid + 96u, "larrow");
    td_put_string(s_vid + 104u, "option_name");
    td_put_string(s_vid + 116u, "title");
    td_put_string(s_vid + 128u, "CONTROLS");
    td_put_string(s_vid + 140u, "KEYBOARD KEYS");
    s_vid_first = td_mem32(s_vid)[0];
    td_mem32(s_vid)[0] = TD_TEXT_CONTROLS;
    td_mem32(s_vid)[n] = TD_TEXT_VIDEO;
    td_mem32(s_vid)[6 + n] = s_vid + 80u;
    s_vid_entry = n;
    arg[1] = s_vid;
    arg[2] = s_vid + 24u;
    arg[3] = n + 1;
}

static uint32_t td_video_text(uint32_t id)
{
    return !s_vid ? 0 : id == TD_TEXT_VIDEO ? s_vid + 48u : id == 0x00007E19u ? s_vid + 128u
         : id == 0x00007E1Au ? s_vid + 140u : 0;
}

/* A on a row. 1: the game's own controller page is wanted. */
static int td_page_accept(void)
{
    int row = s_vid_row, i;

    if (s_vid_open == PAGE_VID && row == VID_RESET)
        td_vid_reset();
    else if (s_vid_open == PAGE_CTL && row == CTL_KEYS) {
        s_page_row[PAGE_KEYS] = 0;
        td_vid_show(PAGE_KEYS);
    } else if (s_vid_open == PAGE_CTL && row == CTL_PAD)
        return 1;
    else if (s_vid_open == PAGE_CTL && row == CTL_RESET) {
        for (i = 0; i < TDC_COUNT; i++)
            tdc_set(i, tdc_default(i));
    } else if (s_vid_open == PAGE_KEYS && row == TDK_COUNT)
        tdc_keys_reset();
    else if (s_vid_open == PAGE_KEYS) {
        s_key_row = row;
        s_key_capture = 1;
        tdc_any_key();                 /* what is down now does not count   */
    } else if (!td_page_step(row, 1, 0) && !(s_vid_open == PAGE_VID && (row == VID_BRIGHT || row == VID_GAMMA)))
        while (td_page_step(row, -1, 0))               /* past the last: the first */
            ;
    return 0;
}

/* The mouse on our pages: the row under it is the selected one; a click on
 * an arrow steps, elsewhere on the row it is A. */
static int td_page_mouse(void)
{
    int i, rows = td_page_rows(), hit = -1;

    if (s_mouse.wheel)
        td_page_step(s_vid_row, s_mouse.wheel > 0 ? 1 : -1, 0);
    if (!s_mouse.inside || (!s_mouse.moved && !s_mouse.left) || s_mouse.x < 0.09f || s_mouse.x > 0.95f)
        return 0;
    for (i = 0; i < rows; i++)
        if (s_mouse.y >= td_page_y(i) - 0.023f && s_mouse.y < td_page_y(i) + 0.022f)
            hit = i;
    if (hit < 0)
        return 0;
    s_vid_row = hit;
    if (!s_mouse.left)
        return 0;
    if (s_mouse.x > 0.52f && s_mouse.x < 0.57f)
        td_page_step(hit, -1, 0);
    else if (s_mouse.x > 0.87f && s_mouse.x < 0.93f)
        td_page_step(hit, 1, 0);
    else
        return td_page_accept();
    return 0;
}

void sub_000214D0(void)
{
    uint32_t anim = *td_mem32(TD_WHEEL_ANIM);
    int rows = td_page_rows(), pad_page = 0;

    if (s_vid_unsaved && --s_vid_unsaved == 0) {
        s_vid_unsaved = 1;             /* stays due until it is written     */
        td_vid_save();
    }
    if (tdc_unsaved() && (!s_vid_open || s_ui_frame % 45 == 0))
        tdc_save();
    if (!s_vid_open) {
        uint32_t sel = *td_mem32(TD_WHEEL_SEL);

        if (s_vid && *td_mem32(TD_OPT_LEAVING) == 0 && anim != 0 && anim != 2
            && *td_mem32(TD_WHEEL_IDS) == s_vid && (sel == s_vid_entry || sel == 0)
            && td_press(TD_PAD_ACCEPT)) {
            s_page_row[PAGE_VID] = s_page_row[PAGE_CTL] = 0;
            td_vid_show(sel ? PAGE_VID : PAGE_CTL);
        } else {
            sub_000214D0_gen();
            return;
        }
    } else if (s_key_capture) {
        /* Waiting for a key; then until it is up, so it does nothing else. */
        int key = tdc_any_key();

        if (key && s_key_row >= 0)
            tdc_bind(s_key_row, key);
        if (key || s_mouse.left || s_mouse.right) {
            s_key_row = -1;
            s_key_capture = 0;
        }
    } else if (td_press(0x82000u)) {
        if (s_vid_unsaved)
            td_vid_save();
        if (tdc_unsaved())
            tdc_save();
        td_vid_show(s_vid_open == PAGE_KEYS ? PAGE_CTL : PAGE_NONE);
    } else if (td_press(0x111u))
        s_vid_row = (s_vid_row + rows - 1) % rows;
    else if (td_press(0x222u))
        s_vid_row = (s_vid_row + 1) % rows;
    else if (td_press(0x444u))
        td_page_step(s_vid_row, -1, 0);
    else if (td_press(0x888u))
        td_page_step(s_vid_row, 1, 0);
    else if (td_press(TD_PAD_ACCEPT))
        pad_page = td_page_accept();
    else
        pad_page = td_page_mouse();
    if (s_vid_open)
        s_page_row[s_vid_open] = s_vid_row;
    if (pad_page) {
        /* The game's page is what its own first entry opens with A, so that
         * is what it is given: the entry's id back, and an A. */
        td_vid_show(PAGE_NONE);
        td_mem32(s_vid)[0] = s_vid_first;
        s_pass_accept = 1;
        sub_000214D0_gen();
        s_pass_accept = 0;
        return;
    }
    if (s_vid_open == PAGE_VID)
        td_vid_draw();
    else if (s_vid_open)
        td_page_draw();
    g_esp += 4;
}
#else
static void td_video_wheel(volatile uint32_t *arg) { (void)arg; }
static uint32_t td_video_text(uint32_t id) { (void)id; return 0; }
#endif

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
extern void sub_000B19B0_gen(void);
void sub_000B19B0(void)
{
    sub_000B19B0_gen();
    xbox_Nv2aPutPoke();
}
extern void sub_000B1A20_gen(void);
void sub_000B1A20(void)
{
    sub_000B1A20_gen();
    xbox_Nv2aPutPoke();
}

/* ── The cars' reflections ────────────────────────────────────────────────
 *
 * sub_00048430 draws the cube map the cars reflect, two of its six faces a
 * frame, so a reflection moved at 20 pictures a second. Three calls draw all
 * of it. It takes one argument and leaves its registers alone; the stack is
 * put back before each. TD_TEST_REFL=1: the console's way, to compare. */
extern void sub_00048430_gen(void);
void sub_00048430(void)
{
    static int calls;
    uint32_t esp = g_esp;
    int i;

    if (!calls)
        calls = getenv("TD_TEST_REFL") ? 1 : 3;
    for (i = 0; i < calls; i++) {
        g_esp = esp;
        sub_00048430_gen();
    }
}
