#include QMK_KEYBOARD_H

// // unused
// enum custom_keycodes {
//     KC_QWERTY = SAFE_RANGE,
//     KC_COLEMAK,
//     KC_PRVWD,
//     KC_NXTWD,
//     KC_LSTRT,
//     KC_LEND,
//     KC_DLINE

enum custom_keycodes {
    CLIP_COPY = SAFE_RANGE,
    CLIP_PASTE,
    CLIP_CUT,
};

// Left-hand clipboard combos (no thumb). Win/Linux mode sends Ctrl+Insert,
// Shift+Insert and Shift+Delete, which GUI apps accept and kitty can be mapped
// to, so the same keys work in terminals without a manual Shift.
const uint16_t PROGMEM combo_copy[]  = {KC_X, KC_C, COMBO_END};
const uint16_t PROGMEM combo_paste[] = {KC_C, LT(2, KC_V), COMBO_END};
const uint16_t PROGMEM combo_cut[]   = {KC_Z, KC_X, COMBO_END};
combo_t key_combos[] = {
    COMBO(combo_copy, CLIP_COPY),
    COMBO(combo_paste, CLIP_PASTE),
    COMBO(combo_cut, CLIP_CUT),
};

// Only allow combos after a short pause, so fast typing ("except") never fires them.
#define COMBO_IDLE_MS 250
static uint16_t last_key_press_time;

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    return timer_elapsed(last_key_press_time) > COMBO_IDLE_MS;
}

// Trial: hold left ring home key (LGUI_T(KC_S)) on its own, release it, then tap
// X, C or V within the window to cut, copy or paste (same output as the combos).
#define RING_CLIP_WINDOW_MS 500

static void send_clip(uint16_t clip) {
    bool mac = keymap_config.swap_lalt_lgui;
    if (clip == CLIP_COPY) {
        tap_code16(mac ? LGUI(KC_C) : LCTL(KC_INS));
    } else if (clip == CLIP_PASTE) {
        tap_code16(mac ? LGUI(KC_V) : LSFT(KC_INS));
    } else {
        tap_code16(mac ? LGUI(KC_X) : LSFT(KC_DEL));
    }
}

// Returns false if the event was consumed by the ring-finger clipboard trigger.
static bool process_ring_clip(uint16_t keycode, keyrecord_t *record) {
    static bool     ring_down;
    static bool     ring_interrupted;
    static bool     armed;
    static uint16_t armed_time;
    static uint16_t consumed_key;
    const uint16_t  ring = LGUI_T(KC_S);

    if (!record->event.pressed) {
        if (consumed_key && keycode == consumed_key) {
            consumed_key = 0;
            return false;
        }
        if (keycode == ring) {
            ring_down = false;
            if (record->tap.count == 0 && !ring_interrupted) {
                // Held alone: tap a dummy modifier while the hold mod is still
                // down so a lone Super/Alt release doesn't open a menu.
                tap_code(KC_RCTL);
                armed      = true;
                armed_time = timer_read();
            }
        }
        return true;
    }

    if (keycode == ring) {
        ring_down        = true;
        ring_interrupted = false;
        armed            = false;
        return true;
    }
    if (ring_down) {
        ring_interrupted = true;
        return true;
    }
    if (!armed) {
        return true;
    }

    armed = false;
    if (timer_elapsed(armed_time) > RING_CLIP_WINDOW_MS) {
        return true;
    }
    uint16_t clip = 0;
    if (keycode == KC_X) {
        clip = CLIP_CUT;
    } else if (keycode == KC_C) {
        clip = CLIP_COPY;
    } else if (keycode == LT(2, KC_V) && record->tap.count > 0) {
        clip = CLIP_PASTE;
    }
    if (!clip) {
        return true;
    }
    send_clip(clip);
    consumed_key = keycode;
    return false;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
	[0] = LAYOUT(KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_PGUP, KC_GRV, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_PGDN, KC_TAB, LALT_T(KC_A), LGUI_T(KC_S), LSFT_T(KC_D), LCTL_T(KC_F), LT(1,KC_G), LT(3,KC_H), RCTL_T(KC_J), RSFT_T(KC_K), LGUI_T(KC_L), LALT_T(KC_SCLN), KC_QUOT, KC_CAPS, KC_Z, KC_X, KC_C, LT(2,KC_V), KC_B, KC_MUTE, KC_CAPS, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, LSFT(KC_INS), AG_TOGG, TG(5), KC_F13, KC_SPC, KC_NO, KC_ENT, KC_BSPC, KC_DEL, TG(2), TG(4)),
	[1] = LAYOUT(KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_AMPR, KC_LCBR, KC_RCBR, KC_PIPE, KC_F12, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_COLN, KC_EQL, KC_PLUS, KC_MINS, KC_UNDS, KC_DLR, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_LBRC, KC_RBRC, KC_BSLS, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO),
	[2] = LAYOUT(KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_HOME, LGUI(KC_LEFT), KC_UP, LGUI(KC_RGHT), KC_END, KC_F12, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, LCTL(KC_LEFT), KC_LEFT, KC_DOWN, KC_RGHT, LCTL(KC_RGHT), KC_NO, KC_NO, KC_LALT, KC_LCTL, KC_LSFT, KC_TRNS, KC_NO, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO),
	[3] = LAYOUT(KC_NO, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_UNDS, LCTL(KC_Y), LCTL(KC_E), KC_DLR, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO),
	[4] = LAYOUT(KC_TRNS, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_F12, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_TRNS),
	[5] = LAYOUT(KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, AG_TOGG, KC_NO, RCS(KC_C), RCS(KC_V), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_CUT, KC_COPY, KC_PSTE, LSFT(KC_INS), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_NO, KC_NO)
};

