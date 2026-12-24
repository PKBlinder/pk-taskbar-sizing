# Changelog

## 0.2.2

- Fixed an Explorer crash when a monitor was connected while its taskbar was still being created.
- Fixed application buttons keeping the default width on some monitors after Explorer restarted.
- Connected monitors keep their size mapping when another monitor connects or disconnects.
- Details page rewritten; screenshots and documentation added.

## 0.2.0

- Per-monitor icon sizes and button widths, including small-button variants.
- Automatic proportional scaling of sizes from each monitor's taskbar height.

## 0.1.x

- Per-monitor taskbar heights, matched by `primary`, device path, friendly name or display name.
- Learned monitor mappings are kept across settings changes (0.1.1).

## Origin

Based on **Taskbar height and icon size** (`taskbar-icon-size`) 1.3.11 by m417z, which provides a single global height and set of sizes. See `NOTICE.md`.
