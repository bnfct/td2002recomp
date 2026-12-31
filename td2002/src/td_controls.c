/* See td_controls.h. */
#include "td_controls.h"
#include "recomp_env.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "enhance_cfg.h"
#include "enhance_input.h"
#include "enhance_menu.h"
#include "host_pad.h"
#include "input_names.h"
#include "keyboard.h"
#include "mouse.h"
#include "nv2a_backend_common.h"
#include "nv2a_host_image.h"
#include "nv2a_overlay.h"
#include "nv2a_tex_pack.h"
#include "pointer.h"
#include "usb/usb_gamepad.h"
#include "xinput_xbox.h"
#include "td_icons.h"

/* ── the keys ─────────────────────────────────────────────────────────── */

const char *const tdc_action_name[TDK_COUNT] = {
    "ACCELERATE", "BRAKE/REVERSE", "STEER LEFT", "STEER RIGHT", "GEAR UP", "GEAR DOWN",
    "HANDBRAKE", "CHANGE CAM", "REVERSE CAM", "HEADLIGHTS", "HORN", "PAUSE",
};
static const char *const k_key_cfg[TDK_COUNT] = {
    "controls.accelerate", "controls.brake", "controls.steer_left", "controls.steer_right",
    "controls.gear_up", "controls.gear_down", "controls.handbrake", "controls.change_cam",
    "controls.reverse_cam", "controls.headlights", "controls.horn", "controls.pause",
};
/* The PC version's manual, page 5. */
static const uint8_t k_key_def[TDK_COUNT] = {
    XBOX_VK_UP, XBOX_VK_DOWN, XBOX_VK_LEFT, XBOX_VK_RIGHT, 'V', 'C',
    XBOX_VK_SPACE, 'Q', 'A', 'Z', 'X', XBOX_VK_ESCAPE,
};
static int s_key[TDK_COUNT];
static int s_unsaved;
static void icons_again(void);

int tdc_vk(int code)
{
    return code > 0 && xbox_FramebufferKeyDown(code) && !enhance_menu_is_open();
}

int tdc_down(int a) { return tdc_vk(s_key[a]); }
int tdc_bound(int a) { return s_key[a]; }

void tdc_key_text(int code, char *b, int n)
{
    static const struct { int code; const char *text; } k[] = {
        { XBOX_VK_UP, "UP ARROW" }, { XBOX_VK_DOWN, "DOWN ARROW" }, { XBOX_VK_LEFT, "LEFT ARROW" },
        { XBOX_VK_RIGHT, "RIGHT ARROW" }, { XBOX_VK_SPACE, "SPACEBAR" }, { XBOX_VK_ESCAPE, "ESC" },
        { XBOX_VK_LSHIFT, "LEFT SHIFT" }, { XBOX_VK_RSHIFT, "RIGHT SHIFT" },
        { XBOX_VK_LCONTROL, "LEFT CTRL" }, { XBOX_VK_RCONTROL, "RIGHT CTRL" },
        { XBOX_VK_LMENU, "LEFT ALT" }, { XBOX_VK_RMENU, "RIGHT ALT" }, { 0, NULL },
    };
    const char *s = NULL;
    int i;

    for (i = 0; k[i].text; i++)
        if (k[i].code == code)
            s = k[i].text;
    if (!s && code)
        s = xbox_InputCodeName(code, 0);
    snprintf(b, (size_t)n, "%s", s ? s : "NOT SET");
    for (; *b; b++)
        *b = (char)toupper((unsigned char)*b);
}

void tdc_bind(int a, int code)
{
    int i;

    for (i = 0; i < TDK_COUNT; i++)
        if (i != a && s_key[i] == code)
            s_key[i] = s_key[a];
    s_key[a] = code;
    s_unsaved = 1;
    icons_again();
}

void tdc_keys_reset(void)
{
    int i;

    for (i = 0; i < TDK_COUNT; i++)
        s_key[i] = k_key_def[i];
    s_unsaved = 1;
    icons_again();
}

/* The side's own Shift, Ctrl and Alt come before the either-side code, which
 * goes down with them. F keys are the host's (F3, F10, F11). */
