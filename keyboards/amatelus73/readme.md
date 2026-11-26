# amatelus73

73-key keyboard with per-key RGB (74 WS2812 LEDs) and a duplex scanned matrix.

* Keyboard Maintainer: [swanmatch](https://github.com/swanmatch)
* Hardware Supported: Amatelus73 PCB with Pro Micro (ATmega32U4)
* Hardware Availability: https://royal-keyboard-works.square.site/product/amatelus73/2

Build variants:

* `amatelus73/base`  - standard build
* `amatelus73/audio` - with a buzzer on B5 (audio, clicky)
* `amatelus73/oled`  - with an SSD1306 OLED (I2C)

Make example for this keyboard (after setting up your build environment):

    make amatelus73/base:default
    make amatelus73/audio:default
    make amatelus73/oled:default

Flashing example for this keyboard:

    make amatelus73/base:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 2 ways:

* **Physical reset button**: Briefly short the RST and GND pins on the Pro Micro twice
* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available
