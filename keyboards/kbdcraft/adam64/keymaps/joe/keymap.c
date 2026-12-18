// Copyright 2023 KBDCraft
// Copyright 2023 Adophoxia <andyao1528@gmail.com>
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Joe's Adam64 keymap (VIA-enabled)
// Build: qmk compile -kb kbdcraft/adam64 -km joe
// Flash: hold the top-left key while plugging in (or press the reset button
//        on the back), then: qmk flash -kb kbdcraft/adam64 -km joe
//
// ──────────────────────────────────────────────
// Cheat sheet
// ──────────────────────────────────────────────
//   Caps key ........... Esc          (Shift + Caps  or  Fn + Caps = Caps Lock)
//   Top-left key ....... ` and ~      (Fn + it = Esc, as a backup)
//   Tap Right Alt ...... Menu key     (hold it = normal Right Alt)
//   Both Shifts ........ Caps Word    (CAPS_UNTIL_YOU_HIT_SPACE)
//
//   Hold Fn and the keys that do something light up:
//     Media    ↑ / ↓ = Volume up / down     ← / → = Prev / Next track
//              Space = Play / Pause         M     = Mute
//     Nav      H / J / K / L = Home / PgDn / PgUp / End   (vim directions)
//              Del = Insert   Backspace = Delete
//     F-keys   number row = F1–F12
//     Misc     P / [ / ] = PrtScr / ScrLk / Pause
//     Lights   Q = on/off   W = next effect   E/R hue   T/Y sat   U/I brightness

#include QMK_KEYBOARD_H

enum layers {
    _BASE,
    _FN,
};

#define FN      MO(_FN)
#define RALT_MN RALT_T(KC_APP)   // tap = Menu (right-click menu), hold = Right Alt
#define CAPS_LK S(KC_CAPS)       // Shift+CapsLock: toggles Caps Lock everywhere, including
                                 // GNOME with caps:escape_shifted_capslock (where a bare
                                 // CapsLock would be turned into Esc)

// ──────────────────────────────────────────────
// Keymaps
// ──────────────────────────────────────────────
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

// BASE — QWERTY. Grave on top-left, Esc on Caps.
[_BASE] = LAYOUT_64_ansi(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,
    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS,
    KC_ESC,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,          KC_ENT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,   KC_DEL,
    KC_LCTL, KC_LALT, KC_LGUI,                   KC_SPC,                             RALT_MN, FN,      KC_LEFT, KC_DOWN, KC_RGHT
),

// FN — F-keys, media on the arrows, vim-direction paging, lighting
[_FN] = LAYOUT_64_ansi(
    KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_DEL,
    _______, RM_TOGG, RM_NEXT, RM_HUEU, RM_HUED, RM_SATU, RM_SATD, RM_VALU, RM_VALD, _______, KC_PSCR, KC_SCRL, KC_PAUS, _______,
    CAPS_LK, _______, _______, _______, _______, _______, KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______, _______,          _______,
    _______, _______, _______, _______, _______, _______, _______, KC_MUTE, _______, _______, _______, _______, KC_VOLU, KC_INS,
    _______, _______, _______,                   KC_MPLY,                            _______, _______, KC_MPRV, KC_VOLD, KC_MNXT
),

};

// ──────────────────────────────────────────────
// Shift + Esc → Shift + Caps Lock
//
// Shift is deliberately kept held (suppressed_mods = 0), so this works both
// with GNOME's "caps:escape_shifted_capslock" option (which only treats
// Shift+CapsLock as Caps Lock) and on machines with no remap at all.
// Ctrl/Alt/GUI block it, so Ctrl+Shift+Esc (Windows Task Manager) still works.
// ──────────────────────────────────────────────
static const key_override_t shift_esc_caps = {
    .trigger           = KC_ESC,
    .trigger_mods      = MOD_MASK_SHIFT,
    .layers            = ~0,
    .negative_mod_mask = MOD_MASK_CAG,
    .suppressed_mods   = 0,
    .replacement       = KC_CAPS,
    .options           = ko_options_default,
};

const key_override_t *key_overrides[] = {
    &shift_esc_caps,
};

// ──────────────────────────────────────────────
// Lighting indicators
//   • Caps key glows white while Caps Lock (or Caps Word) is on.
//   • Holding Fn darkens the board and lights only the keys that do
//     something on Fn: media = magenta, lighting = cyan, everything else = white.
//     This reads the live keymap, so it stays correct after VIA edits.
// Indicators only show while RGB is on (Fn + Q).
// ──────────────────────────────────────────────
#define CAPS_KEY_ROW 2
#define CAPS_KEY_COL 0

static void set_led_hsv(uint8_t led, hsv_t hsv) {
    uint8_t val = rgb_matrix_get_val();
    hsv.v       = val < 64 ? 64 : val; // follow the current brightness, but stay visible
    rgb_t rgb   = hsv_to_rgb(hsv);
    rgb_matrix_set_color(led, rgb.r, rgb.g, rgb.b);
}

static hsv_t fn_key_color(uint16_t keycode) {
    if (IS_CONSUMER_KEYCODE(keycode)) return (hsv_t){HSV_MAGENTA};
    if (IS_RGB_MATRIX_KEYCODE(keycode)) return (hsv_t){HSV_CYAN};
    return (hsv_t){HSV_WHITE};
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);

    if (layer > _BASE) {
        for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
            for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
                uint8_t led = g_led_config.matrix_co[row][col];
                if (led == NO_LED || led < led_min || led >= led_max) continue;

                uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
                if (kc > KC_TRNS) {
                    set_led_hsv(led, fn_key_color(kc));
                } else {
                    rgb_matrix_set_color(led, RGB_OFF);
                }
            }
        }
    }

    bool caps_on = host_keyboard_led_state().caps_lock;
#ifdef CAPS_WORD_ENABLE
    caps_on = caps_on || is_caps_word_on();
#endif
    if (caps_on) {
        uint8_t led = g_led_config.matrix_co[CAPS_KEY_ROW][CAPS_KEY_COL];
        if (led != NO_LED && led >= led_min && led < led_max) {
            set_led_hsv(led, (hsv_t){HSV_WHITE});
        }
    }

    return false;
}
