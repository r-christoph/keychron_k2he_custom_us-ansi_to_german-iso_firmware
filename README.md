# keychron_k2he_custom_us-ansi_to_german-iso - Custom Keychron K2 HE Firmware

> **⚠️ ARCHIVED / UNMAINTAINED - USE AT YOUR OWN RISK**
> 
> This firmware was entirely generated with Claude Opus 5.5 for personal use on a Keychron K2 HE. 
> * **NO SUPPORT:** I do not write keyboard firmware and will not fix bugs, answer questions, or review pull requests.
> * **NO LIABILITY:** Flashing custom firmware can brick your keyboard. Use this entirely at your own risk.

QMK firmware for the Keychron K2 HE (ANSI): every key types its printed US legend on computers set to German QWERTZ. Works on Windows, Linux and macOS with no software. Umlauts, ß, € § ° µ (plus ² ³ on Windows) via Right Alt/Cmd, inspired by EurKEY-style.

Built on top of Keychron's [QMK firmware fork](https://github.com/Keychron/qmk_firmware) (GPL-2.0).

# usde: US keyboard, German computer

Custom QMK firmware for the **Keychron K2 HE (ANSI)**. Every key types what is
printed on it, even when the computer is set to the standard **German (QWERTZ)**
keyboard layout. Umlauts and other German characters are typed with an
"umlaut key", similar to EurKEY.

Nothing is installed or changed on the computer. The keyboard translates every
keystroke itself, so it works on any computer set to German, including other
people's laptops.

> **Status:** builds cleanly against Keychron's QMK branch `2025q3`. The
> translation logic was tested in a host-side simulation. Not yet confirmed on
> real hardware for every key. Please report any key that types the wrong
> character.

---

## What it does

| Mac/Win switch | Computer layout | Result |
|---|---|---|
| **Win** | Windows / Linux / ChromeOS, German | Keys type their printed (US) legends |
| **Mac** | macOS, German ("Deutsch") | Keys type their printed (US) legends |

### Umlaut key

The **umlaut key** is the key right of the spacebar: Right Alt on Win, Right Cmd
on Mac. It is never sent to the computer.

| Umlaut key + | Windows | Mac |
|---|---|---|
| A / O / U | ä ö ü (with Shift: Ä Ö Ü) | same |
| S | ß | ß |
| E | € | € |
| 0 | ° | ° |
| M | µ | µ |
| 2 / 3 | ² / ³ | nothing (the Mac German layout has no ² ³) |
| Shift + 3 | § | § |
| Backspace | translation off/on | same |

### Other behaviour

- **Translation toggle:** Umlaut key + Backspace switches the translation off,
  for computers set to US. It is switched back on every time the keyboard
  starts up.
- **Shortcut mode:** while Ctrl, Alt/Option or Win/Cmd is held, the number row
  sends plain digits. Shortcuts like Ctrl+Shift+2 or Cmd+Shift+4 then reach the
  program unchanged.
- **Connections:** works the same over USB, Bluetooth and 2.4 GHz.
- **Keychron Launcher:** remapping in Launcher / VIA keeps working, because the
  translation acts on keycodes, not on key positions.

---

## How it works

1. A keyboard never sends characters, only key positions (USB HID keycodes).
   The computer's layout setting turns positions into characters.
2. On a computer set to German, the ANSI positions produce the wrong
   characters: `[` becomes `ü`, Shift+2 becomes `"`, Y and Z are swapped.
3. `process_record_usde()` runs before all other key handling. For every key
   whose legend differs between US and German, it looks up a table entry:

   ```c
   // key      Windows plain  Windows shifted  Mac plain   Mac shifted
   {KC_2,      KC_2,          RALT(KC_Q),      KC_2,       LALT(KC_L)},  // 2 @
   ```

   It then sends the keystroke a German computer needs for the printed
   character (here `@` = AltGr+Q on Windows, Option+L on Mac).
4. **Shift handling:** the firmware reads the Shift state to pick the plain or
   shifted legend. If the German keystroke needs different modifiers, the
   user's Shift is lifted, the keystroke is sent as a tap, and Shift is
   restored.
   - Example: Shift+2 → AltGr+Q.
   - Example: `=` → Shift+0.
5. **Auto-repeat:** keys that need the same Shift state the user holds are kept
   pressed, so auto-repeat works (`-----`, `_____`). Keys that need a modifier
   change are sent as single taps.
6. **Dead keys:** `` ` `` `^` and `~` (Mac) are dead keys on German layouts.
   They are sent followed by a Space, which produces the plain character.
7. **Mac/Win switch:** the switch sets the default layer (`MAC_BASE` /
   `WIN_BASE`). That decides which column of the table is used.
8. **Releases:** every key release undoes exactly what its press did, even if
   the switch, the toggle or the umlaut key changed in between. This prevents
   stuck keys.

Keys that are identical on both layouts (most letters, 1, 4, 5, F-keys, arrows,
Enter, …) pass through untouched.

---

## Files

| File | Purpose |
|---|---|
| `us_on_de.h` | All translation logic and both tables (Windows + Mac). Portable to other QMK boards. |
| `keymap.c` | Keychron's stock K2 HE keymap, plus the 4 lines that enable `us_on_de.h` |
| `config.h` | `TAP_CODE_DELAY 10`. Short pause inside generated taps so every OS catches AltGr / Option combos. |
| `rules.mk` | `VIA_ENABLE = yes`, so Keychron Launcher keeps working |

---

## Computer setup

**Windows / Linux:** nothing. Use the normal German layout.

> On Linux, the "German, no dead keys" variant types an extra space after
> `` ` `` and `^`.

