# wl-kbd

`wl-kbd` is a Wayland keyboard layout tray indicator with a StatusNotifierItem
(SNI) icon and a small tray menu.

It tracks the active layout from Wayland/xkbcommon, shows either a flag icon or
a rendered two-letter icon, and can launch `wl-kbd-config` from the tray.

## Screenshot

![wl-kbd tray menu](screenshot/wl-kbd.png)

## Features

- tray indicator for Wayland sessions using SNI/dbusmenu
- two icon modes:
  - **FLAG**: themed flag icons from `wl-kbd-assets`; layouts without a flag
    there get the letter icon
  - **LETTERS**: rendered layout abbreviations such as `US`, `RU`
- light/dark theme for letter icons
- configurable letter icon size
- two-line tooltip:
  - configured layouts
  - detected layout-switch shortcut
- left click switches to the next layout (see "Left click" below)
- tray menu actions:
  - switch between flag and letter icons
  - switch letter icon theme
  - open `wl-kbd-config`
  - quit
- gettext/i18n support

## How it works

- layouts are read from the compositor's keymap; their codes (`us`, `ru`)
  are resolved through the xkeyboard-config registry (libxkbregistry)
- the effective current layout is tracked from Wayland keyboard events
- flag icons are loaded by name (`wl-kbd-layout-XX`)
- letter icons are rendered in memory and exported as ARGB pixmaps
- switching between FLAG and LETTERS restarts the process with `-f` / `-l`
  to avoid host-side tray cache issues

## Tooltip

The tray tooltip is shown as two lines:

```text
Layouts: us,ru
Switch shortcut: Alt+Shift
```

Shortcut detection is best-effort:

- `XKB_DEFAULT_OPTIONS` is read from `~/.config/wl-kbd/keyboard.env`
  (written by `wl-kbd-config`) first
- for `labwc`, then from `~/.config/labwc/environment`
- otherwise it falls back to compositor process environment or config heuristics
- when nothing reliable is found, it shows `unknown`

## Configuration

Configuration is stored in:

```text
~/.config/wl-kbd/indicator.ini
```

Supported keys:

```ini
[Indicator]
tray_style=FLAG
letter_theme=light
letter_icon_size=24
```

Notes:

- `tray_style` = `FLAG` or `LETTERS`
- `letter_theme` = `light` or `dark`
- `letter_icon_size` is clamped to `16..64`
- `activate_command` (optional): command run on a left click, see below

## Left click

Wayland gives clients no way to switch the layout, so a left click asks the
window manager:

- sway: `swaymsg input type:keyboard xkb_switch_layout next`
- Hyprland: `hyprctl switchxkblayout all next`
- niri: `niri msg action switch-layout next`

labwc has no such command. Set `activate_command` in `indicator.ini` to a
program that presses your switch shortcut through the kernel, e.g. ydotool
(needs its `ydotoold` service) for `grp:alt_shift_toggle`:

```ini
activate_command=ydotool key 56:1 42:1 42:0 56:0
```

`activate_command` also replaces the built-in command on the other WMs. With
a switch command the menu is on the right click; without one (labwc without
`activate_command`) a left click opens the menu as before. The command is
chosen at start, restart wl-kbd after editing it.

## Command line

```bash
wl-kbd
wl-kbd -f   # start in FLAG mode
wl-kbd -l   # start in LETTERS mode
```

## Build

```bash
meson setup build --prefix=/usr
meson compile -C build
```

Tests:

```bash
meson test -C build
```

Install:

```bash
DESTDIR=/tmp/pkg meson install -C build
```

## Runtime dependencies

- `libsni-exporter`
- `wl-kbd-assets`
- `wayland`
- `libxkbcommon`
- `cairo`

## Related projects

- [`wl-kbd-config`](https://github.com/sfs-pra/wl-kbd-config) — GUI configuration tool for layouts and switching
- [`wl-kbd-assets`](https://github.com/sfs-pra/wl-kbd-assets) — shared flag icons and keyboard layout catalog
- [`libsni-exporter`](https://github.com/sfs-pra/libsni-exporter) — SNI/dbusmenu export library used by the tray indicator
