# SilverBullet Phantasia

A split keyboard with integrated palm rests and gasket mount, based on the SilverBullet Nocturne layout (22 keys per half) with an MTCH6102 touch pad on **each** half.

* Keyboard Maintainer: [swan_match](https://github.com/swanmatch/)
* Hardware Supported: SilverBullet Phantasia PCBs (RP2040)
* Hardware Availability: in development

Make example for this keyboard (after setting up your build environment):

    make silverbullet_phantasia:default

Flashing example for this keyboard:

    make silverbullet_phantasia:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: Hold down the top-left key (top-right key on the right half) and plug in the keyboard
* **Physical reset**: Double-tap the RUN (reset) pad, or short the BOOTSEL pad while plugging in
* **Keycode in layout**: Press `QK_BOOT` (Adjust layer, top-left key)

## Split

The half with USB connected to the host is the master (VBUS_DET on GP19). Handedness is read from GP25 (right: pulled up, left: pulled down), so both halves run the same firmware.

## Touch pads

Both pads are read on their own half and combined on the master (`POINTING_DEVICE_COMBINED`).

| Fingers | Motion | Result |
| --- | --- | --- |
| One | move | cursor (or scroll, per pad: `PH_LSCR` / `PH_RSCR`, or while `PH_DRAG` is held) |
| One | tap / hold | left click / right click |
| Two (one on each pad) | both move the same way | scroll |
| Two (one on each pad) | move apart / together | zoom in / out |

Zoom is sent as Ctrl + wheel, or as GUI + `=` / GUI + `-` when the host is detected as macOS / iOS. `PH_PNCH` cycles Auto → Ctrl + wheel → GUI keys.

Tuning values (`PHANTASIA_SCROLL_DIVISOR`, `PHANTASIA_PINCH_STEP`, `PHANTASIA_GESTURE_THRESHOLD`, `PHANTASIA_GESTURE_COOLDOWN_MS`, `PHANTASIA_SCROLL_INVERT`) can be overridden in `config.h`.

## RGB Matrix

31 LEDs per half: 22 under the keys (flag `LED_FLAG_KEYLIGHT`) and 9 in the palm rest (flag `LED_FLAG_UNDERGLOW`).

* Key LEDs use the regular RGB Matrix effect (`RM_*` keycodes). `PH_KTOG` turns them on/off.
* Palm rest LEDs have their own mode: Follow (same as keys), Solid, Breathing, Rainbow, Touch (lights while the pad on that half is touched). `PH_RTOG` on/off, `PH_RMOD` next mode (Shift: previous), `PH_RHUI` / `PH_RHUD` hue, `PH_RVAI` / `PH_RVAD` brightness.
* `RM_TOGG` turns all LEDs off.

Brightness is capped at 48/255 so that 62 LEDs stay within the USB budget.