int tdc_any_key(void)
{
    static uint8_t was[256];
    int c, got = 0;

    for (c = 255; c > XBOX_VK_XBUTTON2; c--) {
        int down;

        if ((c >= XBOX_VK_SHIFT && c <= XBOX_VK_MENU) || (c >= XBOX_VK_F1 && c <= XBOX_VK_F12))
            continue;
        down = xbox_FramebufferKeyDown(c) != 0;
        if (down && !was[c] && !got && xbox_InputCodeName(c, 0))
            got = c;
        was[c] = (uint8_t)down;
    }
    return got;
}

/* ── the settings ─────────────────────────────────────────────────────── */

#define CHOICES 12
#define DEAD_CFG { "0", "5", "10", "15", "20", "25", "30", "35", "40", "45", "50" }
#define DEAD_TEXT { "0%", "5%", "10%", "15%", "20%", "25%", "30%", "35%", "40%", "45%", "50%" }
struct setting { const char *key; const char *cfg[CHOICES]; const char *text[CHOICES]; int def, number; };
static const struct setting k_set[TDC_COUNT] = {
    /* "controls.icons" up to 1.11.0, which had no automatic choice */
    { "controls.button_icons",
      { "auto", "xbox_classic", "xbox", "playstation", "nintendo", "steam_deck", "steam_controller" },
      { "AUTOMATIC", "XBOX CLASSIC", "XBOX", "PLAYSTATION", "NINTENDO", "STEAM DECK", "STEAM CONTROLLER" },
      TD_ICONS_AUTO },
    { "controls.keyboard_player", { "shared", "own" },
      { "SAME AS CONTROLLER 1", "A PLAYER OF ITS OWN" }, 0 },
    { "controls.keyboard_steering", { "smooth", "direct" }, { "SMOOTH", "DIRECT" }, 0 },
    { "controls.mouse", { "on", "off" }, { "ON", "OFF" }, 0 },
    { "controls.vibration", { "on", "no_triggers", "off" },
      { "ON", "WITHOUT TRIGGERS", "OFF" }, 0 },
    { "input.pad_deadzone_left", DEAD_CFG, DEAD_TEXT, 0, 1 },
    { "input.pad_deadzone_right", DEAD_CFG, DEAD_TEXT, 0, 1 },
    /* a PlayStation pad's light bar; the order of k_light */
    { "controls.light_bar",
      { "off", "orange", "red", "yellow", "green", "cyan", "blue", "purple", "pink", "white" },
      { "OFF", "ORANGE", "RED", "YELLOW", "GREEN", "CYAN", "BLUE", "PURPLE", "PINK", "WHITE" }, 1 },
    { "controls.light_bar_brightness", { "10", "25", "50", "75", "100" },
      { "10%", "25%", "50%", "75%", "100%" }, 4, 1 },
    { "controls.light_bar_police", { "on", "off" }, { "ON", "OFF" }, 0 },
};
/* As the light bar shows them: its green is much stronger than a screen's. */
static const uint32_t k_light[] = { 0x000000, 0xFF4600, 0xFF0000, 0xFFA000, 0x00FF00, 0x00FFC0,
                                    0x0000FF, 0x7000FF, 0xFF0070, 0xFFFFFF };
static int s_set[TDC_COUNT];
static int s_icon_slot = -1, s_dead_changed;
static volatile int s_icon_drawn;       /* a button picture has been asked for */

/* Every texture goes up again: only where one of these was ever drawn, the
 * race need not stop for it. */
static void icons_again(void)
{
    if (s_icon_drawn)
        nv2a_tex_pack_bump_gen();
}

int tdc_get(int s) { return s_set[s]; }
int tdc_default(int s) { return k_set[s].def; }
const char *tdc_choice_name(int s, int v) { return k_set[s].text[v]; }

int tdc_choices(int s)
{
    int n = 0;

    while (n < CHOICES && k_set[s].cfg[n])
        n++;
    return n;
}

