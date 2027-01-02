# Personal dwl desktop

Native Wayland with Foot, Waybar, Fuzzel, Mako, Kanshi, and darkman. Terminals,
the launcher, and notifications share a palette. The bar uses charcoal in dark
mode and translucent gray in light mode. All four use real
background blur.
The bar and tiled windows blur the cached wallpaper to keep GPU work modest.
Notifications, the launcher, bar tooltips, dialogs, and other floating windows
blur whatever is behind them, including other windows.

This repository contains configuration, session helpers, an installer, and four
small patches for blur and window placement. Upstream compositor
source and downloaded community patches stay in `~/.cache/dwl-config-install/rice`.

## Configuration

| File | Controls |
| --- | --- |
| `theme/dark.conf`, `theme/light.conf` | Shared colors and transparency |
| `theme/matugen.conf` | Enable wallpaper accents, scheme, and source-color index |
| `matugen/palette.conf` | Matugen template for accents and harmonized ANSI colors |
| `config.h` | Shortcuts, layouts, touchpad, gaps, and blur strength |
| `foot/foot.ini` | Terminal font, padding, cursor, and scrollback |
| `waybar/config.json`, `waybar/style.css` | Bar modules, hover details, click actions, and styling |
| `panel/config.json`, `panel/style.css` | Quick controls opened from the bar: items and styling |
| `waybar/palette.conf` | Dark-mode bar colors and opacity; light mode uses `theme/light.conf` |
| `fuzzel/fuzzel.ini` | Application launcher |
| `mako/config` | Notifications and grouped brightness feedback |
| `gtk/gtk.css`, `gtk/settings.ini` | Password and authentication dialogs |
| `kanshi/config` | Docked, laptop, and extended monitor profiles |
| `wallpaper.conf` | Dark and light wallpaper paths |

Darkman switches the bar, launcher, notifications, wallpaper, and open Foot
windows. The bar has two modes. Mini (the default, Super+Shift+S) shows icons and
the time; disk and Tailscale appear only when disk space is low or Tailscale is
offline, and battery shows its percentage only when charging or below 30%. Full
(Super+S) shows every reading: a speedometer for CPU load, temperature, RAM, disk, Wi-Fi rates
(and the network name on wide screens), Tailscale peers, the connected Bluetooth
device and its battery level, volume, battery percentage with time left, and the full
date. On screens 1600px and wider the bar is taller and its icons are drawn 25% larger
than the text. Alerts (Caps Lock, low disk or battery, high CPU temperature) turn the
item the alert color with an underline and a slow pulse. Readings turn red as a
warning and pulse when critical: CPU load and RAM at 85% / 95%, CPU temperature at
80 / 90 °C (the i5-6200U throttles near 100 °C), disk under 15% / 10% free. Battery status
combines both packs by stored energy rather than averaging their percentages.
New windows appear after the focused tiled window, preserving the existing
master. Opening from a floating window appends to the stack.
New app dialogs open centered in their parent app's monitor, below the bar.
Floating windows without a parent, such as password prompts, open centered on the
focused monitor.

GPG, keyring, and polkit prompts are GTK 3 programs. `scripts/dwl-dialog` starts
them with the theme in `gtk/`, so other GTK apps keep their normal appearance.
`install.sh link` writes the D-Bus entries that start the GPG and keyring prompts.

Music sits at the center of the screen; date and time sit at the far right.
Resources, connectivity, and audio/power indicators form separate groups.
Music uses MPRIS players (including browsers) with MPD as a fallback. Click the
song to play/pause, use the adjacent previous/next buttons, or scroll to change
tracks. The centered group fits its title, up to the display's title limit.
Long titles scroll while playing; hover lists all reported audio sources.
Apps without MPRIS appear only in that hover list: an open output stream can be
silent, so it does not count as something playing.
Right-click to open ncmpcpp. When no player is available, clicking opens ncmpcpp.
With no player, the center shows only an em dash.
Wi-Fi shows an icon; hover shows the network name, signal, IP, gateway, and live
download/upload rates. Icons follow state: Wi-Fi bars follow signal, the volume
icon follows level and output, the battery fills with charge (a plug while on AC
but held at its charge threshold), and the theme button shows the current mode. Disk
shows available space on the home filesystem and turns red below 10% free.
The network icon with `2` means Tailscale is connected with two peers online; click
for status. A faded unplugged icon means it is not connected; hover shows any reported problem.
Bluetooth shows power/connection state; hover lists connected devices and
battery levels when supplied. Click to open Blueman, or right-click for
bluetoothctl in a terminal. The bar displays the adapter's existing power state.
Super+Shift+B toggles Bluetooth. Turning it on scans for eight seconds, then
tries to reconnect paired devices, skipping those already connected. Turning
it off only powers down the adapter.
A caps-lock icon (arrow over a bar) appears only while Caps Lock is enabled. Song and window titles occupy less
space on smaller displays to leave room for the right-side indicators.

Waybar reads tags, layout, and the focused title from dwl's existing stdout.
`build/tag-apps.patch` adds an `apps` line listing every window's tags and app_id,
so each tag pill shows the number followed by one icon per distinct app (up to four,
then `+`). Icons are mapped in `APP_ICONS` in `scripts/dwl-bar-status`; apps
without a logo get a proxy (waveform for music players, robot for T3 Code), and
unknown apps get a window icon. Hover a tag to see its apps' app_ids when adding
one. Programs opened through `dwl-terminal` get app_id `foot.<program>` (e.g.
`foot.ncmpcpp`) so they can have their own icon.
All tags are pills: the current tag is filled (tinted on an unfocused monitor), tags
with windows are bold on a soft tint, empty tags are faded with a thin outline, and
urgent tags are red. Mini hides empty tags until you switch to them or they get a
window; full always shows all nine.
Click a tag to switch; right-click to toggle it alongside the selected tags.
Click the layout/title area to cycle layouts, right-click for monocle, and
middle-click to promote the focused window to master, as in the dwm workflow.
Tag shortcuts remain Super+1–9. The `panel` name uses the existing layer blur
support. Bar configuration changes do not require rebuilding dwl.