#ifdef OLED_ENABLE

static void render_logo(void) {
    static const char PROGMEM qmk_logo[] = {
        0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8a,0x8b,0x8c,0x8d,0x8e,0x8f,0x90,0x91,0x92,0x93,0x94,
        0xa0,0xa1,0xa2,0xa3,0xa4,0xa5,0xa6,0xa7,0xa8,0xa9,0xaa,0xab,0xac,0xad,0xae,0xaf,0xb0,0xb1,0xb2,0xb3,0xb4,
        0xc0,0xc1,0xc2,0xc3,0xc4,0xc5,0xc6,0xc7,0xc8,0xc9,0xca,0xcb,0xcc,0xcd,0xce,0xcf,0xd0,0xd1,0xd2,0xd3,0xd4,0
    };

    oled_write_P(qmk_logo, false);
}

static void print_status_narrow(void) {
    // Print current mode
    oled_write_P(PSTR("\n\n"), false);
    oled_write_ln_P(PSTR("MODE"), false);
    oled_write_ln_P(PSTR(""), false);
    if (keymap_config.swap_lalt_lgui) {
        oled_write_ln_P(PSTR("MAC"), false);
    } else {
        oled_write_ln_P(PSTR("WIN"), false);
    }

    switch (get_highest_layer(default_layer_state)) {
        case 0:
            oled_write_ln_P(PSTR("Qwrt"), false);
            break;
        default:
            oled_write_P(PSTR("Undef"), false);
    }
    oled_write_P(PSTR("\n\n"), false);
    // Print current layer
    oled_write_ln_P(PSTR("LAYER"), false);
    switch (get_highest_layer(layer_state)) {
        case 0:
            oled_write_ln_P(PSTR("Base"), false);
            break;
        case 1:
            oled_write_ln_P(PSTR("Symb"), false);
            break;
        case 2:
            oled_write_ln_P(PSTR("Arrw"), false);
            break;
        case 3:
            oled_write_ln_P(PSTR("Brac"), false);
            break;
        case 4:
            oled_write_ln_P(PSTR("Fn"), false);
            break;
        case 5:
            oled_write_ln_P(PSTR("Copy"), false);
            break;
        default:
            oled_write_ln_P(PSTR("Undef"), false);
    }
    oled_write_P(PSTR("\n\n"), false);
    led_t led_usb_state = host_keyboard_led_state();
    oled_write_ln_P(PSTR("CPSLK"), led_usb_state.caps_lock);
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    if (is_keyboard_master()) {
        return OLED_ROTATION_270;
    }
    return rotation;
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        print_status_narrow();
    } else {
        render_logo();
    }
    return false;
}