static uint32_t light_level(uint32_t rgb)
{
    static const uint8_t percent[] = { 10, 25, 50, 75, 100 };
    uint32_t p = percent[s_set[TDC_LIGHT_LEVEL]];

    return (rgb >> 16) * p / 100 << 16 | (rgb >> 8 & 0xFF) * p / 100 << 8 | (rgb & 0xFF) * p / 100;
}

void tdc_police_lights(uint32_t port)
{
    if (s_set[TDC_LIGHT] && s_set[TDC_POLICE] == 0)
        xbox_InputLightFlash(port, light_level(0xFF0000), light_level(0x0000FF), 200);
}

static void apply(int s)
{
    if (s == TDC_ICONS) {
        icons_again();
    } else if (s == TDC_KEY_PLAYER) {
        xbox_InputKeyboardOwnPort(s_set[s]);
    } else if (s == TDC_VIBRATE) {
        xbox_InputRumbleEnable(s_set[s] != 2);
        xbox_InputTriggersEnable(s_set[s] == 0);
    } else if (s == TDC_LIGHT || s == TDC_LIGHT_LEVEL) {
        xbox_InputLightBase(light_level(k_light[s_set[TDC_LIGHT]]));
    }
}

void tdc_set(int s, int v)
{
    s_set[s] = v;
    s_unsaved = 1;
    s_dead_changed |= s == TDC_DEAD_L || s == TDC_DEAD_R;
    apply(s);
}

int tdc_unsaved(void) { return s_unsaved; }

int tdc_save(void)
{
    const char *keys[TDK_COUNT + TDC_COUNT], *vals[TDK_COUNT + TDC_COUNT];
    char text[TDK_COUNT + TDC_COUNT][40], err[160] = "";
    const char *path = enhance_cfg_user_path();
    int i, n = 0;

    if (path && !nv2a_overlay_menu_trylock())
        return 0;
    for (i = 0; i < TDK_COUNT; i++, n++) {
        const char *name = s_key[i] ? xbox_InputCodeName(s_key[i], 0) : NULL;

        keys[n] = k_key_cfg[i];
        /* a literal string: the \ key's name needs no escape */
        snprintf(text[n], sizeof text[n], name && name[0] == '\'' ? "\"%s\"" : "'%s'",
                 name ? name : "none");
        vals[n] = text[n];
    }
    for (i = 0; i < TDC_COUNT; i++, n++) {
        keys[n] = k_set[i].key;
        snprintf(text[n], sizeof text[n], k_set[i].number ? "%s" : "\"%s\"", k_set[i].cfg[s_set[i]]);
        vals[n] = text[n];
    }
    if (path) {
        if (enhance_cfg_patch(path, keys, vals, (size_t)n, err, sizeof err) != 0)
            fprintf(stderr, "[CONTROLS] not saved: %s\n", err);
        nv2a_overlay_menu_unlock();
        if (s_dead_changed)
            enhance_input_reload();     /* the pad's dead zones are read there */
        s_dead_changed = 0;
    }
    s_unsaved = 0;
    return 1;
}

int tdc_key_port(void) { return 0; }

/* ── the button pictures ──────────────────────────────────────────────── */

/* The game's own pictures, by the hash of their texels. The _f, _i and _s ones
 * (French or German, Italian, Spanish letters) come after the English. */
