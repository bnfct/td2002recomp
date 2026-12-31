/* The PC controls both programs (the menus and the race) share: the keyboard
 * laid out as in the 2002 PC version, the button pictures and the mouse.
 * td_controls.c is compiled into each; the settings are [controls] in
 * config.toml, changed on the CONTROLS page (recomp_manual.c). */
#ifndef TD_CONTROLS_H
#define TD_CONTROLS_H

#include <stdint.h>

enum {                                  /* what a key can be bound to       */
    TDK_ACCEL, TDK_BRAKE, TDK_LEFT, TDK_RIGHT, TDK_GEARUP, TDK_GEARDOWN,
    TDK_HANDBRAKE, TDK_CAM, TDK_REVCAM, TDK_LIGHTS, TDK_HORN, TDK_PAUSE,
    TDK_COUNT
};

enum { TDC_ICONS, TDC_KEY_PLAYER, TDC_STEER, TDC_MOUSE, TDC_VIBRATE, TDC_DEAD_L, TDC_DEAD_R,
       TDC_LIGHT, TDC_LIGHT_LEVEL, TDC_POLICE, TDC_COUNT };
/* AUTO goes by the controller in use; the others are in the order of td_icons.h. */
enum { TD_ICONS_AUTO, TD_ICONS_CLASSIC, TD_ICONS_XBOX, TD_ICONS_PS, TD_ICONS_NINTENDO, TD_ICONS_DECK,
       TD_ICONS_STEAM };

/* The order of a set in td_icons.h. */
enum { TD_ICON_A, TD_ICON_B, TD_ICON_X, TD_ICON_Y, TD_ICON_BLACK, TD_ICON_WHITE,
       TD_ICON_LT, TD_ICON_RT, TD_ICON_L3, TD_ICON_R3, TD_ICON_START,
       TD_ICON_LU, TD_ICON_LD, TD_ICON_RL, TD_ICON_RR, TD_ICON_DU, TD_ICON_DD, TD_ICON_COUNT };

void tdc_start(void);                   /* after the config is read, before
                                         * any thread                       */

/* Once a frame while the police lights are on: the light bar flashes, if it may. */
void tdc_police_lights(uint32_t port);
int  tdc_default(int s);

extern const char *const tdc_action_name[TDK_COUNT];
int  tdc_down(int action);
int  tdc_bound(int action);             /* its key code, 0 for none         */
void tdc_key_text(int code, char *b, int n);
/* Binds a key; an action that had it gets this one's old key. */
void tdc_bind(int action, int code);
void tdc_keys_reset(void);
int  tdc_any_key(void);                 /* a key just gone down, or 0       */
int  tdc_vk(int code);                  /* held now                         */

int  tdc_get(int setting);
void tdc_set(int setting, int value);
int  tdc_choices(int setting);
const char *tdc_choice_name(int setting, int value);
int  tdc_unsaved(void);
int  tdc_save(void);                    /* 0 when it has to be tried again  */

/* The player's device: the keyboard or mouse, or a controller, whichever was
 * used last. The frame call looks and returns 1 when it has changed. */
int  tdc_keys_used(void);
void tdc_pad_used(int port);
int  tdc_device_frame(void);

/* A key's picture takes the place of one of sixteen game pictures, drawn only by
 * the controller page and only in French, Italian and Spanish: slot n's is
 * number tdc_key_slot_name[n]. So both kinds can be on one screen, and the
 * buttons' own pictures stay the controller's. tdc_key_slots(0) gives the
 * sixteen back, for that page while a controller is used. */
enum { TDS_ACTION = 0 /* + TDK_*, but the steering */, TDS_STEER = TDK_LEFT, TDS_ENTER = TDK_COUNT,
       TDS_ESC, TDS_PGUP, TDS_PGDN, TDS_X = TDK_RIGHT, TDS_Y = TDK_PAUSE, TDS_COUNT = TDS_PGDN + 1 };
extern const uint8_t tdc_key_slot_name[TDS_COUNT];     /* index, table 0x13CB98 */
void tdc_key_slots(int on);
/* The race's own A, B and START: no slots there, the pictures change. */
void tdc_race_icons(void);

/* The keys' names for the buttons' in an English text; 0 when it has none. */
int  tdc_key_words(const char *text, const char *start, char *out, int room);

int  tdc_key_port(void);                /* the pad port the keys speak for  */

/* The mouse, in the 4:3 picture's own 0..1; outside it x is < 0 or > 1. */
struct tdc_mouse {
    float x, y;
    int moved, left, right, wheel;      /* since the last take              */
    int inside;                         /* there is a place to speak of     */
};
void tdc_mouse_take(struct tdc_mouse *m, int in_menu);

int tdc_trace(void);                    /* TD_TRACE_UI: log what is drawn   */

#endif
