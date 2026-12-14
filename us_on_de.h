// us_on_de.h  (v3)
// Make an ANSI (US-printed) keyboard type exactly what is printed on its keys
// when the computer is set to the standard German (QWERTZ) layout:
//   - Windows / Linux / ChromeOS "German"   while USDE_WIN_LAYER is the default layer
//   - macOS "German" (Deutsch)              while USDE_MAC_LAYER is the default layer
// Nothing needs to be installed on the computer.
//
//   Umlaut key + A / O / U / S / E      ->  ä ö ü ß €   (with Shift: Ä Ö Ü)
//   Umlaut key + 0 / M / 2 / 3          ->  ° µ ² ³     (² ³ not on Mac)
//   Umlaut key + Shift + 3              ->  §
//   Umlaut key + Backspace              ->  translation off/on (back on at power-up)
//   Ctrl / Alt / Win / Cmd / Option held ->  number row sends plain digits, so
//                                           shortcuts like Ctrl+Shift+2 or
//                                           Cmd+Shift+4 reach the program unchanged
//
// The umlaut key is Right Alt on Windows and Right Cmd on Mac (the same
// physical key on Keychron boards). It is never sent to the computer.
//
// macOS: the Mac must treat this keyboard as type "ISO" (System Settings >
// Keyboard > Change Keyboard Type), because it now behaves like a German ISO
// keyboard. With "ANSI", ^ and < come out swapped.
//
// Usage in keymap.c:
//   #define USDE_WIN_LAYER WIN_BASE
//   #define USDE_MAC_LAYER MAC_BASE
//   #define USDE_MAC_UMLAUT_KEY KC_RCMMD   // Keychron's Right Cmd keycode
//   #include "us_on_de.h"
//   bool process_record_user(uint16_t keycode, keyrecord_t *record) {
//       if (!process_record_usde(keycode, record)) return false;
//       return true;
//   }
// and in the keymap's config.h:  #define TAP_CODE_DELAY 10

#pragma once
#include QMK_KEYBOARD_H

// Flag for dead keys: send the key, then Space, to get the plain character.
#define USDE_DEAD 0x8000

typedef struct {
    uint16_t in;                     // keycode the ANSI key produces
    uint16_t win_plain, win_shift;   // German (Windows/Linux) keystrokes for its two legends
    uint16_t mac_plain, mac_shift;   // German (macOS) keystrokes for its two legends
} usde_map_t;

// Keys whose legends differ between US and German. 1, 4, 5 and letters other
// than Y/Z are identical and pass through untouched.
// Windows German: AltGr = RALT(...).  Mac German: Option = LALT(...).
static const usde_map_t usde_base[] = {
    //  key       Windows plain               Windows shifted              Mac plain                    Mac shifted
    {KC_GRV,  S(KC_EQL) | USDE_DEAD,  RALT(KC_RBRC),              S(KC_EQL) | USDE_DEAD,  LALT(KC_N) | USDE_DEAD}, // ` ~
    {KC_2,    KC_2,                   RALT(KC_Q),                 KC_2,                   LALT(KC_L)},             // 2 @
    {KC_3,    KC_3,                   KC_NUHS,                    KC_3,                   KC_NUHS},                // 3 #
    {KC_6,    KC_6,                   KC_GRV | USDE_DEAD,         KC_6,                   KC_GRV | USDE_DEAD},     // 6 ^
    {KC_7,    KC_7,                   S(KC_6),                    KC_7,                   S(KC_6)},                // 7 &
    {KC_8,    KC_8,                   S(KC_RBRC),                 KC_8,                   S(KC_RBRC)},             // 8 *
    {KC_9,    KC_9,                   S(KC_8),                    KC_9,                   S(KC_8)},                // 9 (
    {KC_0,    KC_0,                   S(KC_9),                    KC_0,                   S(KC_9)},                // 0 )
    {KC_MINS, KC_SLSH,                S(KC_SLSH),                 KC_SLSH,                S(KC_SLSH)},             // - _
    {KC_EQL,  S(KC_0),                KC_RBRC,                    S(KC_0),                KC_RBRC},                // = +
    {KC_LBRC, RALT(KC_8),             RALT(KC_7),                 LALT(KC_5),             LALT(KC_8)},             // [ {
    {KC_RBRC, RALT(KC_9),             RALT(KC_0),                 LALT(KC_6),             LALT(KC_9)},             // ] }
    {KC_BSLS, RALT(KC_MINS),          RALT(KC_NUBS),              S(LALT(KC_7)),          LALT(KC_7)},             // \ |
    {KC_SCLN, S(KC_COMM),             S(KC_DOT),                  S(KC_COMM),             S(KC_DOT)},              // ; :
    {KC_QUOT, S(KC_NUHS),             S(KC_2),                    S(KC_NUHS),             S(KC_2)},                // ' "
    {KC_COMM, KC_COMM,                KC_NUBS,                    KC_COMM,                KC_NUBS},                // , <
    {KC_DOT,  KC_DOT,                 S(KC_NUBS),                 KC_DOT,                 S(KC_NUBS)},             // . >
    {KC_SLSH, S(KC_7),                S(KC_MINS),                 S(KC_7),                S(KC_MINS)},             // / ?
    {KC_Y,    KC_Z,                   S(KC_Z),                    KC_Z,                   S(KC_Z)},                // Y
    {KC_Z,    KC_Y,                   S(KC_Y),                    KC_Y,                   S(KC_Y)},                // Z
};