**macOS:** set the keyboard type to **ISO** once. macOS swaps two keys (`^` and
`<`) depending on the keyboard type, and this firmware behaves like a German ISO
keyboard.

1. If the "Keyboard Setup Assistant" appears when you first connect, choose
   **ISO**.
2. Otherwise go to System Settings → Keyboard → Change Keyboard Type → ISO.
3. Test: Shift+6 must type `^`. If it types `<`, the type is wrong.
4. USB, Bluetooth and 2.4 GHz may count as separate keyboards. Repeat the setup
   for each if needed.

---

## Build

Requirements: the QMK toolchain (`arm-none-eabi-gcc`, `make`, `dfu-util`). The
easiest way to get it:

- **Windows:** QMK MSYS
- **macOS:** `brew install qmk/qmk/qmk`
- **Linux:** `python3 -m pip install qmk`

```sh
git clone --depth 1 -b 2025q3 https://github.com/Keychron/qmk_firmware.git keychron_qmk
cd keychron_qmk
git submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/printf

# copy this folder in as a keymap named "usde"
cp -r /path/to/usde keyboards/keychron/k2_he/ansi/keymaps/usde

make keychron/k2_he/ansi:usde
# or: qmk compile -kb keychron/k2_he/ansi -km usde
```

Output: `keychron_k2_he_ansi_usde.bin` in the repository folder.

---

## Flash

The K2 HE uses an STM32F401 with the STM32 DFU bootloader.

1. Optional: note your actuation, rapid trigger and lighting settings in
   Keychron Launcher. They may reset.
2. Open **QMK Toolbox** and load the `.bin`. Ignore the MCU box: it only applies
   to Atmel chips.
3. Set the keyboard to **cable mode**, unplug it, then plug it back in while
   holding **Esc** (or the reset button under the spacebar).
4. Wait for *"STM32 DFU device connected"*, then click **Flash**. Do not unplug
   while flashing.
5. Windows: if the device isn't detected, switch its driver to **WinUSB** (QMK
   Toolbox driver installer or Zadig).

Command-line alternative:

```sh
dfu-util -a 0 -d 0483:DF11 -s 0x08000000:leave -D keychron_k2_he_ansi_usde.bin
```

**Undo:** flash Keychron's official "K2 HE ANSI RGB" firmware the same way.

> **Warning:** do not accept firmware updates offered by Keychron Launcher.
> They overwrite this firmware with the stock version.

---

## Customise

All characters live in the two tables at the top of `us_on_de.h`:

| Table | What it holds |
|---|---|
| `usde_base[]` | Keys whose legends differ between US and German |
| `usde_altgr[]` | Characters on the umlaut key |

Each entry is `{key, Windows plain, Windows shifted, Mac plain, Mac shifted}`.

| Notation | Meaning |
|---|---|
| `RALT(kc)` | AltGr + key (Windows German) |
| `LALT(kc)` | Option + key (Mac German) |
| `S(kc)` | Shift + key |
| `\| USDE_DEAD` | Dead key, sent followed by Space |
| `KC_NO` | Character not available on that layout |

QMK's `quantum/keymap_extras/keymap_german.h` and `keymap_german_mac_iso.h` list
which German keystroke produces which character.

### Using it on another Keychron / QMK board

1. Copy `us_on_de.h` into the board's keymap folder.
2. In `keymap.c`, add:

   ```c
   #define USDE_WIN_LAYER WIN_BASE
   #define USDE_MAC_LAYER MAC_BASE
   #define USDE_MAC_UMLAUT_KEY KC_RCMMD   // Keychron's Right Cmd keycode
   #include "us_on_de.h"

   bool process_record_user(uint16_t keycode, keyrecord_t *record) {
       if (!process_record_usde(keycode, record)) return false;
       return true;
   }
   ```

3. Add `#define TAP_CODE_DELAY 10` to the keymap's `config.h`.

Leave out `USDE_MAC_LAYER` to translate only for Windows. Leave out both layer
defines to translate on every layer, with Windows tables.

---

## Known limitations

- **Ctrl/Cmd + symbol shortcuts** follow the German key positions. For example,
  `Strg+#` is Ctrl + Shift+3 on this keyboard. Letter shortcuts are unaffected.
- **Modifier taps:** keys that need a modifier change (e.g. `@`, `{`, `\`) send
  single taps and do not auto-repeat.
- **Right Alt / Right Cmd** are used as the umlaut key. Use the left ones for
  Alt and Cmd shortcuts.
- **Mac German** has no ² and ³.
- **macOS keyboard type** must be ISO (see Computer setup).
