# DASBOB Vial firmware

Miryoku (QWERTY) for the 36-key DASBOB split keyboard, editable live in Vial.

| I want to... | Go to |
|---|---|
| Move a key or change a setting right now | [Remap in Vial](#remap-in-vial) (no flashing) |
| Change the built-in defaults, OLED or buzzer | [Change the firmware](#change-the-firmware) |
| Build and flash | [Build](#build) and [Flash](#flash) |
| Undo everything | [Restore the original firmware](#restore-the-original-firmware) |
| Understand the code | [How it works](#how-it-works) |
| Fix a problem | [Troubleshooting](#troubleshooting) |

## The hardware

- Two halves, each with an RP2040 Pro Micro (16 MB flash), 18 keys and an OLED.
- Every key has its own pin, so there are no diodes or row/column scanning.
- USB always goes into the **left** half. The right half sends its key presses over a one-wire serial link.
- Both halves run the **same** firmware file.

> **Always unplug USB before connecting or disconnecting the cable between the halves.** Doing it live can damage the controllers.

## Remap in Vial

1. Plug in the left half and open <https://vial.rocks> in Chrome.
2. Click a key, then pick its replacement. It takes effect immediately and is stored on the keyboard.
3. If Vial asks to unlock, hold **Q + P** until it finishes.
4. Save a copy with **File > Save current layout**. Do this before every flash.

Vial can also change tap dances, combos, key overrides, macros, and timing such as the tap-hold delay (under QMK Settings).

On a new Linux machine, allow access to the keyboard first, then replug it:

    sudo cp udev/59-vial.rules /etc/udev/rules.d/
    sudo udevadm control --reload && sudo udevadm trigger

### Vial or firmware?

The firmware holds the *defaults*. Vial edits a *copy* of them stored on the keyboard, and that copy is what you type on.

**Every new build resets that copy to the defaults.** Vial gives each build a random ID, and the keyboard resets when the ID changes. After flashing a new build, load your saved layout in Vial. To make a remap permanent, put it in `keymap.c` too.

## The layout

Hold a thumb key to reach a layer; tap it for the normal key.

| Thumb key (left to right) | Tap | Hold |
|---|---|---|
| Left 1 | Esc | Media |
| Left 2 | Space | Nav |
| Left 3 | Tab | Mouse |
| Right 1 | Enter | Sym |
| Right 2 | Backspace | Num |
| Right 3 | Delete | Fun |

- **Home row, held:** A/S/D/F are Super/Alt/Ctrl/Shift, mirrored on J/K/L/' as Shift/Ctrl/Alt/Super.
- **X and `.` held:** AltGr. **Z and `/` held:** the Button layer (clipboard and mouse buttons).
- **Auto Shift:** holding a number or symbol types its shifted version. Letters are excluded.
- **Caps Word:** the H position on Nav. With Shift it is Caps Lock.
- **Layer locks:** on the thumb-key layers, some top- and bottom-row keys on the thumb's own side switch the default layer when double-tapped. To get back, double-tap Base: R position on Nav/Mouse/Media, U position on Num/Sym/Fun.

### Keymap drawings

These are the firmware defaults from `keymap.c`. Changes made in Vial don't show up here.

- `(held)` is the thumb key you hold to reach the layer. An empty box does nothing.
- `*Name` needs a **double tap**: it locks that layer as the default. `*Boot` enters the bootloader.
- `Ms` moves the mouse pointer and `Whl` scrolls. `CapsWd` is Caps Word.

#### Base: top line is tap, bottom line is hold

The Extra layer is identical to this one.

```text
+------+------+------+------+------+     +------+------+------+------+------+
|  Q   |  W   |  E   |  R   |  T   |     |  Y   |  U   |  I   |  O   |  P   |
|      |      |      |      |      |     |      |      |      |      |      |
+------+------+------+------+------+     +------+------+------+------+------+
|  A   |  S   |  D   |  F   |  G   |     |  H   |  J   |  K   |  L   |  '   |
|Super | Alt  | Ctrl |Shift |      |     |      |Shift | Ctrl | Alt  |Super |
+------+------+------+------+------+     +------+------+------+------+------+
|  Z   |  X   |  C   |  V   |  B   |     |  N   |  M   |  ,   |  .   |  /   |
|Button|AltGr |      |      |      |     |      |      |      |AltGr |Button|
+------+------+------+------+------+     +------+------+------+------+------+
              | Esc  |Space | Tab  |     |Enter | Bksp | Del  |
              |Media | Nav  |Mouse |     | Sym  | Num  | Fun  |
              +------+------+------+     +------+------+------+
```

#### Nav: hold Space

```text
+------+------+------+------+------+     +------+------+------+------+------+
|*Boot | *Tap |*Extra|*Base |      |     | Redo |Paste | Copy | Cut  | Undo |
+------+------+------+------+------+     +------+------+------+------+------+
|Super | Alt  | Ctrl |Shift |      |     |CapsWd| Left | Down |  Up  |Right |
+------+------+------+------+------+     +------+------+------+------+------+
|      |AltGr | *Num | *Nav |      |     | Ins  | Home | PgDn | PgUp | End  |
+------+------+------+------+------+     +------+------+------+------+------+
              |      |(held)|      |     |Enter | Bksp | Del  |
              +------+------+------+     +------+------+------+
```

#### Mouse: hold Tab

```text
+------+------+------+------+------+     +------+------+------+------+------+
|*Boot | *Tap |*Extra|*Base |      |     | Redo |Paste | Copy | Cut  | Undo |
+------+------+------+------+------+     +------+------+------+------+------+
|Super | Alt  | Ctrl |Shift |      |     |      |Ms Lt |Ms Dn |Ms Up |Ms Rt |
+------+------+------+------+------+     +------+------+------+------+------+
|      |AltGr | *Sym |*Mouse|      |     |      |Whl Lt|Whl Dn|Whl Up|Whl Rt|
+------+------+------+------+------+     +------+------+------+------+------+
              |      |      |(held)|     |RClick|LClick|MClick|
              +------+------+------+     +------+------+------+
```

#### Media: hold Esc

```text
+------+------+------+------+------+     +------+------+------+------+------+
|*Boot | *Tap |*Extra|*Base |      |     |      |      |      |      |      |
+------+------+------+------+------+     +------+------+------+------+------+
|Super | Alt  | Ctrl |Shift |      |     |      | Prev | Vol- | Vol+ | Next |
+------+------+------+------+------+     +------+------+------+------+------+
|      |AltGr | *Fun |*Media|      |     |      |      |      |      |      |
+------+------+------+------+------+     +------+------+------+------+------+
              |(held)|      |      |     | Stop | Play | Mute |
              +------+------+------+     +------+------+------+
```

#### Num: hold Backspace

```text
+------+------+------+------+------+     +------+------+------+------+------+
|  [   |  7   |  8   |  9   |  ]   |     |      |*Base |*Extra| *Tap |*Boot |
+------+------+------+------+------+     +------+------+------+------+------+
|  ;   |  4   |  5   |  6   |  =   |     |      |Shift | Ctrl | Alt  |Super |
+------+------+------+------+------+     +------+------+------+------+------+
|  `   |  1   |  2   |  3   |  \   |     |      | *Num | *Nav |AltGr |      |
+------+------+------+------+------+     +------+------+------+------+------+
              |  .   |  0   |  -   |     |      |(held)|      |
              +------+------+------+     +------+------+------+
```

#### Sym: hold Enter

```text
+------+------+------+------+------+     +------+------+------+------+------+
|  {   |  &   |  *   |  (   |  }   |     |      |*Base |*Extra| *Tap |*Boot |
+------+------+------+------+------+     +------+------+------+------+------+
|  :   |  $   |  %   |  ^   |  +   |     |      |Shift | Ctrl | Alt  |Super |
+------+------+------+------+------+     +------+------+------+------+------+
|  ~   |  !   |  @   |  #   |  |   |     |      | *Sym |*Mouse|AltGr |      |
+------+------+------+------+------+     +------+------+------+------+------+
              |  (   |  )   |  _   |     |(held)|      |      |
              +------+------+------+     +------+------+------+
```

#### Fun: hold Delete

```text
+------+------+------+------+------+     +------+------+------+------+------+
| F12  |  F7  |  F8  |  F9  |PrtSc |     |      |*Base |*Extra| *Tap |*Boot |
+------+------+------+------+------+     +------+------+------+------+------+
| F11  |  F4  |  F5  |  F6  |ScrLk |     |      |Shift | Ctrl | Alt  |Super |
+------+------+------+------+------+     +------+------+------+------+------+
| F10  |  F1  |  F2  |  F3  |Pause |     |      | *Fun |*Media|AltGr |      |
+------+------+------+------+------+     +------+------+------+------+------+
              | Menu |Space | Tab  |     |      |      |(held)|
              +------+------+------+     +------+------+------+
```

#### Button: hold Z or /

```text
+------+------+------+------+------+     +------+------+------+------+------+
| Undo | Cut  | Copy |Paste | Redo |     | Redo |Paste | Copy | Cut  | Undo |
+------+------+------+------+------+     +------+------+------+------+------+
|Super | Alt  | Ctrl |Shift |      |     |      |Shift | Ctrl | Alt  |Super |
+------+------+------+------+------+     +------+------+------+------+------+
| Undo | Cut  | Copy |Paste | Redo |     | Redo |Paste | Copy | Cut  | Undo |
+------+------+------+------+------+     +------+------+------+------+------+
              |MClick|LClick|RClick|     |RClick|LClick|MClick|
              +------+------+------+     +------+------+------+
```

#### Tap: only when locked

Plain keys with no hold actions, for games and the like. It is in **Colemak-DH** order, not QWERTY (the Miryoku default). It also has no key for leaving it: unplug USB and plug it back in to return to Base.

```text
+------+------+------+------+------+     +------+------+------+------+------+
|  Q   |  W   |  F   |  P   |  B   |     |  J   |  L   |  U   |  Y   |  '   |
+------+------+------+------+------+     +------+------+------+------+------+
|  A   |  R   |  S   |  T   |  G   |     |  M   |  N   |  E   |  I   |  O   |
+------+------+------+------+------+     +------+------+------+------+------+
|  Z   |  X   |  C   |  D   |  V   |     |  K   |  H   |  ,   |  .   |  /   |
+------+------+------+------+------+     +------+------+------+------+------+
              | Esc  |Space | Tab  |     |Enter | Bksp | Del  |
              +------+------+------+     +------+------+------+
```

## Change the firmware

1. Edit the file from the table below.
2. Run `./build.sh`.
3. Save your layout in Vial.
4. Flash **both** halves.
5. Load your layout in Vial again, if you want your remaps back.

| To change | Edit |
|---|---|
| Default keys on any layer | `keymaps[]` in `keymap.c` |
| Tap dances, Caps Lock override, Auto Shift, permissive hold | `seed_miryoku_defaults()` in `keymap.c` |
| OLED text | `render_status()` in `keymap.c` |
| OLED logo on the right half | `render_logo()` in `keymap.c` |
| Tap-hold delay, mouse speed, unlock keys | `keymaps/vial/config.h` |
| Startup tune, key clicks, buzzer pin | `keyboards/dasbob/config.h` |
| Key pins, or turning whole features on or off | `keyboards/dasbob/keyboard.json` |
| How the keyboard is drawn in Vial | `keymaps/vial/vial.json` |

Key names such as `KC_A` are listed in the [QMK keycode docs](https://docs.qmk.fm/keycodes).

### Example: put Escape on the Q position of Nav

In `keymap.c`, find `[U_NAV]` and change its first entry:

    TD(U_TD_BOOT),   ->   KC_ESC,

Each layer reads like the keyboard: three rows of ten keys, then six thumb keys.

### Example: add a layer

1. Add its name to `enum miryoku_layers`, just before `U_LAYER_COUNT`.
2. Add its keys to `keymaps[]`.
3. Add its display name to `layer_names[]`. Pad it to six characters so it overwrites the previous name.
4. Raise `DYNAMIC_KEYMAP_LAYER_COUNT` in `keymaps/vial/config.h`.
5. Put a key somewhere that reaches it, such as `MO(U_YOURLAYER)` or `LT(U_YOURLAYER, KC_X)`. `LT` only works for the first 16 layers.

The build stops with an error if the counts in steps 1 to 4 don't match.

## Build

    ./build.sh

Needs `git` and `podman`. The first run downloads several GB. The result is `build/dasbob_vial.uf2`. Building never touches the keyboard.

## Flash

You need `picotool` (`yay -S picotool-bin`) and another keyboard to type on. For **each half on its own**:

1. Unplug USB, then disconnect the cable between the halves.
2. Hold **BOOT** while plugging that half into USB, or plug it in and double-tap **RESET**.
3. Check that it is detected: `sudo picotool info`
4. Flash, verify and restart it:

       sudo picotool load -v -x build/dasbob_vial.uf2

5. Unplug it.

With USB still unplugged, reconnect the halves, then plug USB into the left half.

## Restore the original firmware

`backup/left.uf2` and `backup/right.uf2` are full copies of each controller from before Vial. Follow the flash steps, using that half's own file:

    sudo picotool load -v -x backup/left.uf2

These are the only copies of that build, and git ignores them, so keep another copy off this machine. To make a new backup in bootloader mode:

    sudo picotool save -a -v backup/left-new.uf2

## How it works

This repo holds only the DASBOB-specific files. The keyboard engine is [vial-qmk](https://github.com/vial-kb/vial-qmk), a version of QMK that adds live editing. `build.sh` combines the two.

    dasbob-vial/
    ├── build.sh                  builds the firmware
    ├── udev/59-vial.rules        lets your Linux user talk to the keyboard
    ├── keyboards/dasbob/         THE HARDWARE
    │   ├── keyboard.json           pins, split link, features, key positions
    │   ├── config.h                buzzer, and which half is the USB side
    │   ├── halconf.h, mcuconf.h    turn on RP2040 hardware (I2C, PWM); rarely touched
    │   └── keymaps/vial/         THE LAYOUT
    │       ├── keymap.c            layers, first-boot defaults, OLED
    │       ├── config.h            timing, layer count, Vial ID and unlock keys
    │       ├── rules.mk            turns Vial on
    │       └── vial.json           the picture Vial draws
    ├── build/                    finished firmware        (not in git)
    ├── backup/                   original firmware        (not in git)
    └── .build/                   downloaded Vial source   (not in git, safe to delete)

### What build.sh does

1. Downloads vial-qmk at the exact version in `VIAL_COMMIT`.
2. Copies `keyboards/dasbob` into it, replacing the previous copy. Edit the files here, never the ones in `.build/`.
3. Compiles `dasbob:vial` inside a container, so no compiler is needed on your machine.
4. Copies the result to `build/`.

### What happens when you press a key

1. The half you pressed sees a pin change. The right half passes it to the left over GP1.
2. The left half turns the pin into a matrix position, using the pin tables in `keyboard.json`. Rows 0-3 are the left half and rows 4-7 are the right.
3. It looks up that position on the active layer, in the copy that Vial edits.
4. QMK works out whether it was a tap or a hold, and sends the key over USB.

`vial.json` uses the same row,column positions, which is how Vial knows which key you clicked.

### How the defaults get onto the keyboard

Vial copies `keymaps[]` to the keyboard's storage by itself, but it starts with empty tap dances and overrides. Miryoku needs both, so `keymap.c` fills them in:

1. `via_init_kb()` notices that this is a new build and clears a marker.
2. `keyboard_post_init_user()` sees that the marker is missing and runs `seed_miryoku_defaults()`.
3. It writes the marker and calls `vial_init()`, so the new values work straight away.

On later starts the marker is there, so your Vial changes are left alone.

### Pins

| Pins | Used for |
|---|---|
| GP1 | Link between the halves |
| GP2, GP3 | OLED |
| GP5 | Buzzer |
| GP19 | Detecting USB power |
| The 18 in `keyboard.json` | Keys (the right half is mirrored) |

## Update Vial

Not needed unless you want a new feature or fix.

1. Copy the newest commit ID from the [vial-qmk `vial` branch](https://github.com/vial-kb/vial-qmk/commits/vial).
2. Paste it into `VIAL_COMMIT` in `build.sh` and run `./build.sh`.
3. If the build fails, put the old ID back. If it works, flash and test as usual.

The setting numbers in `seed_miryoku_defaults()` (3, 22 and 25) come from `quantum/qmk_settings.c` in vial-qmk. Check they still mean the same thing after an update.

## Troubleshooting

| Problem | Try |
|---|---|
| Vial can't find the keyboard | Use Chrome, install the udev rule, replug |
| My remaps disappeared | You flashed a new build. Load your saved layout in Vial |
| One half is dead | With USB unplugged, reseat the cable. Then check both halves have the same build |
| Letters are wrong everywhere | Another default layer is locked. Double-tap Base (see [The layout](#the-layout)) |
| Accidental modifiers while typing | Raise the tapping term in Vial's QMK Settings |
| `picotool` finds no device | That half isn't in bootloader mode. Repeat the BOOT step |
| Everything is broken | BOOT still works. Flash again or restore the backup |

**Holding Q (left half) or P (right half) while plugging in** wipes that half's saved settings and enters the bootloader. On the left half, that includes your remaps.

## How we got here (December 2026)

1. **Traced the old firmware.** It came from the fork [xkawi/miryoku_qmk_dasbob](https://github.com/xkawi/miryoku_qmk_dasbob), probably built with its GitHub "Build Inputs" workflow in August 2025.
2. **Chose Vial.** DASBOB wasn't in official QMK or Vial, but a community Vial port had a usable `vial.json`.
3. **Ported Miryoku.** Its code clashes with Vial over tap dances and overrides, so the layers were written out in full in `keymap.c`.
4. **Backed up both halves.** The old layout, read from the backup, matched the new one except for six RGB and Bluetooth keys on Media. Those are blank because the board has neither.
5. **Flashed and tested both halves.**

## Credits

- Hardware and original firmware: [GroooveBob](https://github.com/GroooveBob/DASBOB-qmk)
- Layout: [Miryoku](https://github.com/manna-harbour/miryoku) by Manna Harbour
- DASBOB port of Miryoku: [beekeeb](https://github.com/beekeeb/miryoku_qmk_dasbob)
- `vial.json`: [scrambletools](https://github.com/scrambletools/vial-qmk-dasbob) and [beekeeb](https://github.com/beekeeb/vial-qmk-dasbob)

## Licence

GPL-2.0-or-later, the same as QMK and Vial. See [LICENSE](LICENSE).

You may use, change and share this project. If you share it, or firmware built from it, you must offer the source under the same terms. Copyright in the parts listed under [Credits](#credits) stays with their authors.
