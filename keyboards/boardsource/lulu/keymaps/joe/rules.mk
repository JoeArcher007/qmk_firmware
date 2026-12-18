# keyboards/boardsource/lulu/keymaps/joe/rules.mk

# This PCB is populated with a Boardsource Blok (RP2040) drop-in controller
# instead of a Pro Micro/Elite-C, so convert the avr (Pro-Micro-footprint)
# pin definitions over to the Blok's actual GPIOs.
# Build: qmk compile -kb boardsource/lulu/avr -km joe
CONVERT_TO = blok

# VIA v3 support (usevia.app)
VIA_ENABLE = yes

# RGB is non-functional on this unit — disable to save flash space
RGBLIGHT_ENABLE = no
RGB_MATRIX_ENABLE = no

# Encoder map support (used in keymap.c)
ENCODER_MAP_ENABLE = yes

# Required for media/volume keys (KC_MPLY, KC_MNXT, KC_MPRV, KC_VOLU/VOLD) to
# actually send a HID report — without this they compile but do nothing
EXTRAKEY_ENABLE = yes

# OLED displays
OLED_ENABLE = yes
SRC += oled.c

# WPM counter (used in oled.c)
WPM_ENABLE = yes