Foot uses GeistMono Nerd Font at 10 pt. Edit `font=` in `foot/foot.ini`; the
terminal helper reads that line whenever it opens a window. Existing windows
can use Ctrl+- / Ctrl++ to change size and Ctrl+0 to reset it.

Light-mode glass uses `background=e5e8ec`, `terminal_alpha=0.72`, and
`bar_alpha=0.6` in `theme/light.conf`. `surface_alpha` (hex, `00`–`ff`) sets the
opacity of notifications, the launcher, tooltips, and password prompts. Lower alpha makes more wallpaper visible;
`1.0` is opaque. Blur strength is set separately in `config.h`.

With Matugen installed, changing a wallpaper and restarting
`dwl-wallpaper.service` also refreshes the bar, launcher, notifications, and
open Foot windows. Existing terminal sessions stay open. New terminals receive
both current palettes even when the Foot server predates the color change.
Darkman still selects light/dark mode. Generated palettes are cached under
`$XDG_RUNTIME_DIR/dwl/matugen`; backgrounds, foregrounds, and opacity remain
in the manual theme files. Set `enabled=0` in `theme/matugen.conf` to use the
manual accent and ANSI colors too. Matugen is optional on other laptops.

The template uses the [official Matugen workflow](https://iniox.github.io/#matugen/getting-started)
and its `harmonize` filter to coordinate terminal colors with the wallpaper.

## Shortcuts

| Shortcut | Action |
| --- | --- |
| Super+Shift+Enter | Open Foot |
| Super+P | Application launcher |
| Super+B | Show/hide the bar |
| Super+S / Super+Shift+S | Full/minimal status bar |
| Super+Ctrl+B | Toggle blur everywhere |
| Super+Ctrl+Shift+B | Toggle blur for the focused window |
| Super+G | Toggle gaps |
| Super+Shift+D | Switch between docked and extended displays |
| Super+T / Super+F / Super+M | Tile/floating/monocle |
| Super+1–9 / Super+Shift+1–9 | View a tag/move a window to a tag |
| Super+Shift+E | Fullscreen |
| Super+Shift+N, or the bell in the bar | Search notifications; Enter shows one in full. The badge counts new ones |
| Super+Shift+F / Super+Shift+T | Firefox Nightly/T3 Code |
| Super+E / Super+Shift+M / Super+C | lf/ncmpcpp/calcurse |
| Super+Print / Super+Shift+Print | Full/region screenshot, saved and copied |

The existing focus, master size, monitor, media, and volume shortcuts remain in
`config.h`. The bar clock opens calcurse, audio opens the quick controls, and network
opens iwctl. Middle-click audio to mute. Scroll audio to adjust volume.

## Quick controls

Click brightness or volume in the bar to open `scripts/dwl-panel`. Escape or a click
outside closes it, and it uses no memory while closed. Right-click volume for pavucontrol.

Brightness controls the external monitor over DDC/CI when one is active (needs
`ddcutil`), and otherwise the laptop screen. The bar doesn't see changes made with the
monitor's own buttons until the next change or the next time the panel opens.

Add items to `panel/config.json`. They appear the next time it opens, in file order.
Commands run in `sh` and can use the scripts in `scripts/` by name.

| Type | Keys |
| --- | --- |
| `slider` | `label`, `icon`, `get` (prints 0–100, then optionally a tab and a detail), `set` (`{value}` is replaced), optional `icon-click`, `icon-tooltip` |
| `row` | `label`, `icon`, `value` (its output is shown on the right), optional `click`, `keep-open`. Without `click` it is information only |
| `separator` | none |

Sliders and rows also take `interval`, in seconds, to read again while open. For example:

```json
{ "type": "row", "label": "Uptime", "icon": "󰔛", "value": "uptime -p | cut -c4-", "interval": 60 }
```

## Build inputs

`build/sources.json` pins an upstream dwl revision and the community
[blur](https://codeberg.org/dwl/dwl-patches/src/branch/main/patches/blur) and
[gaps](https://codeberg.org/dwl/dwl-patches/src/branch/main/patches/gaps) patches.
`build/layer-blur.patch` adds blur to the layer names used by Waybar, Fuzzel,
and Mako, including transparency masks and the global blur toggle.
`build/attach-below.patch` restores dwm's insertion order without changing the
focus order or the Super+Enter action that promotes a window to master.
`build/center-dialogs.patch` centers newly mapped dialogs and other floating
windows in their monitor's work area.
`build/live-blur.patch` adds blur to bar tooltips and makes everything except the
bar and tiled windows blur the content behind it.

The installer verifies download hashes, applies the patches, copies `config.h`,
builds a pacman-owned `dwl` package, and checks that XWayland is disabled.
See [INSTALL.md](INSTALL.md) to install or rebuild.

To check dialog placement on two isolated headless displays, run:

```sh
python tests/check-dialog-centering.py ~/.cache/dwl-config-install/rice/upstream/dwl/dwl
```

The check uses GTK 3 Python bindings, Pillow, Waybar, wlr-randr, wtype, grim,
and `/dev/dri/renderD128`. It saves screenshots and logs in the build cache.