static const struct { uint64_t hash; uint8_t icon, slot; } k_icon[] = {
#define NO 0xFF
    { 0x3CFA3F4177E1D5F5ull, TD_ICON_A, NO },      { 0x93A19861BBFBC90Dull, TD_ICON_B, NO },
    { 0x53A1349FD4026F71ull, TD_ICON_X, NO },      { 0x7D38CEC47998D306ull, TD_ICON_Y, NO },
    { 0x3879F7585C8C389Aull, TD_ICON_BLACK, NO },  { 0xAD3A52F64CFF1067ull, TD_ICON_WHITE, NO },
    { 0xFDAD4D3ABEAB9FB4ull, TD_ICON_LT, NO },     { 0x31B778BF13EF4FB7ull, TD_ICON_RT, NO },
    { 0x4C81D37F79A0B184ull, TD_ICON_L3, NO },     { 0x7983BBC90C1277B9ull, TD_ICON_R3, NO },
    { 0xFFB82CD9BA936CE8ull, TD_ICON_START, NO },
    { 0xC8AF41DBDC57CAB8ull, TD_ICON_B, NO },      /* the race's own copy    */
    { 0xD81019E7FF1BBA5Aull, TD_ICON_LU, NO },     { 0xA6946CBCF7754FC8ull, TD_ICON_LD, NO },
    { 0x575D0ED694DCE61Full, TD_ICON_RL, NO },     { 0x94E5F2161A6BB647ull, TD_ICON_RR, NO },
    { 0x8AB8E45EA0CC7F21ull, TD_ICON_DU, NO },     { 0x2DB6C7B2CDC52630ull, TD_ICON_DD, NO },
    { 0xC85768719552B4A5ull, TD_ICON_LU, 0 },      { 0x0873E82287F7879Bull, TD_ICON_LD, 1 },
    { 0x76ABC1CAAB79B36Full, TD_ICON_RL, 2 },      { 0x4E760D65C6A77F1Cull, TD_ICON_RR, 3 },
    { 0xF7FEC267AC6897C7ull, TD_ICON_L3, 4 },      { 0x7690CED89AAF8134ull, TD_ICON_R3, 5 },
    { 0x8DAA4D95343BD4FBull, TD_ICON_LT, 6 },      { 0xEF2B8834BCD94FA9ull, TD_ICON_RT, 7 },
    { 0xF82CC7ABF1AC1672ull, TD_ICON_LU, 8 },      { 0x7BAE8213AC98EF0Bull, TD_ICON_LD, 9 },
    { 0x3BFABCA3DBAD731Full, TD_ICON_L3, 10 },     { 0x5941F6BDDFF2EFE7ull, TD_ICON_LT, 11 },
    { 0xC594F17D40411678ull, TD_ICON_LU, 12 },     { 0xB31DE0CB9FAE2046ull, TD_ICON_LD, 13 },
    { 0x5617FEC05320F4AFull, TD_ICON_L3, 14 },     { 0x43872FD1A629D868ull, TD_ICON_LT, 15 },
};
const uint8_t tdc_key_slot_name[TDS_COUNT] = { 108, 109, 110, 111, 112, 113, 114, 115,
                                               116, 117, 118, 119, 120, 121, 122, 123 };
static int s_slots = 1, s_race;
static volatile int s_pad_icons = -1;   /* the set of the controller in use, -1: none yet */

/* A controller's own set, by what it is. */
static int pad_icons(int slot)
{
    uint32_t ids = xbox_InputPadIds((DWORD)slot);

    switch (xbox_InputPadFamily((DWORD)slot)) {
    case XBOX_PAD_FAMILY_PLAYSTATION:
        return TD_ICONS_PS;
    case XBOX_PAD_FAMILY_NINTENDO:
    case XBOX_PAD_FAMILY_GAMECUBE:
        return TD_ICONS_NINTENDO;
    case XBOX_PAD_FAMILY_STEAM:         /* the first Steam Controller (11xx) has a pad for a
                                         * right stick; the new one is laid out as the Deck */
        return ids >> 16 == 0x28DE && (ids & 0xFF00) == 0x1100 ? TD_ICONS_STEAM : TD_ICONS_DECK;
    default:
        return TD_ICONS_XBOX;
    }
}

static int icon_set(void)
{
    int i;

    if (s_set[TDC_ICONS] != TD_ICONS_AUTO)
        return s_set[TDC_ICONS];
    for (i = 0; i < 4 && s_pad_icons < 0; i++)  /* none used yet: the first one there */
        if (xbox_InputIsConnected((DWORD)(i + s_set[TDC_KEY_PLAYER])))
            s_pad_icons = pad_icons(i);
    return s_pad_icons < 0 ? TD_ICONS_XBOX : s_pad_icons;
}

/* The game's A is the button that says A. SDL and the toolkit go by the place
 * instead, where a Nintendo pad has other letters. */