// While the umlaut key is held (EurKEY style).
static const usde_map_t usde_altgr[] = {
    {KC_A, KC_QUOT,     S(KC_QUOT),  KC_QUOT,     S(KC_QUOT)},  // ä Ä
    {KC_O, KC_SCLN,     S(KC_SCLN),  KC_SCLN,     S(KC_SCLN)},  // ö Ö
    {KC_U, KC_LBRC,     S(KC_LBRC),  KC_LBRC,     S(KC_LBRC)},  // ü Ü
    {KC_S, KC_MINS,     KC_MINS,     KC_MINS,     KC_MINS},     // ß ß
    {KC_E, RALT(KC_E),  RALT(KC_E),  LALT(KC_E),  LALT(KC_E)},  // € €
    {KC_0, S(KC_GRV),   S(KC_GRV),   S(KC_GRV),   S(KC_GRV)},   // ° °
    {KC_M, RALT(KC_M),  RALT(KC_M),  LALT(KC_M),  LALT(KC_M)},  // µ µ
    {KC_2, RALT(KC_2),  RALT(KC_2),  KC_NO,       KC_NO},       // ² ²  (no ² on Mac German)
    {KC_3, RALT(KC_3),  S(KC_3),     KC_NO,       S(KC_3)},     // ³ §  (no ³ on Mac German)
};

#define USDE_BASE_N  ARRAY_SIZE(usde_base)
#define USDE_ALTGR_N ARRAY_SIZE(usde_altgr)

enum { USDE_OFF, USDE_WIN, USDE_MAC };

static bool     usde_enabled    = true;
static uint16_t usde_uml_kc     = KC_NO;  // umlaut key currently held, if any
static bool     usde_uml_passed = false;  // that press went to the computer
static uint16_t usde_held_base[USDE_BASE_N];
static uint16_t usde_held_altgr[USDE_ALTGR_N];
static uint32_t usde_raw = 0;             // keys whose press went out untranslated

static uint8_t usde_os(void) {
    if (!usde_enabled) return USDE_OFF;
    uint8_t layer = get_highest_layer(default_layer_state);
#ifdef USDE_WIN_LAYER
    if (layer == USDE_WIN_LAYER) return USDE_WIN;
#endif
#ifdef USDE_MAC_LAYER
    if (layer == USDE_MAC_LAYER) return USDE_MAC;
#endif
    return USDE_OFF;
}

// Keychron Mac layers use their own keycode for Right Cmd (KC_RCMMD);
// define USDE_MAC_UMLAUT_KEY to it in keymap.c.
static bool usde_is_umlaut_key(uint16_t kc) {
#ifdef USDE_MAC_LAYER
    if (get_highest_layer(default_layer_state) == USDE_MAC_LAYER) {
#    ifdef USDE_MAC_UMLAUT_KEY
        if (kc == USDE_MAC_UMLAUT_KEY) return true;
#    endif
        return kc == KC_RGUI;
    }
#endif
    return kc == KC_RALT;
}

