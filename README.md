# PK Taskbar Sizing

**Independent taskbar height, icon size and button width for every monitor on Windows 11.**
A [Windhawk](https://windhawk.net/) mod by PK Software, version 0.2.2.

Give each monitor its own taskbar: a tall, large-icon taskbar on a big primary display and a slimmer one on a secondary display, from a single mod. Sizes can be set by hand per monitor or derived automatically from each taskbar's height.

![Independent taskbar heights](screenshots/01-independent-heights.png)

> **Do not run this mod together with the original "Taskbar height and icon size" (`taskbar-icon-size`) mod.** Both change the same taskbar internals. Disable the original before enabling this one.

## Features

- **Independent taskbar heights**: a default height plus per-monitor overrides.
- **Independent icon sizes and button widths**: normal and small-button variants, per monitor.
- **Automatic proportional scaling**: tick *Scale sizes automatically* and any size left at 0 follows the monitor's taskbar height.
- **Small-button mode** support (Windows "Show smaller taskbar buttons").
- **Physical and virtual monitors**: physical displays are matched by their stable EDID device path; virtual displays by their generic identifier.
- **Connect, disconnect and restart safe**: monitors can come and go while Explorer runs; the settings persist and apply again when a monitor returns.

## Screenshots

All screenshots are genuine captures from the tested system (see *Tested configuration*).

| | |
|---|---|
| ![Automatic scaling](screenshots/02-automatic-scaling.png) | ![Manual overrides](screenshots/03-manual-overrides.png) |
| Automatic proportional scaling | Manual per-monitor overrides |
| ![Small-button mode](screenshots/04-small-button-mode.png) | ![Configuration](screenshots/05-configuration-interface.png) |
| Small-button mode | Configuration interface |

## Installation

Requires Windows 11 and [Windhawk](https://windhawk.net/).

1. **Disable the original `taskbar-icon-size` mod** in Windhawk if you have it installed.
2. Open [`pk-taskbar-sizing.wh.cpp`](pk-taskbar-sizing.wh.cpp) and copy its whole contents.
3. In Windhawk click **Create a New Mod**. In the editor select everything (Ctrl+A) and paste.
4. Click **Compile Mod**. Allow about two minutes for Windhawk to resolve symbols. The mod then runs in Explorer; no restart is needed.
5. Open the mod's **Settings** tab and configure it (below).

Windhawk lists a mod created this way as a local mod (`local@pk-taskbar-sizing`).

## Configuration

*Taskbar height* and the four global sizes apply to every monitor without a matching override. Add rows to *Per-monitor overrides* to customise individual monitors. A row matches a monitor through its **Monitor** text (not case-sensitive); the first enabled row that matches wins.

| Monitor text | Matches |
|---|---|
| `primary` | whichever monitor is currently primary |
| `ACR0450` | part of the monitor's device path (4 or more characters), or the full `\\?\DISPLAY#...` path |
| `name:Acer X34A` | part of the monitor's friendly name |
| `\\.\DISPLAY2` | a Windows display name (Windows can renumber these) |

The device path is stable across restarts and rearranged displays, so prefer it. When the mod loads, and whenever settings change, it writes every detected monitor, its device path and the height it uses to the Windhawk log; copy a path from there into the **Monitor** field. A row with height 0 uses the default height. When the mod cannot tell which monitor a call belongs to, it uses the default height and logs it.

### Example

Default height 70, global sizes 22 / 44 / 16 / 32, and two rows:

| Monitor | Height | Icon, button, small icon, small button | Scale automatically |
|---|---|---|---|
| `ACR0450` | 70 | 0, 0, 0, 0 | off |
| `FXZ2450` | 53 | 0, 0, 0, 0 | **on** |

The first monitor gets 70 / 22 / 44 / 16 / 32. The second gets height 53 with the global sizes scaled by 53 / 70: icon 17, button 33, small icon 12, small button 24. A size field above 0 overrides the scaling for that field.

## Tested configuration

Everything below was tested on one system. Nothing else is claimed.

| | |
|---|---|
| Windows | Windows 11 Home, build 10.0.26300 (a build with dynamic taskbar icon scaling) |
| Monitors | Acer X34A 3440x1440 (primary); GF245A, 1920x1080 native, run at 2351x1323 through NVIDIA DSR; display scaling 100% on both |
| Virtual display | a phone used as a monitor through SuperDisplay, connected and disconnected repeatedly, including rapid flapping |
| GPU | NVIDIA GeForce RTX 5070 |

Verified: independent heights, icon sizes and button widths on all three displays; automatic scaling; manual overrides; small-button mode; a virtual display matched with an override row; Explorer restarts. Taskbar geometry was measured with UI Automation and checked visually. The matching and topology logic is also covered by automated tests that simulate 2, 3 and 4 monitors (simulations, not live tests).

## Known limitations

- **Virtual monitors share a generic identifier.** Displays without EDID data, such as SuperDisplay's, appear as `DEFAULT_MONITOR`. One row matches all of them; two virtual displays cannot be told apart.
- **Older Windows 11 builds.** Builds without dynamic icon scaling cannot scale icons per monitor; the global icon sizes are used everywhere there. Builds other than 10.0.26300 are untested.
- With three or more taskbars, the secondary system-tray controller cannot always be attributed to a monitor when it is created. It briefly uses the default height and is corrected automatically moments later.
- Display scaling other than 100%, more than three monitors and Windows 10 are untested. Windows 10 is not supported.
- Windows can change a display's resolution while a display connects or disconnects (driver behaviour); the mod does not cause or control this.

## Troubleshooting and recovery

- **A monitor has the wrong size or ignores its row:** open the mod's log in Windhawk, find the monitor list and copy the device path into the row's **Monitor** field.
- **Sizes look wrong after a change:** disable and re-enable the mod, or restart Explorer.
- **Taskbar looks broken or Explorer misbehaves:** disable the mod in Windhawk; Windhawk removes it from Explorer. To return to the original look, set every height and size back to the Windows defaults (height 48, icons 24, buttons 44) or uninstall the mod.
- If the original `taskbar-icon-size` mod is enabled, disable it first.

Please report problems, with the Windhawk log and your Windows build, at <https://github.com/PKBlinder/pk-taskbar-sizing/issues>.

## Credits, licence and AI disclosure

PK Taskbar Sizing is a modified version of **Taskbar height and icon size** (`taskbar-icon-size`) 1.3.11 by **m417z**, published under the **GNU General Public License v3.0** ([source](https://github.com/m417z/my-windhawk-mods), [Windhawk](https://windhawk.net/)). The original author's attribution and licence are preserved, and this modified version is released under the same licence. See [`NOTICE.md`](NOTICE.md) and [`LICENSE`](LICENSE).

- **From the original mod:** taskbar height, icon size and button width control for a single global setting, small-icon support and the Windows 11 hooks that apply them.
- **Added by PK Software:** per-monitor identification and overrides, a scoped monitor context for each taskbar call, automatic proportional scaling, per-monitor icon sizes and button widths, topology change handling and the crash fix described in the [changelog](CHANGELOG.md).

**AI-assisted development:** the PK Software changes were developed with the assistance of an AI coding tool (Anthropic's Claude, through Claude Code) and verified by live testing on real hardware.

This software is provided without warranty, as described in the GPLv3.