static void pad_letters(int slot, struct XBOX_GAMEPAD *g)
{
    int f = slot < 0 ? XBOX_PAD_FAMILY_XBOX : xbox_InputPadFamily((DWORD)slot);
    BYTE *b = g->bAnalogButtons, south = b[0], east = b[1], west = b[2], north = b[3];

    if (f == XBOX_PAD_FAMILY_NINTENDO) {
        b[0] = east;
        b[1] = south;
        b[2] = north;
        b[3] = west;
    } else if (f == XBOX_PAD_FAMILY_GAMECUBE) {
        b[1] = west;
        b[2] = east;
    }
}

/* A key's picture; "any key" for one there is no picture of. */
static const uint32_t *key_icon(int code)
{
    return code > 1 && code < 256 && k_key_icons[code] ? k_key_icons[code] : k_key_icons[0];
}

static const uint32_t *slot_icon(int slot)
{
    if (slot == TDS_STEER)
        return s_key[TDK_LEFT] == XBOX_VK_LEFT && s_key[TDK_RIGHT] == XBOX_VK_RIGHT ? k_key_icons[1]
             : key_icon(s_key[TDK_LEFT]);
    return key_icon(slot == TDS_X ? 'X' : slot == TDS_Y ? 'Y' : slot == TDS_ENTER ? XBOX_VK_RETURN
                  : slot == TDS_ESC ? XBOX_VK_ESCAPE : slot == TDS_PGUP ? XBOX_VK_PRIOR
                  : slot == TDS_PGDN ? XBOX_VK_NEXT : s_key[slot]);
}

static int icon_image(const uint8_t *mem, const struct nv2a_stage *t, uint64_t hash,
                      unsigned scale, struct nv2a_host_image *out, void *user)
{
    static uint32_t px[128 * 64];
    const uint32_t *r = NULL;
    int i, count = (int)(sizeof k_icon / sizeof k_icon[0]), x = 0, w;
    uint32_t n = 0, k;

    (void)mem; (void)scale; (void)user;
    for (i = 0; i < count && k_icon[i].hash != hash; i++)
        ;
    if (i == count) {
        static int log = -1;

        if (log < 0)
            log = getenv("TD_ICON_LOG") != NULL;
        if (log && t->width <= 64 && t->height <= 64)   /* to find a picture's hash */
            fprintf(stderr, "[ICON] %016llX %ux%u\n", (unsigned long long)hash, t->width, t->height);
        return 0;
    }
    s_icon_drawn = 1;
    w = 64;
    if (s_race && tdc_keys_used())
        r = k_icon[i].icon == TD_ICON_A ? key_icon(XBOX_VK_RETURN)
          : k_icon[i].icon == TD_ICON_B ? key_icon(XBOX_VK_ESCAPE)
          : k_icon[i].icon == TD_ICON_START ? key_icon(s_key[TDK_PAUSE]) : NULL;
    if (!r && s_slots && k_icon[i].slot != NO)
        r = slot_icon(k_icon[i].slot);
    else if (!r && icon_set() != TD_ICONS_CLASSIC) {
        r = k_icon_sets[icon_set() - TD_ICONS_XBOX][k_icon[i].icon];
        if (t->width > t->height) {     /* drawn twice as wide as tall: in its middle */
            w = 128;
            x = 32;
        }
    }
    if (!r)
        return 0;
    memset(px, 0, sizeof px);
    for (; n < 64 * 64; r += 2)
        for (k = r[0]; k; k--, n++)
            px[(n / 64) * (uint32_t)w + (uint32_t)x + n % 64] = r[1];
    out->width = (uint32_t)w;
    out->height = 64;
    out->texels = px;
    return 1;
#undef NO
}

void tdc_key_slots(int on)
{
    if (s_slots != on) {
        s_slots = on;
        icons_again();
    }
}

void tdc_race_icons(void) { s_race = 1; }

/* ── the device in use ────────────────────────────────────────────────────
 *
 * Handed on through the environment: the menus and the race are two processes,
 * and each starts the other. */
#define DEVICE_ENV "TD_LAST_DEVICE"
static volatile int s_keys_used = -1;