static void usde_press(const usde_map_t *m, uint8_t os, uint16_t *slot) {
    uint8_t  shift = get_mods() & MOD_MASK_SHIFT;
    uint16_t out   = (os == USDE_MAC) ? (shift ? m->mac_shift : m->mac_plain)
                                      : (shift ? m->win_shift : m->win_plain);

    if (out == KC_NO) return;  // character does not exist on this layout

    if (out & USDE_DEAD) {
        del_mods(shift);
        tap_code16(out & ~USDE_DEAD);
        tap_code(KC_SPC);
        add_mods(shift);
        send_keyboard_report();
        return;
    }

    uint8_t outmods = QK_MODS_GET_MODS(out);
    uint8_t base    = QK_MODS_GET_BASIC_KEYCODE(out);

    if ((outmods == 0 && !shift) || (outmods == MOD_LSFT && shift)) {
        // Needs exactly the Shift state the user is holding: hold the key
        // normally so auto-repeat works (------, ______, zzzz ...).
        register_code(base);
        *slot = base;
    } else {
        // Needs different modifiers (e.g. Shift+2 -> AltGr+Q): send it as a
        // tap with the user's Shift lifted, then put Shift back.
        del_mods(shift);
        tap_code16(out);
        add_mods(shift);
        send_keyboard_report();
    }
}

static void usde_release(uint16_t *slot) {
    if (*slot) {
        unregister_code(*slot);
        *slot = 0;
    }
}

static int8_t usde_find(const usde_map_t *t, uint8_t n, uint16_t kc) {
    for (uint8_t i = 0; i < n; i++) {
        if (t[i].in == kc) return i;
    }
    return -1;
}

bool process_record_usde(uint16_t keycode, keyrecord_t *record) {
    bool pressed = record->event.pressed;

    // Umlaut key (Right Alt on Windows, Right Cmd on Mac).
    if (pressed && usde_uml_kc == KC_NO && usde_is_umlaut_key(keycode)) {
        usde_uml_kc     = keycode;
        usde_uml_passed = (usde_os() == USDE_OFF);
        return usde_uml_passed;
    }
    if (!pressed && usde_uml_kc != KC_NO && keycode == usde_uml_kc) {
        usde_uml_kc = KC_NO;
        return usde_uml_passed;
    }
    bool uml = (usde_uml_kc != KC_NO);

    // Umlaut key + Backspace toggles translation.
    if (uml && keycode == KC_BSPC) {
        if (pressed) usde_enabled = !usde_enabled;
        return false;
    }

    int8_t b = usde_find(usde_base, USDE_BASE_N, keycode);
    int8_t a = usde_find(usde_altgr, USDE_ALTGR_N, keycode);
    if (b < 0 && a < 0) return true;  // not a key this file cares about

    // KC_3 is in both tables; the umlaut table uses the higher bits.
    uint32_t bits = ((b >= 0) ? (1UL << b) : 0) | ((a >= 0) ? (1UL << (USDE_BASE_N + a)) : 0);

    if (!pressed) {
        // Release exactly what the press did, whatever changed meanwhile.
        if (a >= 0 && usde_held_altgr[a]) { usde_release(&usde_held_altgr[a]); return false; }
        if (b >= 0 && usde_held_base[b])  { usde_release(&usde_held_base[b]);  return false; }
        if (usde_raw & bits) { usde_raw &= ~bits; return true; }
        return false;  // press was a tap that is already finished
    }

    uint8_t os = usde_os();
    if (os != USDE_OFF) {
        if (uml && a >= 0) {
            usde_press(&usde_altgr[a], os, &usde_held_altgr[a]);
            return false;
        }
        if (b >= 0) {
            // Shortcut mode: with Ctrl, Alt/Option or Win/Cmd held, the number
            // row sends plain digits, exactly like the laptop's own number row.
            bool digit    = keycode >= KC_1 && keycode <= KC_0;
            bool shortcut = get_mods() & (MOD_MASK_CTRL | MOD_MASK_ALT | MOD_MASK_GUI);
            if (!(digit && shortcut)) {
                usde_press(&usde_base[b], os, &usde_held_base[b]);
                return false;
            }
        }
    }

    usde_raw |= bits;  // send it untranslated
    return true;
}