#endif

// layer_state_t layer_state_set_user(layer_state_t state) {
//     return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
// }

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        last_key_press_time = timer_read();
    }

    if (!process_ring_clip(keycode, record)) {
        return false;
    }

    switch (keycode) {
        case CLIP_COPY:
        case CLIP_PASTE:
        case CLIP_CUT:
            if (record->event.pressed) {
                send_clip(keycode);
            }
            return false;
    }

    // In non-Mac mode, turn Alt+C/V into Ctrl+C/V (including Ctrl+Shift+C/V).
    // Keep per-key state so the matching release is consumed even if mode or
    // modifiers change while the key is held. LT(2, KC_V) holds are untouched;
    // QMK passes the original LT keycode here; only taps (tap.count > 0) are
    // treated as V. Both layer-hold edges pass through unchanged.
    static bool alt_c_consumed;
    static bool alt_v_consumed;
    bool v_tap = keycode == LT(2, KC_V) && record->tap.count > 0;
    bool is_c = keycode == KC_C;
    bool is_v = keycode == KC_V || v_tap;
    bool *consumed = is_c ? &alt_c_consumed : &alt_v_consumed;
    if (is_c || is_v) {
        if (!record->event.pressed && *consumed) {
            *consumed = false;
            return false;
        }
        if (record->event.pressed && !keymap_config.swap_lalt_lgui) {
            uint8_t mods = get_mods();
            uint8_t weak_mods = get_weak_mods();
            uint8_t oneshot_mods = get_oneshot_mods();
            uint8_t active_mods = mods | weak_mods | oneshot_mods;
            if ((active_mods & MOD_MASK_ALT) && !(active_mods & (MOD_MASK_CTRL | MOD_MASK_GUI))) {
                *consumed = true;
                set_mods(mods & ~MOD_MASK_ALT);
                set_weak_mods(weak_mods & ~MOD_MASK_ALT);
                set_oneshot_mods(oneshot_mods & ~MOD_MASK_ALT);
                tap_code16(LCTL(is_c ? KC_C : KC_V));
                set_mods(mods);
                set_weak_mods(weak_mods);
                set_oneshot_mods(oneshot_mods);
                send_keyboard_report();
                return false;
            }
        }
    }

    // switch (keycode) {
    //     case KC_QWERTY:
    //         if (record->event.pressed) {
    //             set_single_persistent_default_layer(_QWERTY);
    //         }
    //         return false;
    //     case KC_COLEMAK:
    //         if (record->event.pressed) {
    //             set_single_persistent_default_layer(_COLEMAK);
    //         }
    //         return false;
    //     case KC_PRVWD:
    //         if (record->event.pressed) {
    //             if (keymap_config.swap_lctl_lgui) {
    //                 register_mods(mod_config(MOD_LALT));
    //                 register_code(KC_LEFT);
    //             } else {
    //                 register_mods(mod_config(MOD_LCTL));
    //                 register_code(KC_LEFT);
    //             }
    //         } else {
    //             if (keymap_config.swap_lctl_lgui) {
    //                 unregister_mods(mod_config(MOD_LALT));
    //                 unregister_code(KC_LEFT);
    //             } else {
    //                 unregister_mods(mod_config(MOD_LCTL));
    //                 unregister_code(KC_LEFT);
    //             }
    //         }
    //         break;
    //     case KC_NXTWD:
    //          if (record->event.pressed) {
    //             if (keymap_config.swap_lctl_lgui) {
    //                 register_mods(mod_config(MOD_LALT));
    //                 register_code(KC_RIGHT);
    //             } else {
    //                 register_mods(mod_config(MOD_LCTL));
    //                 register_code(KC_RIGHT);
    //             }
    //         } else {
    //             if (keymap_config.swap_lctl_lgui) {
    //                 unregister_mods(mod_config(MOD_LALT));
    //                 unregister_code(KC_RIGHT);
    //             } else {
    //                 unregister_mods(mod_config(MOD_LCTL));
    //                 unregister_code(KC_RIGHT);
    //             }
    //         }
    //         break;
    //     case KC_LSTRT:
    //         if (record->event.pressed) {
    //             if (keymap_config.swap_lctl_lgui) {
    //                  //CMD-arrow on Mac, but we have CTL and GUI swapped
    //                 register_mods(mod_config(MOD_LCTL));
    //                 register_code(KC_LEFT);
    //             } else {
    //                 register_code(KC_HOME);
    //             }
    //         } else {
    //             if (keymap_config.swap_lctl_lgui) {
    //                 unregister_mods(mod_config(MOD_LCTL));
    //                 unregister_code(KC_LEFT);
    //             } else {
    //                 unregister_code(KC_HOME);
    //             }
    //         }
    //         break;
    //     case KC_LEND:
    //         if (record->event.pressed) {
    //             if (keymap_config.swap_lctl_lgui) {
    //                 //CMD-arrow on Mac, but we have CTL and GUI swapped
    //                 register_mods(mod_config(MOD_LCTL));
    //                 register_code(KC_RIGHT);
    //             } else {
    //                 register_code(KC_END);
    //             }
    //         } else {
    //             if (keymap_config.swap_lctl_lgui) {
    //                 unregister_mods(mod_config(MOD_LCTL));
    //                 unregister_code(KC_RIGHT);
    //             } else {
    //                 unregister_code(KC_END);
    //             }
    //         }
    //         break;
    //     case KC_DLINE:
    //         if (record->event.pressed) {
    //             register_mods(mod_config(MOD_LCTL));
    //             register_code(KC_BSPC);
    //         } else {
    //             unregister_mods(mod_config(MOD_LCTL));
    //             unregister_code(KC_BSPC);
    //         }
    //         break;
    //     case KC_COPY:
    //         if (record->event.pressed) {
    //             register_mods(mod_config(MOD_LCTL));
    //             register_code(KC_C);
    //         } else {
    //             unregister_mods(mod_config(MOD_LCTL));
    //             unregister_code(KC_C);
    //         }
    //         return false;
    //     case KC_PASTE:
    //         if (record->event.pressed) {
    //             register_mods(mod_config(MOD_LCTL));
    //             register_code(KC_V);
    //         } else {
    //             unregister_mods(mod_config(MOD_LCTL));
    //             unregister_code(KC_V);
    //         }
    //         return false;
    //     case KC_CUT:
    //         if (record->event.pressed) {
    //             register_mods(mod_config(MOD_LCTL));
    //             register_code(KC_X);
    //         } else {
    //             unregister_mods(mod_config(MOD_LCTL));
    //             unregister_code(KC_X);
    //         }
    //         return false;
    //         break;
    //     case KC_UNDO:
    //         if (record->event.pressed) {
    //             register_mods(mod_config(MOD_LCTL));
    //             register_code(KC_Z);
    //         } else {
    //             unregister_mods(mod_config(MOD_LCTL));
    //             unregister_code(KC_Z);
    //         }
    //         return false;
    // }
    return true;
}

#if defined(ENCODER_ENABLE) && defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
          // Mappings for 1st Encoder          // Mappings for 2nd Encoder
    [0] = { ENCODER_CCW_CW(KC_PGUP, KC_PGDN),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  }, // Mapping for Base layer
    [1] = { ENCODER_CCW_CW(KC_PGUP, KC_PGDN),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
    [2] = { ENCODER_CCW_CW(KC_PGUP, KC_PGDN),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
    [3] = { ENCODER_CCW_CW(KC_PGUP, KC_PGDN),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
    [4] = { ENCODER_CCW_CW(KC_PGUP, KC_PGDN),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
    [5] = { ENCODER_CCW_CW(KC_PGUP, KC_PGDN),  ENCODER_CCW_CW(KC_VOLU, KC_VOLD)  },
};
#endif // defined(ENCODER_ENABLE) && defined(ENCODER_MAP_ENABLE)