static void device_used(int keys)
{
    if (s_keys_used == keys)
        return;
    s_keys_used = keys;
#ifdef _WIN32
    _putenv_s(DEVICE_ENV, keys ? "keys" : "pad");
#else
    setenv(DEVICE_ENV, keys ? "keys" : "pad", 1);
#endif
    if (s_race)
        icons_again();
}

int tdc_keys_used(void)
{
    if (s_keys_used < 0) {
        const char *v = getenv(DEVICE_ENV);
        int i, pad = v && !strcmp(v, "pad");

        for (i = 0; i < 4 && !v && !pad; i++)
            pad = xbox_InputIsConnected((DWORD)i);
        s_keys_used = !pad;
    }
    return s_keys_used;
}

void tdc_pad_used(int port)
{
    int slot = port - s_set[TDC_KEY_PLAYER], set;   /* the keyboard may be player 1 */

    if (slot >= 0 && s_pad_icons != (set = pad_icons(slot))) {
        s_pad_icons = set;
        icons_again();
    }
    device_used(0);
}

int tdc_device_frame(void)
{
    static int shown = -1;
    int c, was = shown;

    if (!enhance_menu_is_open())
        for (c = XBOX_VK_BACK; c < 256; c++)
            if (!(c >= XBOX_VK_F1 && c <= XBOX_VK_F12) && xbox_FramebufferKeyDown(c)) {
                device_used(1);
                break;
            }
    shown = tdc_keys_used();
    return shown != was;
}

int tdc_key_words(const char *s, const char *start, char *d, int room)
{
    static const struct { const char *from, *before, *after; } k[] = {
        { "Press START button", "Press ", "" }, { "Press START", "Press ", "" },
        { "PRESS START", "PRESS ", "" }, { "Press A ", "Press ENTER ", NULL },
        { " or B to ", " or ESC to ", NULL },
    };
    int n = 0, found = 0;
    size_t j;

    while (*s && n < room - 48) {
        for (j = 0; j < sizeof k / sizeof k[0] && strncmp(s, k[j].from, strlen(k[j].from)); j++)
            ;
        if (j < sizeof k / sizeof k[0]) {
            s += strlen(k[j].from);
            n += snprintf(d + n, (size_t)(room - n), "%s%s", k[j].before, k[j].after ? start : "");
            found = 1;
        } else
            d[n++] = *s++;
    }
    d[n] = 0;
    return found;
}

/* A stick at rest may be off its middle, and a trigger not quite up. */
static void pad_look(int port, const struct XBOX_GAMEPAD *g)
{
    int i, used = g->wButtons != 0;

    for (i = 0; i < 8; i++)
        used |= g->bAnalogButtons[i] > 64;
    used |= abs(g->sThumbLX) > 16000 || abs(g->sThumbLY) > 16000 || abs(g->sThumbRX) > 16000
         || abs(g->sThumbRY) > 16000;
    if (used)
        tdc_pad_used(port);
}

/* ── the mouse ────────────────────────────────────────────────────────── */

void tdc_mouse_take(struct tdc_mouse *m, int in_menu)
{
    static uint32_t seq, placed;
    static int px, py, idle = 1000;
    struct xbox_pointer p;
    int r[4], x, y;

    memset(m, 0, sizeof *m);
    m->x = m->y = -1.0f;
    if (enhance_menu_is_open())
        return;                         /* the pointer is F10's            */
    if (s_set[TDC_MOUSE]) {
        xbox_InputMouseCursorHide(0);
        return;
    }
    xbox_InputPointerTake(&p);
    if (p.seq != seq) {
        seq = p.seq;
        /* placed: the window moved or changed size under a resting mouse. */
        if ((p.x != px || p.y != py) && p.placed == placed) {
            m->moved = 1;
            if (abs(p.x - px) + abs(p.y - py) > 2)      /* not a bump of the desk */
                device_used(1);
        }
        placed = p.placed;
        px = p.x;
        py = p.y;
    }
    m->left = (p.pressed & XBOX_POINTER_LEFT) != 0;
    m->right = (p.pressed & XBOX_POINTER_RIGHT) != 0;
    m->wheel = p.wheel;
    if (m->left || m->right || m->wheel)
        device_used(1);
    if (m->moved || m->left || m->right || m->wheel)
        idle = 0;
    else if (idle < 1000)
        idle++;
    /* Out of sight while driving, and after a rest of four seconds. */
    xbox_InputMouseCursorHide(idle > (in_menu ? 240 : 60));
    if (!p.seq || !nv2a_overlay_picture(r) || r[3] <= 0)
        return;
    x = m->left ? p.press[0].x : p.x;
    y = m->left ? p.press[0].y : p.y;
    nv2a_overlay_to_output(&x, &y);
    {
        float w = (float)r[3] * 4.0f / 3.0f;

        if (w > (float)r[2])
            w = (float)r[2];
        m->x = ((float)(x - r[0]) + 0.5f - ((float)r[2] - w) * 0.5f) / w;
        m->y = ((float)(y - r[1]) + 0.5f) / (float)r[3];
        m->inside = 1;
    }
}

int tdc_trace(void)
{
    static int on = -1;

    if (on < 0)
        on = getenv("TD_TRACE_UI") != NULL;
    return on;
}

/* ── start ────────────────────────────────────────────────────────────── */

/* ── The controllers the game sees ────────────────────────────────────────
 *
 * Without a source the emulated console has one controller plugged in, always,
 * and two players could never be chosen. With this one the first stays (it is
 * the keyboard's too) and the others come and go with the real ones. */
static int td_pad_state(int pad, struct XBOX_GAMEPAD *out)
{
    XBOX_INPUT_STATE st;

    memset(&st, 0, sizeof st);
    if (xbox_InputGetState((DWORD)pad, &st) != 0)
        return 0;
    *out = st.Gamepad;
    pad_letters(pad - s_set[TDC_KEY_PLAYER], out);
    if (tdc_trace()) {
        static BYTE was[4][8];

        if (pad < 4 && memcmp(was[pad], out->bAnalogButtons, 8)) {
            const BYTE *b = memcpy(was[pad], out->bAnalogButtons, 8);

            fprintf(stderr, "[PAD] %d A %d B %d X %d Y %d black %d white %d LT %d RT %d\n", pad,
                    b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]);
        }
    }
    pad_look(pad, out);
    return 1;
}

static uint32_t td_pads_present(void)
{
    uint32_t m = 1;
    int i;

    for (i = 1; i < 4; i++)
        if (xbox_InputIsConnected((DWORD)i))
            m |= 1u << i;
    return m;
}

void tdc_start(void)
{
    static const UsbPadSource pads = { td_pad_state, td_pads_present, NULL };
    int i, code, mouse;

    usb_gamepad_set_source(&pads);

    for (i = 0; i < TDK_COUNT; i++) {
        const char *v = enhance_cfg_string(k_key_cfg[i], NULL);

        s_key[i] = k_key_def[i];
        if (v && !strcmp(v, "none"))
            s_key[i] = 0;
        else if (v && xbox_InputNameToCode(v, &code, &mouse) && !mouse)
            s_key[i] = code;
        else if (v)
            fprintf(stderr, "[CONTROLS] %s: no key is named '%s'\n", k_key_cfg[i], v);
    }
    for (i = 0; i < TDC_COUNT; i++) {
        char number[16];
        const char *v;
        int c;

        if (k_set[i].number) {          /* to the nearest the page offers   */
            snprintf(number, sizeof number, "%lld", (enhance_cfg_int(k_set[i].key, 0) + 2) / 5 * 5);
            v = number;
        } else
            v = enhance_cfg_string(k_set[i].key, k_set[i].cfg[k_set[i].def]);

        s_set[i] = k_set[i].def;
        for (c = 0; c < CHOICES && k_set[i].cfg[c]; c++)
            if (!strcmp(v, k_set[i].cfg[c]))
                s_set[i] = c;
    }
    s_icon_slot = nv2a_host_image_slot(icon_image, NULL);
    nv2a_host_image_want(s_icon_slot, 1);
    for (i = 0; i < TDC_COUNT; i++)
        apply(i);
    s_unsaved = 0;
}
