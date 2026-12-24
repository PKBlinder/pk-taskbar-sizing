// ==WindhawkMod==
// @id              pk-taskbar-sizing
// @name            PK Taskbar Sizing
// @description     Independent taskbar height, icon size and button width for every monitor, with automatic scaling. Based on "Taskbar height and icon size" 1.3.11 by m417z (Windows 11 only)
// @version         0.2.2
// @author          PKBlinder (PK Software); original mod by m417z
// @github          https://github.com/PKBlinder
// @homepage        https://github.com/PKBlinder/pk-taskbar-sizing
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lversion
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// PK Taskbar Sizing is a modified version of the Windhawk mod "Taskbar height
// and icon size" (taskbar-icon-size) version 1.3.11 by m417z, which is published
// under the GNU General Public License v3.0. The original mod is available at
// https://github.com/m417z/my-windhawk-mods and https://windhawk.net/.
//
// Modified by PK Software (PKBlinder), 2026: per-monitor taskbar height, icon
// size and button width (monitor identification, scoped monitor context,
// overrides, automatic scaling, topology handling). The original author's
// attribution and licence are preserved; this modified version is released
// under the same licence. Developed with AI assistance (see the README).
// Do not run this mod together with the original taskbar-icon-size mod.
//
// For bug reports and feature requests about this modified version, please
// open an issue here:
// https://github.com/PKBlinder/pk-taskbar-sizing/issues
//
// The original mod's issues and development:
// https://github.com/ramensoftware/windhawk-mods/issues
// https://github.com/m417z/my-windhawk-mods

// ==WindhawkModReadme==
/*
# PK Taskbar Sizing

**Independent taskbar height, icon size and button width for every monitor on
Windows 11.** Version 0.2.2, by PK Software (PKBlinder).

PK Taskbar Sizing gives each monitor its own taskbar: a tall, large-icon taskbar
on a big primary display and a slimmer one on a secondary display, from a single
mod. Sizes can be set by hand per monitor or derived automatically from each
taskbar's height.

> **Do not run this mod together with the original "Taskbar height and icon
> size" (`taskbar-icon-size`) mod.** Both change the same taskbar internals.
> Disable the original before enabling this one.

## Features

* **Independent taskbar heights** - a default height plus per-monitor overrides.
* **Independent icon sizes and button widths** - normal and small-button variants,
  per monitor.
* **Automatic proportional scaling** - tick *Scale sizes automatically* and any
  size left at 0 follows the monitor's taskbar height (see below).
* **Small-button mode** - the small icon and button widths apply when Windows is
  set to show smaller taskbar buttons.
* **Physical and virtual monitors** - physical displays are matched by their
  stable EDID device path; virtual displays by their generic identifier.
* **Connect, disconnect and restart safe** - monitors can be connected and
  disconnected while Explorer runs; matching rules are kept in the settings and
  apply again whenever a monitor returns, including after Explorer restarts.

## Screenshots

![Independent taskbar heights](https://raw.githubusercontent.com/PKBlinder/pk-taskbar-sizing/main/screenshots/01-independent-heights.png)
*Independent heights: 70 px on the primary monitor, 53 px on the secondary.*

![Automatic proportional scaling](https://raw.githubusercontent.com/PKBlinder/pk-taskbar-sizing/main/screenshots/02-automatic-scaling.png)
*Automatic scaling: icon 22 / button 44 and icon 17 / button 33.*

![Manual per-monitor overrides](https://raw.githubusercontent.com/PKBlinder/pk-taskbar-sizing/main/screenshots/03-manual-overrides.png)
*Manual overrides: explicit icon 20 / button 40 on the secondary monitor.*

![Small-button mode](https://raw.githubusercontent.com/PKBlinder/pk-taskbar-sizing/main/screenshots/04-small-button-mode.png)
*Small-button mode: 16 / 32 on the primary monitor, 12 / 24 on the secondary.*

![Configuration interface](https://raw.githubusercontent.com/PKBlinder/pk-taskbar-sizing/main/screenshots/05-configuration-interface.png)
*The per-monitor override rows in the Windhawk settings.*

## Matching monitors

Add a row to *Per-monitor overrides* and put one of these in **Monitor** (not
case-sensitive). The first enabled row that matches wins; monitors with no
matching row use the global defaults.

| Monitor text | Matches |
|---|---|
| `primary` | whichever monitor is currently primary |
| `ACR0450` | part of the monitor's device path (4 or more characters), or the full `\\?\DISPLAY#...` path |
| `name:Acer X34A` | part of the monitor's friendly name |
| `\\.\DISPLAY2` | a Windows display name (Windows can renumber these) |

The device path is stable across restarts and rearranged displays, so prefer it.
When the mod loads, and whenever settings change, it writes every detected
monitor, its device path and the height it uses to the Windhawk log.

A row with a height of 0 uses the default height. When the mod cannot tell which
monitor a call belongs to it uses the default height and logs it.

## Example

Default height 70, global sizes 22 / 44 / 16 / 32, and two rows:

| Monitor | Height | Icon, button, small icon, small button | Scale automatically |
|---|---|---|---|
| `ACR0450` | 70 | 0, 0, 0, 0 | off |
| `FXZ2450` | 53 | 0, 0, 0, 0 | **on** |

The first monitor gets 70 / 22 / 44 / 16 / 32. The second gets height 53 with
the global sizes scaled by 53 / 70: icon 17, button 33, small icon 12, small
button 24. Setting a size field above 0 overrides the scaling for that field.

## Tested configuration

Everything below was tested on one system. Nothing else is claimed.

* Windows 11 Home, build 10.0.26300 (a build with dynamic taskbar icon scaling).
* Primary: Acer X34A, 3440x1440. Secondary: GF245A, 1920x1080 native, running at
  2351x1323 through NVIDIA DSR. Display scaling 100% on both.
* A third, virtual display (a phone used as a monitor through SuperDisplay) that
  was connected and disconnected repeatedly, including rapid flapping.
* NVIDIA GeForce RTX 5070.
* Verified: independent heights, icon sizes and button widths on all three
  displays; automatic scaling; manual overrides; small-button mode; a virtual
  display matched with an override row; Explorer restarts. Taskbar geometry was
  measured with UI Automation and checked visually.
* Also covered by automated tests of the matching and topology logic, which
  simulate 2, 3 and 4 monitors (these simulations are not live tests).

## Known limitations

* **Virtual monitors share a generic identifier.** Displays without EDID data,
  such as SuperDisplay's, appear as `DEFAULT_MONITOR`. One row matches all of
  them, and two virtual displays cannot be told apart.
* **Older Windows 11 builds.** Builds without dynamic icon scaling cannot scale
  icons per monitor; the global icon sizes are used everywhere there. Builds other
  than 10.0.26300 are untested.
* With three or more taskbars, the secondary system-tray controller cannot always
  be attributed to a monitor when it is created. It briefly uses the default
  height and is corrected automatically moments later.
* Display scaling other than 100%, more than three monitors and Windows 10 are
  untested. Windows 10 is not supported.
* Windows can change a display's resolution while a display connects or
  disconnects (driver behaviour); the mod does not cause or control this.

## Troubleshooting and recovery

* **A monitor has the wrong size or ignores its row:** open the mod's log in
  Windhawk and look for the monitor list. Copy its device path into the row's
  **Monitor** field.
* **Sizes look wrong after a change:** disable and re-enable the mod, or restart
  Explorer.
* **Taskbar looks broken or Explorer misbehaves:** disable the mod in Windhawk.
  Windhawk removes the mod from Explorer. To return to the original
  look, set every height and size back to the Windows defaults (height 48, icons
  24, buttons 44) or uninstall the mod.
* If the original `taskbar-icon-size` mod is enabled, disable it first.

## Changelog

**0.2.2**
* Fixed an Explorer crash when a monitor was connected while its taskbar was
  still being created.
* Fixed application buttons keeping the default width on some monitors after
  Explorer restarted.
* Connected monitors keep their size mapping when another monitor connects or
  disconnects.
* Updated documentation.

**0.2.0** - per-monitor icon sizes, button widths and automatic scaling.
**0.1.x** - per-monitor taskbar heights.

## Credits and licence

PK Taskbar Sizing is a modified version of **Taskbar height and icon size**
(`taskbar-icon-size`) 1.3.11 by m417z, published under the **GNU
General Public License v3.0**. This modified version is released under the same
licence; the original author's attribution and licence are preserved.

**From the original mod:** taskbar height, icon size and button width control for
a single global setting, small-icon support and the Windows 11 hooks that apply
them.

**Added by PK Software:** per-monitor identification and overrides, a scoped
monitor context for each taskbar call, automatic proportional scaling, per-monitor
icon sizes and button widths, topology change handling and the crash fix above.

**AI-assisted development:** the PK Software changes were developed with the
assistance of an AI coding tool (Anthropic's Claude, through Claude Code) and
verified by live testing on real hardware. Source and issue tracker:
https://github.com/PKBlinder/pk-taskbar-sizing

Original mod's description:

Control the taskbar height and icon size. Make the taskbar icons large and
crisp, or small and compact.

By default, the Windows 11 taskbar shows taskbar icons with the 24x24 size.
Since icons in Windows are either 16x16 or 32x32, the 24x24 icons are downscaled
versions of the 32x32 variants, which makes them blurry. This mod allows to
change the size of icons, and so the original quality icons can be used, as well
as any other icon size.

Only Windows 11 is supported. For older Windows versions check out [7+ Taskbar
Tweaker](https://tweaker.ramensoftware.com/).

Also check out the **Taskbar tray icon spacing and grid** mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- TaskbarHeight: 70
  $name: Taskbar height (default)
  $description: >-
    The default height, in pixels, of the taskbar on every monitor without a
    matching per-monitor override (Windows 11 default: 48)
- MonitorOverrides:
  - - Enabled: true
      $name: Enabled
    - Monitor: primary
      $name: Monitor
      $description: >-
        "primary", a part of the monitor's device path (see the Windhawk log for
        the detected monitors), or a name such as \\.\DISPLAY2
    - TaskbarHeight: 0
      $name: Taskbar height
      $description: >-
        Height in pixels for this monitor. 0 uses the default height.
    - IconSize: 0
      $name: Icon size
      $description: >-
        Icon size for this monitor. 0 = not set (see "Scale sizes automatically").
    - TaskbarButtonWidth: 0
      $name: Taskbar button width
      $description: >-
        Button width for this monitor. 0 = not set.
    - IconSizeSmall: 0
      $name: Icon size (small taskbar buttons)
      $description: >-
        Icon size with small taskbar buttons for this monitor. 0 = not set.
    - TaskbarButtonWidthSmall: 0
      $name: Taskbar button width (small taskbar buttons)
      $description: >-
        Button width with small taskbar buttons for this monitor. 0 = not set.
    - AutoSizes: false
      $name: Scale sizes automatically
      $description: >-
        Every size above which is 0 is the global value scaled by this
        monitor's taskbar height divided by the default taskbar height.
  $name: Per-monitor overrides
  $description: >-
    Give individual monitors their own taskbar height, icon sizes and button
    widths. The first enabled row that matches a monitor is used.
- IconSize: 22
  $name: Icon size
  $description: >-
    The size, in pixels, of icons on the taskbar (Windows 11 default: 24)
- TaskbarButtonWidth: 44
  $name: Taskbar button width
  $description: >-
    The width, in pixels, of the taskbar buttons (Windows 11 default: 44)
- IconSizeSmall: 16
  $name: Small icon size
  $description: >-
    The size, in pixels, of small icons on the taskbar (Windows 11 default: 16)

    Used in newer Windows 11 builds with support for small taskbar icons (around
    July 2025)
- TaskbarButtonWidthSmall: 32
  $name: Small taskbar button width
  $description: >-
    The width, in pixels, of the small taskbar buttons (Windows 11 default: 32)

    Used in newer Windows 11 builds with support for small taskbar icons (around
    July 2025)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <functional>
#include <limits>
#include <map>
#include <mutex>
#include <optional>
#include <regex>
#include <string>
#include <cstdio>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace winrt::Windows::UI::Xaml;

struct {
    int taskbarHeight;
    int iconSize;
    int taskbarButtonWidth;
    int iconSizeSmall;
    int taskbarButtonWidthSmall;
} g_settings;

std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_taskbarViewDllLoaded;
std::atomic<bool> g_searchUxUiDllLoaded;
std::atomic<bool> g_applyingSettings;
std::atomic<bool> g_pendingMeasureOverride;
std::atomic<bool> g_unloading;
std::atomic<int> g_hookCallCounter;

bool g_hasDynamicIconScaling;
std::atomic<bool> g_smallIconSize;
int g_originalTaskbarHeight;

std::atomic<DWORD> g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId;
bool g_inSystemTrayController_UpdateFrameSize;
bool g_taskbarButtonWidthCustomized;

double* double_48_value_Original;

typedef enum MONITOR_DPI_TYPE {
    MDT_EFFECTIVE_DPI = 0,
    MDT_ANGULAR_DPI = 1,
    MDT_RAW_DPI = 2,
    MDT_DEFAULT = MDT_EFFECTIVE_DPI
} MONITOR_DPI_TYPE;
STDAPI GetDpiForMonitor(HMONITOR hmonitor,
                        MONITOR_DPI_TYPE dpiType,
                        UINT* dpiX,
                        UINT* dpiY);

size_t OffsetFromAssemblyRegex(void* func,
                               size_t defValue,
                               std::regex regex,
                               int limit = 30) {
    BYTE* p = (BYTE*)func;
    for (int i = 0; i < limit; i++) {
        WH_DISASM_RESULT result;
        if (!Wh_Disasm(p, &result)) {
            break;
        }

        p += result.length;

        std::string_view s = result.text;
        if (s == "ret") {
            break;
        }

        std::match_results<std::string_view::const_iterator> match;
        if (std::regex_match(s.begin(), s.end(), match, regex)) {
            // Wh_Log(L"%S", result.text);
            return std::stoull(match[1], nullptr, 16);
        }
    }

    Wh_Log(L"Failed for %p", func);
    return defValue;
}

std::optional<bool> IsOsFeatureEnabled(UINT32 featureId) {
    enum FEATURE_ENABLED_STATE {
        FEATURE_ENABLED_STATE_DEFAULT = 0,
        FEATURE_ENABLED_STATE_DISABLED = 1,
        FEATURE_ENABLED_STATE_ENABLED = 2,
    };

#pragma pack(push, 1)
    struct RTL_FEATURE_CONFIGURATION {
        unsigned int featureId;
        unsigned __int32 group : 4;
        FEATURE_ENABLED_STATE enabledState : 2;
        unsigned __int32 enabledStateOptions : 1;
        unsigned __int32 unused1 : 1;
        unsigned __int32 variant : 6;
        unsigned __int32 variantPayloadKind : 2;
        unsigned __int32 unused2 : 16;
        unsigned int payload;
    };
#pragma pack(pop)

    using RtlQueryFeatureConfiguration_t =
        int(NTAPI*)(UINT32, int, INT64*, RTL_FEATURE_CONFIGURATION*);
    static RtlQueryFeatureConfiguration_t pRtlQueryFeatureConfiguration = []() {
        HMODULE hNtDll = GetModuleHandle(L"ntdll.dll");
        return hNtDll ? (RtlQueryFeatureConfiguration_t)GetProcAddress(
                            hNtDll, "RtlQueryFeatureConfiguration")
                      : nullptr;
    }();

    if (!pRtlQueryFeatureConfiguration) {
        Wh_Log(L"RtlQueryFeatureConfiguration not found");
        return std::nullopt;
    }

    RTL_FEATURE_CONFIGURATION feature = {0};
    INT64 changeStamp = 0;
    HRESULT hr =
        pRtlQueryFeatureConfiguration(featureId, 1, &changeStamp, &feature);
    if (SUCCEEDED(hr)) {
        Wh_Log(L"RtlQueryFeatureConfiguration result for %u: %d", featureId,
               feature.enabledState);

        switch (feature.enabledState) {
            case FEATURE_ENABLED_STATE_DISABLED:
                return false;
            case FEATURE_ENABLED_STATE_ENABLED:
                return true;
            case FEATURE_ENABLED_STATE_DEFAULT:
                return std::nullopt;
        }
    } else {
        Wh_Log(L"RtlQueryFeatureConfiguration error for %u: %08X", featureId,
               hr);
    }

    return std::nullopt;
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

// ===== PK-PURE-BEGIN (self-contained; also compiled by the offline tests) =====
// Monitor identity, override matching and the scoped monitor context. This
// section depends only on the Windows API and the standard library.

struct PkMonitorIdentity {
    std::wstring gdiName;     // \\.\DISPLAYn - Windows can renumber it.
    std::wstring devicePath;  // \\?\DISPLAY#... - stable; empty if unavailable.
    RECT rect{};
    bool primary = false;
    // The monitor's friendly name (EDID name, or the driver's for virtual
    // displays), empty if unavailable.
    std::wstring friendlyName;
    // True if devicePath identifies the monitor model and port (an EDID based
    // path). Virtual displays and generic monitors have no such path, so their
    // settings can only be matched by what the driver reports, which may
    // change between connections.
    bool stable = false;
};

// An EDID based path looks like \\?\DISPLAY#<model>#<instance>#{guid}; the
// generic "Default_Monitor" model says nothing about the display.
inline bool PkIsStableDevicePath(const std::wstring& path) {
    std::wstring p = path;
    for (auto& c : p) {
        c = static_cast<wchar_t>(towlower(c));
    }

    return p.rfind(L"\\\\?\\display#", 0) == 0 &&
           p.find(L"#default_monitor#") == std::wstring::npos;
}

// A set of connected monitors, to notice monitors being connected,
// disconnected or rearranged. The order does not matter.
struct PkTopologyEntry {
    HMONITOR monitor = nullptr;
    RECT rect{};
};

inline bool PkTopologyEqual(std::vector<PkTopologyEntry> a,
                            std::vector<PkTopologyEntry> b) {
    if (a.size() != b.size()) {
        return false;
    }

    auto less = [](const PkTopologyEntry& x, const PkTopologyEntry& y) {
        return x.monitor < y.monitor;
    };
    std::sort(a.begin(), a.end(), less);
    std::sort(b.begin(), b.end(), less);
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i].monitor != b[i].monitor ||
            !EqualRect(&a[i].rect, &b[i].rect)) {
            return false;
        }
    }

    return true;
}

struct PkMonitorOverride {
    bool enabled = false;
    std::wstring monitor;
    int height = 0;
    // 0 = not set (use the default, or scale it when autoSizes).
    int iconSize = 0;
    int buttonWidth = 0;
    int iconSizeSmall = 0;
    int buttonWidthSmall = 0;
    bool autoSizes = false;
};

// Fills the identity of a monitor. The stable device path comes from the
// display configuration API (the EDID based monitor device path), matched to
// the monitor through its GDI device name. Returns false only if the monitor
// handle itself is invalid; devicePath stays empty if the path is unavailable.
inline bool PkGetMonitorIdentity(HMONITOR monitor, PkMonitorIdentity* out) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!monitor || !GetMonitorInfoW(monitor, &mi)) {
        return false;
    }

    out->gdiName = mi.szDevice;
    out->rect = mi.rcMonitor;
    out->primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
    out->devicePath.clear();
    out->friendlyName.clear();
    out->stable = false;

    std::vector<DISPLAYCONFIG_PATH_INFO> paths;
    std::vector<DISPLAYCONFIG_MODE_INFO> modes;
    UINT32 pathCount = 0;
    UINT32 modeCount = 0;
    LONG result = ERROR_INSUFFICIENT_BUFFER;
    for (int attempt = 0; attempt < 3 && result == ERROR_INSUFFICIENT_BUFFER;
         attempt++) {
        if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount,
                                        &modeCount) != ERROR_SUCCESS) {
            return true;
        }

        paths.resize(pathCount);
        modes.resize(modeCount);
        result = QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount,
                                    paths.data(), &modeCount, modes.data(),
                                    nullptr);
    }

    if (result != ERROR_SUCCESS) {
        return true;
    }

    paths.resize(pathCount);
    for (const auto& path : paths) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
        source.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        source.header.size = sizeof(source);
        source.header.adapterId = path.sourceInfo.adapterId;
        source.header.id = path.sourceInfo.id;
        if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS ||
            _wcsicmp(source.viewGdiDeviceName, mi.szDevice) != 0) {
            continue;
        }

        DISPLAYCONFIG_TARGET_DEVICE_NAME target{};
        target.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME;
        target.header.size = sizeof(target);
        target.header.adapterId = path.targetInfo.adapterId;
        target.header.id = path.targetInfo.id;
        if (DisplayConfigGetDeviceInfo(&target.header) == ERROR_SUCCESS) {
            out->devicePath = target.monitorDevicePath;
            if (target.monitorFriendlyDeviceName[0]) {
                out->friendlyName = target.monitorFriendlyDeviceName;
            }
        }

        break;
    }

    out->stable = PkIsStableDevicePath(out->devicePath);
    return true;
}

inline std::wstring PkLowerTrim(std::wstring s) {
    for (auto& c : s) {
        c = static_cast<wchar_t>(towlower(c));
    }

    size_t b = s.find_first_not_of(L" \t");
    if (b == std::wstring::npos) {
        return L"";
    }

    size_t e = s.find_last_not_of(L" \t");
    return s.substr(b, e - b + 1);
}

// "primary", an exact GDI name, "name:<friendly name fragment>", or a device
// path fragment of at least 4
// characters (shorter fragments would match nearly everything).
inline bool PkMonitorMatchesSpec(const PkMonitorIdentity& id,
                                 const std::wstring& spec) {
    std::wstring s = PkLowerTrim(spec);
    if (s.empty()) {
        return false;
    }

    if (s == L"primary") {
        return id.primary;
    }

    // "name:<fragment>" matches the friendly name (at least 4 characters), for
    // displays whose driver reports a name but no EDID based path.
    if (s.rfind(L"name:", 0) == 0) {
        std::wstring fragment = PkLowerTrim(s.substr(5));
        return fragment.size() >= 4 && !id.friendlyName.empty() &&
               PkLowerTrim(id.friendlyName).find(fragment) !=
                   std::wstring::npos;
    }

    if (PkLowerTrim(id.gdiName) == s) {
        return true;
    }

    if (s.size() >= 4 && !id.devicePath.empty() &&
        PkLowerTrim(id.devicePath).find(s) != std::wstring::npos) {
        return true;
    }

    return false;
}

// Returns the height for the monitor: the first enabled matching override with
// a positive height, else the default. matchedIndex is -1 for the default.
inline int PkResolveHeight(const std::vector<PkMonitorOverride>& overrides,
                           const PkMonitorIdentity& id,
                           int defaultHeight,
                           int* matchedIndex) {
    if (matchedIndex) {
        *matchedIndex = -1;
    }

    for (size_t i = 0; i < overrides.size(); i++) {
        const auto& o = overrides[i];
        if (!o.enabled || !PkMonitorMatchesSpec(id, o.monitor)) {
            continue;
        }

        if (matchedIndex) {
            *matchedIndex = static_cast<int>(i);
        }

        return o.height > 0 ? o.height : defaultHeight;
    }

    return defaultHeight;
}

// The four sizes of a taskbar besides its height.
struct PkSizeSet {
    int icon = 24;
    int button = 44;
    int iconSmall = 16;
    int buttonSmall = 32;
};

inline bool operator==(const PkSizeSet& a, const PkSizeSet& b) {
    return a.icon == b.icon && a.button == b.button &&
           a.iconSmall == b.iconSmall && a.buttonSmall == b.buttonSmall;
}

inline int PkClampSize(int size) {
    return size < 4 ? 4 : (size > 256 ? 256 : size);
}

// A default size scaled by the ratio of the monitor's height to the default
// height, rounded to the nearest pixel (never below 1).
inline int PkScaleSize(int value, int height, int defaultHeight) {
    if (defaultHeight <= 0 || height <= 0) {
        return value;
    }

    long long scaled = (static_cast<long long>(value) * height * 2 +
                        defaultHeight) /
                       (2LL * defaultHeight);
    return scaled < 1 ? 1 : static_cast<int>(scaled);
}

// The sizes for the monitor: for every value the first enabled matching
// override decides (same row as the height): an explicit value wins, an unset
// one is scaled with the monitor's height if the row asks for it, else it is
// the default. Monitors without a matching row use the defaults.
inline PkSizeSet PkResolveSizes(const std::vector<PkMonitorOverride>& overrides,
                                const PkMonitorIdentity& id,
                                const PkSizeSet& defaults,
                                int defaultHeight,
                                int resolvedHeight,
                                int* matchedIndex = nullptr) {
    if (matchedIndex) {
        *matchedIndex = -1;
    }

    for (size_t i = 0; i < overrides.size(); i++) {
        const auto& o = overrides[i];
        if (!o.enabled || !PkMonitorMatchesSpec(id, o.monitor)) {
            continue;
        }

        if (matchedIndex) {
            *matchedIndex = static_cast<int>(i);
        }

        auto pick = [&](int explicitValue, int defaultValue) {
            if (explicitValue > 0) {
                return PkClampSize(explicitValue);
            }

            return o.autoSizes ? PkClampSize(PkScaleSize(defaultValue,
                                                         resolvedHeight,
                                                         defaultHeight))
                               : defaultValue;
        };
        return {pick(o.iconSize, defaults.icon),
                pick(o.buttonWidth, defaults.button),
                pick(o.iconSizeSmall, defaults.iconSmall),
                pick(o.buttonWidthSmall, defaults.buttonSmall)};
    }

    return defaults;
}

// The monitor the code running on this thread is currently working for. A
// scope with a null monitor is an explicit "unknown", so nested calls never
// inherit a monitor from an outer scope. The previous state is restored on
// exit, including on exceptions, so scopes nest correctly.
inline thread_local HMONITOR g_pkContextMonitor = nullptr;
inline thread_local bool g_pkContextSet = false;

class PkScopedMonitorContext {
   public:
    explicit PkScopedMonitorContext(HMONITOR monitor)
        : m_prevMonitor(g_pkContextMonitor), m_prevSet(g_pkContextSet) {
        g_pkContextMonitor = monitor;
        g_pkContextSet = true;
    }

    ~PkScopedMonitorContext() {
        g_pkContextMonitor = m_prevMonitor;
        g_pkContextSet = m_prevSet;
    }

    PkScopedMonitorContext(const PkScopedMonitorContext&) = delete;
    PkScopedMonitorContext& operator=(const PkScopedMonitorContext&) = delete;

   private:
    HMONITOR m_prevMonitor;
    bool m_prevSet;
};

// The monitor of the innermost scope, or nullptr if there is none or it is
// explicitly unknown.
inline HMONITOR PkCurrentContextMonitor() {
    return g_pkContextSet ? g_pkContextMonitor : nullptr;
}

// Remembers which monitor a live object (such as a XAML root) belongs to, so a
// failed live lookup can fall back to what was learned earlier for the very
// same object. An entry is used only while its "alive" check still passes
// (the object is the same, and still exists), so a recycled address can never
// return another object's monitor. At most kMax entries are kept.
class PkMonitorCache {
   public:
    static constexpr size_t kMax = 16;

    void Put(void* key, HMONITOR monitor, std::function<bool()> alive) {
        std::lock_guard<std::mutex> lock(m_mutex);
        PruneLocked();
        for (auto& e : m_entries) {
            if (e.key == key) {
                e.monitor = monitor;
                e.alive = std::move(alive);
                return;
            }
        }

        if (m_entries.size() >= kMax) {
            m_entries.erase(m_entries.begin());
        }

        m_entries.push_back({key, monitor, std::move(alive)});
    }

    // nullptr if there is no entry, or the entry's object is gone or replaced.
    HMONITOR Get(void* key) {
        std::lock_guard<std::mutex> lock(m_mutex);
        for (size_t i = 0; i < m_entries.size(); i++) {
            if (m_entries[i].key != key) {
                continue;
            }

            if (m_entries[i].alive && m_entries[i].alive()) {
                return m_entries[i].monitor;
            }

            m_entries.erase(m_entries.begin() + i);
            return nullptr;
        }

        return nullptr;
    }

    void Clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_entries.clear();
    }

    size_t Size() {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_entries.size();
    }

   private:
    struct Entry {
        void* key;
        HMONITOR monitor;
        std::function<bool()> alive;
    };

    void PruneLocked() {
        for (size_t i = 0; i < m_entries.size();) {
            if (!m_entries[i].alive || !m_entries[i].alive()) {
                m_entries.erase(m_entries.begin() + i);
            } else {
                i++;
            }
        }
    }

    std::mutex m_mutex;
    std::vector<Entry> m_entries;
};

// Which monitor a per-taskbar object (a TaskbarConfiguration instance, a
// secondary tray controller) belongs to. It is learned from objects whose own
// monitor is known and which reference it; every such object is a "source".
// An entry is only trusted once several different sources agree (minSources),
// which a single accidental pointer match can't satisfy. A monitor has one
// object: learning a new one for the same monitor replaces the old (possibly
// freed and reused) entry. An object reported for a second, different monitor
// is dropped as a conflict and never trusted again until Clear.
class PkConfigMonitorMap {
   public:
    static constexpr int kMaxSources = 8;

    struct Entry {
        void* config = nullptr;
        HMONITOR monitor = nullptr;
        unsigned sourceMask = 0;
        int slots[kMaxSources];  // Slot index each source found it at, or -1.
    };

    // source: 0..kMaxSources-1, which kind of object reported the reference.
    bool Learn(void* config,
               HMONITOR monitor,
               int source = 0,
               int slot = -1) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (std::find(m_poisoned.begin(), m_poisoned.end(), config) !=
            m_poisoned.end()) {
            return false;
        }

        for (size_t i = 0; i < m_entries.size();) {
            if (m_entries[i].config == config &&
                m_entries[i].monitor != monitor) {
                m_entries.erase(m_entries.begin() + i);
                m_conflicts++;
                m_poisoned.push_back(config);
                return false;
            }

            if (m_entries[i].config != config &&
                m_entries[i].monitor == monitor) {
                m_entries.erase(m_entries.begin() + i);
                continue;
            }

            i++;
        }

        if (source < 0 || source >= kMaxSources) {
            source = 0;
        }

        for (auto& e : m_entries) {
            if (e.config == config) {
                e.sourceMask |= 1u << source;
                e.slots[source] = slot;
                return true;
            }
        }

        Entry e;
        e.config = config;
        e.monitor = monitor;
        e.sourceMask = 1u << source;
        for (int& s : e.slots) {
            s = -1;
        }

        e.slots[source] = slot;
        m_entries.push_back(e);
        return true;
    }

    // nullptr unless at least minSources different sources agree.
    HMONITOR Get(void* config, int minSources = 1) {
        std::lock_guard<std::mutex> lock(m_mutex);
        for (const auto& e : m_entries) {
            if (e.config == config && CountBits(e.sourceMask) >= minSources) {
                return e.monitor;
            }
        }

        return nullptr;
    }

    std::vector<void*> Keys(int minSources = 1) {
        std::lock_guard<std::mutex> lock(m_mutex);
        std::vector<void*> keys;
        for (const auto& e : m_entries) {
            if (CountBits(e.sourceMask) >= minSources) {
                keys.push_back(e.config);
            }
        }

        return keys;
    }

    std::vector<Entry> Snapshot() {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_entries;
    }

    void Clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_entries.clear();
        m_poisoned.clear();
    }

    // Drops the entries of monitors which are no longer connected, keeps the
    // rest (and the conflict memory). Returns how many were dropped.
    size_t RetainMonitors(const std::vector<HMONITOR>& present) {
        std::lock_guard<std::mutex> lock(m_mutex);
        size_t dropped = 0;
        for (size_t i = 0; i < m_entries.size();) {
            if (std::find(present.begin(), present.end(),
                          m_entries[i].monitor) == present.end()) {
                m_entries.erase(m_entries.begin() + i);
                dropped++;
            } else {
                i++;
            }
        }

        return dropped;
    }

    size_t Size() {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_entries.size();
    }

    int Conflicts() {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_conflicts;
    }

    static int CountBits(unsigned mask) {
        int n = 0;
        for (; mask; mask >>= 1) {
            n += mask & 1;
        }

        return n;
    }

   private:
    std::mutex m_mutex;
    std::vector<Entry> m_entries;
    int m_conflicts = 0;
    std::vector<void*> m_poisoned;
};

// Copies the pointer-sized slots of an object, stopping at the first page
// which isn't readable (the object's real size isn't known). Returns false if
// the object isn't pointer aligned or not even its first slot is readable.
inline bool PkCollectSlots(const void* base,
                           size_t maxBytes,
                           std::vector<const void*>* out) {
    out->clear();
    if (!base || (reinterpret_cast<uintptr_t>(base) & 7)) {
        return false;
    }

    const BYTE* p = static_cast<const BYTE*>(base);
    const BYTE* end = p + maxBytes;
    const BYTE* checkedUntil = p;
    while (p + sizeof(void*) <= end) {
        if (p >= checkedUntil) {
            MEMORY_BASIC_INFORMATION mbi;
            if (!VirtualQuery(p, &mbi, sizeof(mbi)) ||
                mbi.State != MEM_COMMIT ||
                (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) ||
                !(mbi.Protect & (PAGE_READONLY | PAGE_READWRITE |
                                 PAGE_WRITECOPY | PAGE_EXECUTE_READ |
                                 PAGE_EXECUTE_READWRITE |
                                 PAGE_EXECUTE_WRITECOPY))) {
                break;
            }

            checkedUntil = static_cast<const BYTE*>(mbi.BaseAddress) +
                           mbi.RegionSize;
        }

        out->push_back(*reinterpret_cast<const void* const*>(p));
        p += sizeof(void*);
    }

    return !out->empty();
}

// Looks for the candidates among the slots. Returns 0 if none is referenced, 1
// if exactly one distinct candidate is (it is stored in *found, with the first
// slot index holding it in *slotIndex), and 2 if several distinct candidates
// are referenced, which is ambiguous and never resolved by guessing.
inline int PkFindUniqueRef(const std::vector<const void*>& slots,
                           const std::vector<void*>& candidates,
                           void** found,
                           size_t* slotIndex) {
    *found = nullptr;
    for (size_t i = 0; i < slots.size(); i++) {
        if (!slots[i]) {
            continue;
        }

        for (void* c : candidates) {
            if (slots[i] != c) {
                continue;
            }

            if (!*found) {
                *found = c;
                if (slotIndex) {
                    *slotIndex = i;
                }
            } else if (*found != c) {
                *found = nullptr;
                return 2;
            }
        }
    }

    return *found ? 1 : 0;
}

// Whether two sets of windows (the taskbars) are the same; order is ignored.
inline bool PkWindowSetEqual(std::vector<void*> a, std::vector<void*> b) {
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b;
}

// What must be dropped when something happens. Ordinary settings changes and
// display/DPI notifications only make the monitor identities (names, DPI) stale.
// The learned object -> monitor mappings stay valid until the monitors or the
// taskbar objects themselves change (a monitor connected/disconnected/moved, or
// a taskbar created/destroyed), which is when stale pointers could mislead.
enum PkInvalidationEvent {
    kPkEventSettingsChanged,
    kPkEventDisplaySetting,
    kPkEventMonitorsChanged,
    kPkEventTaskbarsChanged,
};

struct PkInvalidation {
    bool identities;
    bool learnedMappings;
};

inline PkInvalidation PkInvalidationFor(PkInvalidationEvent event) {
    switch (event) {
        case kPkEventMonitorsChanged:
        case kPkEventTaskbarsChanged:
            return {true, true};
        case kPkEventSettingsChanged:
        case kPkEventDisplaySetting:
        default:
            return {true, false};
    }
}

// Whether any taskbar button width may differ from the stock 44/32: a changed
// default, or an enabled row which sets a button width or scales automatically.
// The button widths of the existing buttons are only touched while this is
// true, and it must be known from the settings alone: ApplySettings finds no
// taskbar when Explorer (re)starts with the mod already loaded.
inline bool PkButtonWidthsCustomized(
    const std::vector<PkMonitorOverride>& overrides,
    const PkSizeSet& defaults) {
    const PkSizeSet stock;
    if (defaults.button != stock.button ||
        defaults.buttonSmall != stock.buttonSmall) {
        return true;
    }

    for (const auto& o : overrides) {
        if (o.enabled &&
            (o.autoSizes || o.buttonWidth > 0 || o.buttonWidthSmall > 0)) {
            return true;
        }
    }

    return false;
}

// What to do with the learned object -> monitor mappings when the monitors or
// the taskbar windows changed. Dropping everything leaves every lookup
// without an answer until the objects are learned again, and those lookups
// fall back to the global sizes. Entries are dropped wholesale only when an
// object may have been replaced (a taskbar window was replaced, or the
// primary monitor changed hands); when monitors or taskbars were merely
// added or removed, the entries of the monitors which are still connected
// are kept (a taskbar of a surviving monitor keeps its configuration object).
enum PkMappingAction {
    kPkKeepAllMappings,
    kPkKeepPresentMappings,
    kPkClearAllMappings,
};

inline PkMappingAction PkMappingActionFor(
    const std::vector<PkTopologyEntry>& oldMonitors,
    const std::vector<PkTopologyEntry>& newMonitors,
    HMONITOR oldPrimary,
    HMONITOR newPrimary,
    const std::vector<void*>& oldTaskbars,
    const std::vector<void*>& newTaskbars) {
    if (oldPrimary != newPrimary) {
        return kPkClearAllMappings;
    }

    auto has = [](const std::vector<void*>& v, void* p) {
        return std::find(v.begin(), v.end(), p) != v.end();
    };
    bool removed = false;
    bool added = false;
    for (void* p : oldTaskbars) {
        removed = removed || !has(newTaskbars, p);
    }

    for (void* p : newTaskbars) {
        added = added || !has(oldTaskbars, p);
    }

    if (removed && added) {
        return kPkClearAllMappings;  // A taskbar was replaced.
    }

    bool sameMonitors = oldMonitors.size() == newMonitors.size();
    for (size_t i = 0; sameMonitors && i < oldMonitors.size(); i++) {
        bool found = false;
        for (const auto& n : newMonitors) {
            found = found || n.monitor == oldMonitors[i].monitor;
        }

        sameMonitors = found;
    }

    if (sameMonitors && !removed && !added) {
        return kPkKeepAllMappings;  // Only resolutions or positions changed.
    }

    return kPkKeepPresentMappings;
}

// Whether size bytes at p are committed, readable memory (one page region).
inline bool PkIsReadable(const void* p, size_t size) {
    MEMORY_BASIC_INFORMATION mbi;
    if (!p || !VirtualQuery(p, &mbi, sizeof(mbi)) ||
        mbi.State != MEM_COMMIT ||
        (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) ||
        !(mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
                         PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
                         PAGE_EXECUTE_WRITECOPY))) {
        return false;
    }

    return (const BYTE*)p + size <=
           (const BYTE*)mbi.BaseAddress + mbi.RegionSize;
}

// Whether the pointer looks like a live COM interface (readable vtable with a
// readable first slot). An object which is still being constructed, or a
// layout this code doesn't know, is refused instead of being called through.
inline bool PkLooksLikeInterface(void* iface) {
    if (!PkIsReadable(iface, sizeof(void*))) {
        return false;
    }

    void** vtable = *(void***)iface;
    if (!PkIsReadable(vtable, sizeof(void*))) {
        return false;
    }

    return PkIsReadable(vtable[0], 1);
}

// The IUnknown stored at the given offset of a TaskbarHost object, or nullptr
// if the host isn't readable, the slot is empty (the taskbar is still being
// created: the host exists but its XAML element doesn't yet - calling through
// that null pointer crashed Explorer when a third monitor was connected) or
// the slot doesn't hold a live interface.
inline void* PkTaskbarElementFromHost(void* host, size_t offset) {
    if (!host || !PkIsReadable((const BYTE*)host + offset, sizeof(void*))) {
        return nullptr;
    }

    void* element = *(void**)((const BYTE*)host + offset);
    return element && PkLooksLikeInterface(element) ? element : nullptr;
}

// ===== PK-PURE-END =====

// ===== PK per-monitor taskbar height (mod level) =====

struct PkHeightConfig {
    int defaultHeight = 48;
    std::vector<PkMonitorOverride> overrides;
};

std::mutex g_pkConfigMutex;
PkHeightConfig g_pkConfig;  // Guarded by g_pkConfigMutex.

// Set once the first ApplySettings ran. The hooks pass values through until
// then (the original mod used g_taskbarHeight != 0 for this).
std::atomic<bool> g_heightActive;

// -1 while ApplySettings forces a refresh by reporting every height one pixel
// too small, so that a height which didn't change still gets laid out again.
std::atomic<int> g_heightDelta;

HWND FindCurrentProcessTaskbarWnd();

int PkStockHeight() {
    return g_originalTaskbarHeight ? g_originalTaskbarHeight : 48;
}

int PkClampHeight(int height) {
    if (height < 2) {
        height = 2;
    }

    return height;
}

PkHeightConfig PkGetConfig() {
    std::lock_guard<std::mutex> lock(g_pkConfigMutex);
    return g_pkConfig;
}

// Identity cache. Entries are validated against the live monitor rectangle and
// GDI name, and expire, so reconnected or swapped monitors are picked up.
struct PkIdentityCacheEntry {
    PkMonitorIdentity identity;
    ULONGLONG tick = 0;
};
std::mutex g_pkIdentityMutex;
std::unordered_map<HMONITOR, PkIdentityCacheEntry> g_pkIdentityCache;

// XAML root -> monitor memory (see PkMonitorFromXamlRoot).
PkMonitorCache g_pkRootCache;

// TaskbarConfiguration instance -> monitor (see PkLearnFromObject).
PkConfigMonitorMap g_pkConfigMap;

// SystemTraySecondaryController instance -> monitor (see PkLearnFromObject).
PkConfigMonitorMap g_pkSecTrayMap;

// Incremented whenever the identity-related caches are dropped, so entries of
// other caches can tell that they are stale.
std::atomic<unsigned> g_pkInvalidationGen;

// Notices monitors being connected, disconnected or rearranged (see
// PkCheckTopology).
void PkCheckTopology(bool force = false);

// Drops what the event makes stale (see PkInvalidationFor): the identity
// caches always, the learned object -> monitor mappings only when the monitors
// or the taskbar objects changed.
void PkInvalidate(PkInvalidationEvent event) {
    PkInvalidation what = PkInvalidationFor(event);
    if (what.identities) {
        g_pkInvalidationGen++;
        g_pkRootCache.Clear();
        std::lock_guard<std::mutex> lock(g_pkIdentityMutex);
        g_pkIdentityCache.clear();
    }

    if (what.learnedMappings) {
        g_pkConfigMap.Clear();
        g_pkSecTrayMap.Clear();
    }
}

bool PkGetIdentityCached(HMONITOR monitor, PkMonitorIdentity* out) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!monitor || !GetMonitorInfoW(monitor, &mi)) {
        return false;
    }

    ULONGLONG now = GetTickCount64();
    {
        std::lock_guard<std::mutex> lock(g_pkIdentityMutex);
        auto it = g_pkIdentityCache.find(monitor);
        if (it != g_pkIdentityCache.end() && now - it->second.tick < 5000 &&
            it->second.identity.gdiName == mi.szDevice &&
            EqualRect(&it->second.identity.rect, &mi.rcMonitor) &&
            it->second.identity.primary ==
                ((mi.dwFlags & MONITORINFOF_PRIMARY) != 0)) {
            *out = it->second.identity;
            return true;
        }
    }

    PkMonitorIdentity identity;
    if (!PkGetMonitorIdentity(monitor, &identity)) {
        return false;
    }

    if (!identity.devicePath.empty()) {
        std::lock_guard<std::mutex> lock(g_pkIdentityMutex);
        g_pkIdentityCache[monitor] = {identity, now};
    }

    *out = identity;
    return true;
}

// The height configured for the monitor, without the unload and refresh
// adjustments.
int PkConfiguredHeightForMonitor(HMONITOR monitor,
                                 int* matchedIndex = nullptr) {
    PkHeightConfig config = PkGetConfig();

    PkMonitorIdentity identity;
    if (!PkGetIdentityCached(monitor, &identity)) {
        Wh_Log(L"Error: can't identify monitor %p, using the default height",
               monitor);
        if (matchedIndex) {
            *matchedIndex = -1;
        }
        return config.defaultHeight;
    }

    return PkResolveHeight(config.overrides, identity, config.defaultHeight,
                           matchedIndex);
}

int PkDefaultHeight() {
    if (g_unloading) {
        return PkStockHeight();
    }

    return PkClampHeight(PkGetConfig().defaultHeight + g_heightDelta);
}

// The height to use for the monitor. who names the caller for diagnostics.
int PkHeightForMonitor(HMONITOR monitor, PCSTR who = "") {
    if (g_unloading) {
        return PkStockHeight();
    }

    if (!monitor) {
        return PkDefaultHeight();
    }

    int height =
        PkClampHeight(PkConfiguredHeightForMonitor(monitor) + g_heightDelta);

#ifdef PK_PROBE_ONLY
    // Shadow mode (diagnostic probe build): report what would be used, and
    // keep the taskbars at the default height everywhere, so nothing visible
    // changes compared to a single global height.
    {
        static std::mutex probeMutex;
        static std::unordered_map<std::string, int> probeCounts;
        char key[160];
        snprintf(key, sizeof(key), "%p|%s|%d", monitor, who, height);
        std::lock_guard<std::mutex> lock(probeMutex);
        int count = ++probeCounts[key];
        if (count <= 2 || count % 1000 == 0) {
            Wh_Log(L"[probe] %S: monitor=%p would use %d (shadow %d), call "
                   L"#%d",
                   who, monitor, height, PkDefaultHeight(), count);
        }
    }

    return PkDefaultHeight();
#else
    return height;
#endif
}

// Diagnostics counters per call site, so that a log shows how often every
// site resolved its monitor (live or from the cache) or fell back to the
// default, without logging every call. Each (site, outcome) pair logs its
// first occurrences and then every 500th (successful outcomes are only
// counted); PkLogStats prints the non-zero totals.
enum PkOutcome {
    kPkResolvedLive,
    kPkResolvedCache,
    kPkNoRoot,
    kPkNoResolver,
    kPkNoWindowMatch,
    kPkAmbiguousMatch,
    kPkUnscoped,
    kPkLearned,
    kPkLearnNone,
    kPkLearnAmbiguous,
    kPkLearnConflict,
    kPkReconCorrected,
    kPkReconMatched,
    kPkReconOther,
    kPkCalled,
    kPkValidOk,
    kPkValidMismatch,
    kPkOutcomeCount,
};

constexpr const char* kPkOutcomeNames[kPkOutcomeCount] = {
    "live",         "cache",        "no-xamlroot",
    "no-resolver",  "no-window",    "ambiguous",
    "unscoped",     "learned",      "learn-none",
    "learn-ambiguous", "learn-conflict", "recon-corrected",
    "recon-ok",     "recon-other",   "calls",
    "valid-ok",     "valid-mismatch",
};

constexpr bool PkOutcomeIsQuiet(PkOutcome outcome) {
    return outcome == kPkResolvedLive || outcome == kPkReconMatched ||
           outcome == kPkCalled;
}

std::mutex g_pkStatsMutex;
std::map<std::string, std::array<int, kPkOutcomeCount>> g_pkStats;

// Extra counters for the XAML root cache itself.
std::atomic<int> g_pkRootCachePuts;
std::atomic<int> g_pkRootCachePutFailures;

void PkNoteOutcome(PCSTR who, PkOutcome outcome) {
    int count;
    {
        std::lock_guard<std::mutex> lock(g_pkStatsMutex);
        auto& counts = g_pkStats[who ? who : ""];
        count = ++counts[outcome];
    }

    if (PkOutcomeIsQuiet(outcome)) {
        return;
    }

    if (count <= 3 || count % 500 == 0) {
        Wh_Log(L"[diag] %S: %S (count %d)%S", who ? who : "",
               kPkOutcomeNames[outcome], count,
               outcome == kPkUnscoped ? ", using the default height" : "");
    }
}

// Logs what a learned map holds, and whether it is consistent: each source
// must have found its reference at the same slot for every taskbar (the same
// structure), and every monitor must have its own object.
void PkLogMapValidation(PkConfigMonitorMap& map, PCSTR name) {
    auto entries = map.Snapshot();
    for (const auto& e : entries) {
        PkMonitorIdentity id;
        bool haveId = PkGetIdentityCached(e.monitor, &id);
        std::string slots;
        for (int s = 0; s < PkConfigMonitorMap::kMaxSources; s++) {
            if (e.sourceMask & (1u << s)) {
                char part[32];
                snprintf(part, sizeof(part), "%ssrc%d@%d",
                         slots.empty() ? "" : " ", s, e.slots[s]);
                slots += part;
            }
        }

        Wh_Log(L"[validate] %S: %p -> monitor %p (%s) sources=%d [%S]", name,
               e.config, e.monitor, haveId ? id.gdiName.c_str() : L"?",
               PkConfigMonitorMap::CountBits(e.sourceMask), slots.c_str());
    }

    for (int s = 0; s < PkConfigMonitorMap::kMaxSources; s++) {
        int first = -1;
        int seen = 0;
        bool consistent = true;
        for (const auto& e : entries) {
            if (!(e.sourceMask & (1u << s))) {
                continue;
            }

            seen++;
            if (first == -1) {
                first = e.slots[s];
            } else if (e.slots[s] != first) {
                consistent = false;
            }
        }

        if (seen >= 2) {
            Wh_Log(L"[validate] %S: source %d slot %s across %d taskbars", name,
                   s, consistent ? L"CONSISTENT" : L"INCONSISTENT", seen);
        }
    }
}

void PkLogStats() {
    std::lock_guard<std::mutex> lock(g_pkStatsMutex);
    for (const auto& [who, counts] : g_pkStats) {
        std::string line;
        for (int i = 0; i < kPkOutcomeCount; i++) {
            if (!counts[i]) {
                continue;
            }

            char part[64];
            snprintf(part, sizeof(part), "%s%s=%d", line.empty() ? "" : " ",
                     kPkOutcomeNames[i], counts[i]);
            line += part;
        }

        Wh_Log(L"[stats] %S: %S", who.c_str(), line.c_str());
    }

    Wh_Log(L"[stats] XAML root cache: size=%zu puts=%d put-failures=%d, "
           L"config map: size=%zu conflicts=%d",
           g_pkRootCache.Size(),
           g_pkRootCachePuts.load(), g_pkRootCachePutFailures.load(),
           g_pkConfigMap.Size(), g_pkConfigMap.Conflicts());
    PkLogMapValidation(g_pkConfigMap, "TaskbarConfiguration");
    PkLogMapValidation(g_pkSecTrayMap, "SystemTraySecondaryController");
}

#define PK_LOG_UNRESOLVED(who) PkNoteOutcome(who, kPkUnscoped)

// Tallies every unscoped call by caller (module + offset of the return
// address, at most 16 distinct callers): count, whether the learned map was
// still empty at the time, and the time since load of the first and last call.
// The first call of each caller is logged at once; the table is dumped with
// the statistics (PkLogUnscopedSummary).
struct PkUnscopedCaller {
    void* address;
    int total;
    int whileMapEmpty;
    ULONGLONG firstMs;
    ULONGLONG lastMs;
    std::string where;
};
std::mutex g_pkUnscopedMutex;
std::vector<PkUnscopedCaller> g_pkUnscopedCallers;
const ULONGLONG g_pkLoadTick = GetTickCount64();

std::string PkDescribeAddress(void* address) {
    HMODULE module = nullptr;
    WCHAR path[MAX_PATH] = L"?";
    char buffer[MAX_PATH + 40];
    if (GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                              GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          (PCWSTR)address, &module) &&
        GetModuleFileName(module, path, ARRAYSIZE(path))) {
        PCWSTR name = wcsrchr(path, L'\\');
        snprintf(buffer, sizeof(buffer), "%ls+0x%llX", name ? name + 1 : path,
                 (unsigned long long)((BYTE*)address - (BYTE*)module));
    } else {
        snprintf(buffer, sizeof(buffer), "%p", address);
    }
    return buffer;
}

void PkLogUnscopedCaller(PCSTR who, void* returnAddress) {
    bool mapEmpty = g_pkConfigMap.Size() == 0;
    ULONGLONG ms = GetTickCount64() - g_pkLoadTick;
    std::string firstWhere;
    {
        std::lock_guard<std::mutex> lock(g_pkUnscopedMutex);
        PkUnscopedCaller* entry = nullptr;
        for (auto& c : g_pkUnscopedCallers) {
            if (c.address == returnAddress) {
                entry = &c;
                break;
            }
        }

        if (!entry) {
            if (g_pkUnscopedCallers.size() >= 16) {
                return;
            }

            g_pkUnscopedCallers.push_back(
                {returnAddress, 0, 0, ms, ms, PkDescribeAddress(returnAddress)});
            entry = &g_pkUnscopedCallers.back();
            firstWhere = entry->where;
        }

        entry->total++;
        entry->lastMs = ms;
        if (mapEmpty) {
            entry->whileMapEmpty++;
        }
    }

    if (!firstWhere.empty()) {
        Wh_Log(L"[diag] %S called without monitor context from %S (%llu ms "
               L"after load, learned map %S)",
               who, firstWhere.c_str(), (unsigned long long)ms,
               mapEmpty ? "empty" : "populated");
    }
}

void PkLogUnscopedSummary() {
    std::lock_guard<std::mutex> lock(g_pkUnscopedMutex);
    for (const auto& c : g_pkUnscopedCallers) {
        Wh_Log(L"[unscoped] %S: %d call(s), %d while the learned map was "
               L"empty, first at %llu ms, last at %llu ms after load",
               c.where.c_str(), c.total, c.whileMapEmpty,
               (unsigned long long)c.firstMs, (unsigned long long)c.lastMs);
    }

    if (g_pkUnscopedCallers.empty()) {
        Wh_Log(L"[unscoped] none recorded");
    }
}

// For code that has no instance to identify the monitor from: uses the
// innermost scoped monitor context, else the default height.
int PkHeightForCurrentContext(PCSTR who) {
    HMONITOR monitor = PkCurrentContextMonitor();
    if (!monitor) {
        if (!g_unloading) {
            PK_LOG_UNRESOLVED(who);
        }
        return PkDefaultHeight();
    }

    return PkHeightForMonitor(monitor, who);
}

HMONITOR PkTaskbarWndMonitor(HWND hWnd) {
    HMONITOR monitor = (HMONITOR)GetProp(hWnd, L"TaskbarMonitor");
    if (monitor) {
        return monitor;
    }

    // Fall back to the monitor the window actually is on.
    monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL);
    if (monitor) {
        Wh_Log(L"TaskbarMonitor property missing for %08X, used window position",
               (DWORD)(DWORD_PTR)hWnd);
    }

    return monitor;
}

std::vector<HWND> PkSecondaryTaskbarWindows() {
    std::vector<HWND> result;
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowEx(nullptr, hWnd, L"Shell_SecondaryTrayWnd",
                                nullptr)) != nullptr) {
        DWORD processId = 0;
        if (GetWindowThreadProcessId(hWnd, &processId) &&
            processId == GetCurrentProcessId()) {
            result.push_back(hWnd);
        }
    }

    return result;
}

HMONITOR PkPrimaryTaskbarMonitor() {
    HWND hWnd = FindCurrentProcessTaskbarWnd();
    return hWnd ? PkTaskbarWndMonitor(hWnd) : nullptr;
}

// The secondary taskbar controllers exist only for secondary taskbars, so with
// exactly one secondary taskbar the instance can only belong to it. With any
// other count the monitor is unknown (never guessed).
HMONITOR PkSoleSecondaryTaskbarMonitor(PCSTR who) {
    auto windows = PkSecondaryTaskbarWindows();
    if (windows.size() != 1) {
        static std::atomic<int> logCount;
        if (++logCount <= 5) {
            Wh_Log(L"%S: %zu secondary taskbars, monitor unknown", who,
                   windows.size());
        }
        return nullptr;
    }

    return PkTaskbarWndMonitor(windows[0]);
}

// The monitor of a secondary taskbar's system tray controller: the one learned
// from the object which references it (PkLearnFromObject), else the sole
// secondary taskbar, else unknown. Never guessed with several secondary
// taskbars.
HMONITOR PkSecondaryTrayMonitor(void* controller, PCSTR who);

// Window <-> XAML root mapping, from taskbar.dll internals (the same approach
// as the "Taskbar tray system icon tweaks" mod). Without it, XAML elements
// can't be matched to a taskbar window and their monitor stays unknown.
void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
CTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

bool PkXamlRootResolverAvailable() {
    return CTaskBand_ITaskListWndSite_vftable &&
           CSecondaryTaskBand_ITaskListWndSite_vftable &&
           CTaskBand_GetTaskbarHost_Original &&
           CSecondaryTaskBand_GetTaskbarHost_Original &&
           TaskbarHost_FrameHeight_Original &&
           std__Ref_count_base__Decref_Original;
}

XamlRoot PkXamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    if (!taskbarHostSharedPtr[0]) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

    // 48:83EC 28 | sub rsp,28
    // 48:83C1 48 | add rcx,48
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        taskbarElementIUnknownOffset = b[7];
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
    }

    // A taskbar which is still being created (a monitor was just connected)
    // has a host but no XAML element yet: nothing to resolve then.
    auto* taskbarElementIUnknown = (IUnknown*)PkTaskbarElementFromHost(
        taskbarHostSharedPtr[0], taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    if (taskbarElementIUnknown) {
        taskbarElementIUnknown->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(taskbarElement));
    } else {
        static std::atomic<int> logCount;
        if (++logCount <= 5) {
            Wh_Log(L"A taskbar has no XAML element yet (still being created)");
        }
    }

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

// Must run on the taskbar UI thread.
XamlRoot PkGetTaskbarWndXamlRoot(HWND hWnd, bool secondary) {
    HWND hTaskSwWnd =
        secondary ? FindWindowEx(hWnd, nullptr, L"WorkerW", nullptr)
                  : (HWND)GetProp(hWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }

    void* vftable = secondary ? CSecondaryTaskBand_ITaskListWndSite_vftable
                              : CTaskBand_ITaskListWndSite_vftable;
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite != vftable; i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    (secondary ? CSecondaryTaskBand_GetTaskbarHost_Original
               : CTaskBand_GetTaskbarHost_Original)(taskBandForTaskListWndSite,
                                                    taskbarHostSharedPtr);

    return PkXamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

// The monitor of the taskbar window which hosts the XAML root, or nullptr if
// it can't be determined with certainty (no resolver, not on the taskbar
// thread, no or several windows match).

// Remembers the monitor of a XAML root while its object is alive, for lookups
// that can't be resolved live (the live result always wins).
void PkRememberRoot(XamlRoot const& root, HMONITOR monitor) {
    try {
        winrt::weak_ref<XamlRoot> weak(root);
        void* key = winrt::get_abi(root);
        g_pkRootCachePuts++;
        g_pkRootCache.Put(key, monitor, [weak, key]() {
            try {
                auto strong = weak.get();
                return strong && winrt::get_abi(strong) == key;
            } catch (...) {
                return false;
            }
        });
    } catch (...) {
        // Not weakly referenceable: nothing is remembered.
        g_pkRootCachePutFailures++;
    }
}

HMONITOR PkMonitorFromXamlRoot(XamlRoot const& root, PCSTR who) {
    if (!root) {
        PkNoteOutcome(who, kPkNoRoot);
        return nullptr;
    }

    if (!PkXamlRootResolverAvailable()) {
        PkNoteOutcome(who, kPkNoResolver);
        return nullptr;
    }

    struct Search {
        XamlRoot root;
        HMONITOR monitor = nullptr;
        int matches = 0;
        bool failed = false;
    } search{root};

    try {
        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND hWnd, LPARAM lParam) -> BOOL {
                auto& search = *reinterpret_cast<Search*>(lParam);

                WCHAR className[32];
                if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
                    return TRUE;
                }

                bool secondary;
                if (_wcsicmp(className, L"Shell_TrayWnd") == 0) {
                    secondary = false;
                } else if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") ==
                           0) {
                    secondary = true;
                } else {
                    return TRUE;
                }

                XamlRoot windowRoot = PkGetTaskbarWndXamlRoot(hWnd, secondary);
                if (!windowRoot) {
                    return TRUE;
                }

                // Every taskbar root found is remembered, so that one live
                // lookup also covers the other taskbars.
                HMONITOR windowMonitor = PkTaskbarWndMonitor(hWnd);
                if (windowMonitor) {
                    PkRememberRoot(windowRoot, windowMonitor);
                }

                if (windowRoot == search.root) {
                    search.matches++;
                    search.monitor = windowMonitor;
                }

                return TRUE;
            },
            reinterpret_cast<LPARAM>(&search));
    } catch (...) {
        Wh_Log(L"%S: error %08X while resolving the XAML root", who,
               (unsigned)winrt::to_hresult());
        search.failed = true;
    }

    if (!search.failed && search.matches == 1 && search.monitor) {
        PkNoteOutcome(who, kPkResolvedLive);
        return search.monitor;
    }

    // Not resolvable right now (or ambiguous): fall back to what was learned
    // earlier about this very same XAML root, if it is still the same object.
    if (search.matches <= 1) {
        HMONITOR cached = g_pkRootCache.Get(winrt::get_abi(root));
        if (cached) {
            PkNoteOutcome(who, kPkResolvedCache);
            return cached;
        }
    }

    PkNoteOutcome(who, search.matches > 1 ? kPkAmbiguousMatch
                                          : kPkNoWindowMatch);
    return nullptr;
}

HMONITOR PkMonitorFromElement(FrameworkElement const& element, PCSTR who) {
    try {
        return PkMonitorFromXamlRoot(element.XamlRoot(), who);
    } catch (...) {
        Wh_Log(L"%S: error %08X while reading XamlRoot", who,
               (unsigned)winrt::to_hresult());
        return nullptr;
    }
}

// ===== PK per-monitor icon sizes and button widths =====

PkSizeSet PkDefaultSizes() {
    return {g_settings.iconSize, g_settings.taskbarButtonWidth,
            g_settings.iconSizeSmall, g_settings.taskbarButtonWidthSmall};
}

// The sizes configured for the monitor, without the unload adjustments.
PkSizeSet PkConfiguredSizesForMonitor(HMONITOR monitor,
                                      int* matchedIndex = nullptr) {
    PkSizeSet defaults = PkDefaultSizes();
    PkMonitorIdentity identity;
    if (!monitor || !PkGetIdentityCached(monitor, &identity)) {
        if (matchedIndex) {
            *matchedIndex = -1;
        }
        return defaults;
    }

    PkHeightConfig config = PkGetConfig();
    int height = PkResolveHeight(config.overrides, identity,
                                 config.defaultHeight, nullptr);
    return PkResolveSizes(config.overrides, identity, defaults,
                          config.defaultHeight, height, matchedIndex);
}

// The sizes for a monitor; an unknown monitor (null) gets the defaults and is
// counted as unresolved for the call site named by who. In the diagnostic
// probe (shadow mode) the defaults are always used and only logged.
PkSizeSet PkSizesForMonitor(HMONITOR monitor, PCSTR who) {
    PkSizeSet defaults = PkDefaultSizes();
    if (!monitor) {
        PkNoteOutcome(who, kPkUnscoped);
        return defaults;
    }

    PkSizeSet sizes = PkConfiguredSizesForMonitor(monitor);
    PkNoteOutcome(who, kPkResolvedLive);

#ifdef PK_PROBE_ONLY
    static std::mutex probeMutex;
    static std::unordered_map<std::string, int> probeCounts;
    char key[160];
    snprintf(key, sizeof(key), "%p|%s", monitor, who);
    std::lock_guard<std::mutex> lock(probeMutex);
    int count = ++probeCounts[key];
    if (count <= 2 || count % 1000 == 0) {
        Wh_Log(L"[probe] %S: monitor=%p would use sizes %d/%d/%d/%d, call #%d",
               who, monitor, sizes.icon, sizes.button, sizes.iconSmall,
               sizes.buttonSmall, count);
    }

    return defaults;
#else
    return sizes;
#endif
}

// For a TaskbarConfiguration instance: its monitor is the trusted learned one.
PkSizeSet PkSizesForConfig(void* config, PCSTR who) {
    return PkSizesForMonitor(config ? g_pkConfigMap.Get(config, 2) : nullptr,
                             who);
}

PkSizeSet PkSizesForElement(FrameworkElement const& element, PCSTR who) {
    return PkSizesForMonitor(PkMonitorFromElement(element, who), who);
}

// pThis is the implementation object of a TaskListButton; its ITaskListButton
// interface (also the one answering QueryInterface for the base classes) sits
// at +0x18, which the produce<> thunks of this class confirm (they subtract
// 0x18 to get from the interface to the object).
PkSizeSet PkSizesForTaskListButton(void* pThis, PCSTR who) {
    FrameworkElement element = nullptr;
    if (pThis && !PkLooksLikeInterface((IUnknown*)pThis + 3)) {
        static std::atomic<int> logCount;
        if (++logCount <= 5) {
            Wh_Log(L"%S: TaskListButton %p is not (yet) a usable COM object",
                   who, pThis);
        }
    } else if (pThis) {
        try {
            ((IUnknown*)pThis + 3)
                ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                 winrt::put_abi(element));
        } catch (...) {
            element = nullptr;
        }
    }

    if (!element) {
        PkNoteOutcome(who, kPkNoRoot);
        return PkDefaultSizes();
    }

    return PkSizesForElement(element, who);
}

// Objects which are per taskbar but have no frame in sight when their hooks
// run: TaskbarConfiguration instances (UpdateFrameSize) and the system tray
// controller of a secondary taskbar. Their monitor is learned from an object
// which does know its monitor (a taskbar frame, or the taskbar controller) and
// whose memory references exactly one known instance of a kind: that instance
// belongs to the same taskbar. None or several referenced = nothing learned
// (never guessed). Works for any number of taskbars.
std::mutex g_pkKnownMutex;
std::vector<void*> g_pkKnownConfigs;   // At most 16, oldest dropped.
std::vector<void*> g_pkKnownSecTrays;  // At most 16, oldest dropped.
std::unordered_map<void*, ULONGLONG> g_pkLearnTick;

void PkNoteKnown(std::vector<void*>& list, void* object) {
    std::lock_guard<std::mutex> lock(g_pkKnownMutex);
    if (std::find(list.begin(), list.end(), object) != list.end()) {
        return;
    }

    if (list.size() >= 16) {
        list.erase(list.begin());
    }

    list.push_back(object);
}

void PkNoteKnownConfig(void* config) {
    PkNoteKnown(g_pkKnownConfigs, config);
}

void PkNoteKnownSecTray(void* controller) {
    PkNoteKnown(g_pkKnownSecTrays, controller);
}

void PkLearnKind(const std::vector<const void*>& slots,
                 const std::vector<void*>& candidates,
                 PkConfigMonitorMap& map,
                 HMONITOR monitor,
                 PCSTR kind,
                 int source,
                 void* object,
                 PCSTR who) {
    if (candidates.empty()) {
        return;
    }

    void* found = nullptr;
    size_t slotIndex = 0;
    int result = PkFindUniqueRef(slots, candidates, &found, &slotIndex);
    if (result == 0) {
        PkNoteOutcome(kind, kPkLearnNone);
        return;
    }

    if (result == 2) {
        PkNoteOutcome(kind, kPkLearnAmbiguous);
        return;
    }

    if (!map.Learn(found, monitor, source, static_cast<int>(slotIndex))) {
        PkNoteOutcome(kind, kPkLearnConflict);
        return;
    }

    static std::atomic<int> logCount;
    if (++logCount <= 24) {
        Wh_Log(L"[diag] %S: source %d object %p references %S %p at +0x%zX, "
               L"monitor %p",
               who, source,
               object, kind, found, slotIndex * sizeof(void*), monitor);
    }

    PkNoteOutcome(kind, kPkLearned);
}

// object is a taskbar frame implementation or a taskbar controller whose
// monitor is known. Throttled to once per second per object, as it is
// scanned.
void PkLearnFromObject(void* object, HMONITOR monitor, PCSTR who, int source) {
    if (!object || !monitor || g_unloading) {
        return;
    }

    std::vector<void*> configs;
    std::vector<void*> secTrays;
    {
        std::lock_guard<std::mutex> lock(g_pkKnownMutex);
        ULONGLONG now = GetTickCount64();
        auto& last = g_pkLearnTick[object];
        if (last && now - last < 1000) {
            return;
        }

        last = now;
        if (g_pkLearnTick.size() > 64) {
            g_pkLearnTick.clear();
        }

        configs = g_pkKnownConfigs;
        secTrays = g_pkKnownSecTrays;
    }

    if (configs.empty() && secTrays.empty()) {
        return;
    }

    std::vector<const void*> slots;
    if (!PkCollectSlots(object, 0x800, &slots)) {
        PkNoteOutcome("PkLearnFromObject", kPkLearnNone);
        return;
    }

    PkLearnKind(slots, configs, g_pkConfigMap, monitor, "TaskbarConfiguration",
                source,
                object, who);
    PkLearnKind(slots, secTrays, g_pkSecTrayMap, monitor,
                "SystemTraySecondaryController", source, object, who);
}

HMONITOR PkSecondaryTrayMonitor(void* controller, PCSTR who) {
    PkNoteKnownSecTray(controller);

    // Trusted only once several different objects agree on it.
    HMONITOR monitor = g_pkSecTrayMap.Get(controller, 2);

    // With exactly one secondary taskbar its monitor is certain, which checks
    // what was learned (anything learned, even from one source).
    static std::atomic<int> validateCount;
    HMONITOR learned = g_pkSecTrayMap.Get(controller, 1);
    if (learned && (validateCount++ % 20) == 0) {
        auto windows = PkSecondaryTaskbarWindows();
        if (windows.size() == 1) {
            HMONITOR sole = PkTaskbarWndMonitor(windows[0]);
            PkNoteOutcome("SystemTraySecondaryController",
                          sole == learned ? kPkValidOk : kPkValidMismatch);
        }
    }

    if (monitor) {
        PkNoteOutcome(who, kPkResolvedCache);
        return monitor;
    }

    return PkSoleSecondaryTaskbarMonitor(who);
}

// The monitor of a TaskbarFrame implementation object (the "this" of its
// methods), found through the configuration it references: a frame whose
// memory references exactly one configuration with a trusted monitor belongs
// to that monitor. It is trusted only after two scans, at least a second
// apart, found the same monitor, so a one-off match is never used.
struct PkFrameImplEntry {
    HMONITOR monitor = nullptr;
    ULONGLONG tick = 0;
    unsigned generation = 0;
    bool confirmed = false;
};
std::unordered_map<void*, PkFrameImplEntry> g_pkFrameImplMonitor;

HMONITOR PkMonitorForFrameImpl(void* frameImpl, PCSTR who) {
    if (!frameImpl || g_unloading) {
        return nullptr;
    }

    ULONGLONG now = GetTickCount64();
    PkFrameImplEntry previous;
    {
        std::lock_guard<std::mutex> lock(g_pkKnownMutex);
        auto it = g_pkFrameImplMonitor.find(frameImpl);
        if (it != g_pkFrameImplMonitor.end() &&
            it->second.generation == g_pkInvalidationGen) {
            previous = it->second;
            if (now - previous.tick < 1000) {
                return previous.confirmed ? previous.monitor : nullptr;
            }
        }
    }

    // Only configurations trusted by several sources are considered.
    std::vector<void*> trusted = g_pkConfigMap.Keys(2);
    if (trusted.empty()) {
        PkNoteOutcome(who, kPkNoWindowMatch);
        return nullptr;
    }

    HMONITOR monitor = nullptr;
    std::vector<const void*> slots;
    void* config = nullptr;
    size_t slotIndex = 0;
    if (PkCollectSlots(frameImpl, 0x800, &slots)) {
        int result = PkFindUniqueRef(slots, trusted, &config, &slotIndex);
        if (result == 1) {
            monitor = g_pkConfigMap.Get(config, 2);
            static std::atomic<int> logCount;
            if (monitor && ++logCount <= 6) {
                Wh_Log(L"[diag] %S: frame %p references trusted configuration "
                       L"%p at +0x%zX, monitor %p",
                       who, frameImpl, config, slotIndex * sizeof(void*),
                       monitor);
            }
        } else if (result == 2) {
            PkNoteOutcome(who, kPkAmbiguousMatch);
        }
    }

    PkFrameImplEntry entry;
    entry.monitor = monitor;
    entry.tick = now;
    entry.generation = g_pkInvalidationGen.load();
    entry.confirmed = monitor && previous.monitor == monitor;
    {
        std::lock_guard<std::mutex> lock(g_pkKnownMutex);
        if (g_pkFrameImplMonitor.size() > 64) {
            g_pkFrameImplMonitor.clear();
        }

        g_pkFrameImplMonitor[frameImpl] = entry;
    }

    PkNoteOutcome(who, entry.confirmed ? kPkResolvedCache : kPkNoWindowMatch);
    return entry.confirmed ? monitor : nullptr;
}

int PkHeightForElement(FrameworkElement const& element, PCSTR who) {
    HMONITOR monitor = PkMonitorFromElement(element, who);
    if (!monitor) {
        if (!g_unloading) {
            PK_LOG_UNRESOLVED(who);
        }
        return PkDefaultHeight();
    }

    return PkHeightForMonitor(monitor, who);
}

BOOL CALLBACK PkLogMonitorsProc(HMONITOR monitor, HDC, LPRECT, LPARAM) {
    PkMonitorIdentity identity;
    if (!PkGetIdentityCached(monitor, &identity)) {
        return TRUE;
    }

    UINT dpiX = 0;
    UINT dpiY = 0;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);

    int matchedIndex = -1;
    int height = PkConfiguredHeightForMonitor(monitor, &matchedIndex);
    PkSizeSet sizes = PkConfiguredSizesForMonitor(monitor);
    Wh_Log(L"Monitor %p: gdi=%s primary=%d size=%ldx%ld dpi=%u height=%d "
           L"sizes=%d/%d/%d/%d (%s) stable=%d name=%s id=%s",
           monitor, identity.gdiName.c_str(), identity.primary,
           identity.rect.right - identity.rect.left,
           identity.rect.bottom - identity.rect.top, dpiY, height,
           sizes.icon, sizes.button, sizes.iconSmall, sizes.buttonSmall,
           matchedIndex >= 0 ? L"override" : L"default", identity.stable,
           identity.friendlyName.empty() ? L"(none)"
                                         : identity.friendlyName.c_str(),
           identity.devicePath.empty() ? L"(unavailable)"
                                       : identity.devicePath.c_str());
    return TRUE;
}

void PkLogMonitors() {
    EnumDisplayMonitors(nullptr, nullptr, PkLogMonitorsProc, 0);
    Wh_Log(L"XAML root resolver available: %d, secondary taskbars: %zu",
           PkXamlRootResolverAvailable(), PkSecondaryTaskbarWindows().size());
    PkLogStats();
    PkLogUnscopedSummary();
}

// Called often, checks at most once per second (always, when forced) whether
// the set of monitors (handles and rectangles) or the set of taskbar windows
// changed. If so, everything learned about monitors and taskbars is dropped
// (it is learned again as the taskbars are used), and the new monitors are
// logged. Ordinary settings changes do not drop the learned mappings. Any
// number of monitors is supported; a monitor without a matching override
// simply uses the default height.
void PkCheckTopology(bool force) {
    static std::mutex mutex;
    static std::vector<PkTopologyEntry> last;
    static std::vector<void*> lastTaskbars;
    static HMONITOR lastPrimary = nullptr;
    static bool haveLast = false;
    static ULONGLONG lastCheck = 0;

    ULONGLONG now = GetTickCount64();
    {
        std::lock_guard<std::mutex> lock(mutex);
        if (!force && lastCheck && now - lastCheck < 1000) {
            return;
        }

        lastCheck = now;
    }

    std::vector<PkTopologyEntry> current;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR monitor, HDC, LPRECT rect, LPARAM lParam) -> BOOL {
            auto* v = reinterpret_cast<std::vector<PkTopologyEntry>*>(lParam);
            v->push_back({monitor, *rect});
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&current));

    std::vector<void*> taskbars;
    if (HWND primary = FindCurrentProcessTaskbarWnd()) {
        taskbars.push_back(primary);
    }

    for (HWND secondary : PkSecondaryTaskbarWindows()) {
        taskbars.push_back(secondary);
    }

    HMONITOR primary = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);

    bool monitorsChanged;
    bool taskbarsChanged;
    PkMappingAction action;
    {
        std::lock_guard<std::mutex> lock(mutex);
        monitorsChanged = haveLast && !PkTopologyEqual(last, current);
        taskbarsChanged = haveLast && !PkWindowSetEqual(lastTaskbars, taskbars);
        action = haveLast ? PkMappingActionFor(last, current, lastPrimary,
                                               primary, lastTaskbars, taskbars)
                          : kPkClearAllMappings;
        last = current;
        lastTaskbars = taskbars;
        lastPrimary = primary;
        haveLast = true;
    }

    if (!monitorsChanged && !taskbarsChanged) {
        return;
    }

    if (monitorsChanged) {
        Wh_Log(L"[diag] Monitors changed: now %zu monitor(s)", current.size());
    } else {
        Wh_Log(L"[diag] Taskbar windows changed: now %zu taskbar(s)",
               taskbars.size());
    }

    if (action == kPkClearAllMappings) {
        Wh_Log(L"[diag] Learned mappings: all dropped");
        PkInvalidate(monitorsChanged ? kPkEventMonitorsChanged
                                     : kPkEventTaskbarsChanged);
    } else {
        // The identities are stale either way; the learned mappings of the
        // monitors which are still connected stay valid.
        PkInvalidate(kPkEventDisplaySetting);
        if (action == kPkKeepPresentMappings) {
            std::vector<HMONITOR> present;
            for (const auto& entry : current) {
                present.push_back(entry.monitor);
            }

            size_t dropped = g_pkConfigMap.RetainMonitors(present) +
                             g_pkSecTrayMap.RetainMonitors(present);
            Wh_Log(L"[diag] Learned mappings: kept those of connected "
                   L"monitors (%zu dropped)",
                   dropped);
        } else {
            Wh_Log(L"[diag] Learned mappings: all kept");
        }
    }

    if (monitorsChanged) {
        PkLogMonitors();
    }
}

bool IsVerticalTaskbar() {
    APPBARDATA appBarData = {
        .cbSize = sizeof(APPBARDATA),
    };
    if (!SHAppBarMessage(ABM_GETTASKBARPOS, &appBarData)) {
        Wh_Log(L"SHAppBarMessage(ABM_GETTASKBARPOS) failed");
        return false;
    }

    return appBarData.uEdge == ABE_LEFT || appBarData.uEdge == ABE_RIGHT;
}

void OverrideResourceDirectoryLookup(
    PCSTR sourceFunctionName,
    const winrt::Windows::Foundation::IInspectable* key,
    winrt::Windows::Foundation::IInspectable* value) {
    if (g_unloading) {
        return;
    }

    const auto keyString = key->try_as<winrt::hstring>();
    if (!keyString) {
        return;
    }

    double newValueDouble;
    if (*keyString == L"MediumTaskbarButtonExtent") {
        newValueDouble = g_settings.taskbarButtonWidth;
    } else if (*keyString == L"SmallTaskbarButtonExtent") {
        newValueDouble = g_settings.taskbarButtonWidthSmall;
    } else {
        return;
    }

    const auto valueDouble = value->try_as<double>();
    if (!valueDouble) {
        return;
    }

    if (newValueDouble != *valueDouble) {
        Wh_Log(L"[%S] Overriding value %s: %f->%f", sourceFunctionName,
               keyString->c_str(), *valueDouble, newValueDouble);
        *value = winrt::box_value(newValueDouble);
    }
}

using ResourceDictionary_Lookup_TaskbarView_t =
    winrt::Windows::Foundation::IInspectable*(
        WINAPI*)(void* pThis,
                 void** result,
                 winrt::Windows::Foundation::IInspectable* key);
ResourceDictionary_Lookup_TaskbarView_t
    ResourceDictionary_Lookup_TaskbarView_Original;
winrt::Windows::Foundation::IInspectable* WINAPI
ResourceDictionary_Lookup_TaskbarView_Hook(
    void* pThis,
    void** result,
    winrt::Windows::Foundation::IInspectable* key) {
    // Wh_Log(L">");

    auto ret =
        ResourceDictionary_Lookup_TaskbarView_Original(pThis, result, key);
    if (!*ret) {
        return ret;
    }

    OverrideResourceDirectoryLookup(__FUNCTION__, key, ret);

    return ret;
}

using ResourceDictionary_Lookup_SearchUxUi_t =
    winrt::Windows::Foundation::IInspectable*(
        WINAPI*)(void* pThis,
                 void** result,
                 winrt::Windows::Foundation::IInspectable* key);
ResourceDictionary_Lookup_SearchUxUi_t
    ResourceDictionary_Lookup_SearchUxUi_Original;
winrt::Windows::Foundation::IInspectable* WINAPI
ResourceDictionary_Lookup_SearchUxUi_Hook(
    void* pThis,
    void** result,
    winrt::Windows::Foundation::IInspectable* key) {
    // Wh_Log(L">");

    auto ret =
        ResourceDictionary_Lookup_SearchUxUi_Original(pThis, result, key);
    if (!*ret) {
        return ret;
    }

    OverrideResourceDirectoryLookup(__FUNCTION__, key, ret);

    return ret;
}

using IconUtils_GetIconSize_t = void(WINAPI*)(bool isSmall,
                                              int type,
                                              SIZE* size);
IconUtils_GetIconSize_t IconUtils_GetIconSize_Original;
void WINAPI IconUtils_GetIconSize_Hook(bool isSmall, int type, SIZE* size) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();

    if (g_hasDynamicIconScaling) {
        IconUtils_GetIconSize_Original(isSmall, type, size);
        return;
    }

    IconUtils_GetIconSize_Original(isSmall, type, size);

    if (!g_unloading && !isSmall) {
        size->cx = MulDiv(size->cx, g_settings.iconSize, 24);
        size->cy = MulDiv(size->cy, g_settings.iconSize, 24);
    }
}

using IconContainer_IsStorageRecreationRequired_t = bool(WINAPI*)(void* pThis,
                                                                  void* param1,
                                                                  int flags);
IconContainer_IsStorageRecreationRequired_t
    IconContainer_IsStorageRecreationRequired_Original;
bool WINAPI IconContainer_IsStorageRecreationRequired_Hook(void* pThis,
                                                           void* param1,
                                                           int flags) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();

    if (g_hasDynamicIconScaling) {
        return IconContainer_IsStorageRecreationRequired_Original(pThis, param1,
                                                                  flags);
    }

    if (g_applyingSettings) {
        return true;
    }

    return IconContainer_IsStorageRecreationRequired_Original(pThis, param1,
                                                              flags);
}

using TrayUI_GetMinSize_t = void(WINAPI*)(void* pThis,
                                          HMONITOR monitor,
                                          SIZE* size);
TrayUI_GetMinSize_t TrayUI_GetMinSize_Original;
void WINAPI TrayUI_GetMinSize_Hook(void* pThis, HMONITOR monitor, SIZE* size) {
    Wh_Log(L">");

    if (g_heightActive && !g_unloading) {
        PkCheckTopology();
    }

    TrayUI_GetMinSize_Original(pThis, monitor, size);

    // Reassign min height to fix displaced secondary taskbar when auto-hide is
    // enabled.
    // The monitor is given directly, so this is the reliable per-monitor path.
    if (!IsVerticalTaskbar() && g_heightActive) {
        UINT dpiX = 0;
        UINT dpiY = 0;
        GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);

        size->cy = MulDiv(PkHeightForMonitor(monitor, __FUNCTION__), dpiY, 96);
    }
}

using CIconLoadingFunctions_GetClassLongPtrW_t = ULONG_PTR(WINAPI*)(void* pThis,
                                                                    HWND hWnd,
                                                                    int nIndex);
CIconLoadingFunctions_GetClassLongPtrW_t
    CIconLoadingFunctions_GetClassLongPtrW_Original;
ULONG_PTR WINAPI CIconLoadingFunctions_GetClassLongPtrW_Hook(void* pThis,
                                                             HWND hWnd,
                                                             int nIndex) {
    Wh_Log(L"> hasDynamicIconScaling=%d, nIndex=%d", g_hasDynamicIconScaling,
           nIndex);

    if (g_hasDynamicIconScaling) {
        return CIconLoadingFunctions_GetClassLongPtrW_Original(pThis, hWnd,
                                                               nIndex);
    }

    if (!g_unloading && nIndex == GCLP_HICON && g_settings.iconSize <= 16) {
        nIndex = GCLP_HICONSM;
    }

    ULONG_PTR ret =
        CIconLoadingFunctions_GetClassLongPtrW_Original(pThis, hWnd, nIndex);

    return ret;
}

using CIconLoadingFunctions_SendMessageCallbackW_t =
    BOOL(WINAPI*)(void* pThis,
                  HWND hWnd,
                  UINT Msg,
                  WPARAM wParam,
                  LPARAM lParam,
                  SENDASYNCPROC lpResultCallBack,
                  ULONG_PTR dwData);
CIconLoadingFunctions_SendMessageCallbackW_t
    CIconLoadingFunctions_SendMessageCallbackW_Original;
BOOL WINAPI
CIconLoadingFunctions_SendMessageCallbackW_Hook(void* pThis,
                                                HWND hWnd,
                                                UINT Msg,
                                                WPARAM wParam,
                                                LPARAM lParam,
                                                SENDASYNCPROC lpResultCallBack,
                                                ULONG_PTR dwData) {
    Wh_Log(L"> hasDynamicIconScaling=%d, Msg=%u, wParam=%zu, lParam=%zu",
           g_hasDynamicIconScaling, Msg, wParam, lParam);

    if (g_hasDynamicIconScaling) {
        return CIconLoadingFunctions_SendMessageCallbackW_Original(
            pThis, hWnd, Msg, wParam, lParam, lpResultCallBack, dwData);
    }

    if (!g_unloading && Msg == WM_GETICON && wParam == ICON_BIG &&
        g_settings.iconSize <= 16) {
        wParam = ICON_SMALL2;
    }

    BOOL ret = CIconLoadingFunctions_SendMessageCallbackW_Original(
        pThis, hWnd, Msg, wParam, lParam, lpResultCallBack, dwData);

    return ret;
}

using ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_t =
    void(WINAPI*)(void* pThis);
ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_t
    ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original;
void WINAPI ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (g_hasDynamicIconScaling) {
        ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original(pThis);
        return;
    }

    g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId =
        GetCurrentThreadId();

    ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original(pThis);

    g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId = 0;
}

using TrayUI__StuckTrayChange_t = void(WINAPI*)(void* pThis);
TrayUI__StuckTrayChange_t TrayUI__StuckTrayChange_Original;

using TrayUI__HandleSettingChange_t = void(WINAPI*)(void* pThis,
                                                    void* param1,
                                                    void* param2,
                                                    void* param3,
                                                    void* param4);
TrayUI__HandleSettingChange_t TrayUI__HandleSettingChange_Original;
void WINAPI TrayUI__HandleSettingChange_Hook(void* pThis,
                                             void* param1,
                                             void* param2,
                                             void* param3,
                                             void* param4) {
    Wh_Log(L">");

    // Display or DPI changes arrive as setting changes, so drop the monitor
    // identities which may be stale.
    PkInvalidate(kPkEventDisplaySetting);
    PkCheckTopology(true);

    TrayUI__HandleSettingChange_Original(pThis, param1, param2, param3, param4);

    if (g_applyingSettings) {
        TrayUI__StuckTrayChange_Original(pThis);
    }
}

using TaskListItemViewModel_GetIconHeight_t = int(WINAPI*)(void* pThis,
                                                           void* param1,
                                                           double* iconHeight);
TaskListItemViewModel_GetIconHeight_t
    TaskListItemViewModel_GetIconHeight_Original;
int WINAPI TaskListItemViewModel_GetIconHeight_Hook(void* pThis,
                                                    void* param1,
                                                    double* iconHeight) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();

    if (g_hasDynamicIconScaling) {
        return TaskListItemViewModel_GetIconHeight_Original(pThis, param1,
                                                            iconHeight);
    }

    int ret =
        TaskListItemViewModel_GetIconHeight_Original(pThis, param1, iconHeight);

    if (!g_unloading) {
        *iconHeight = g_settings.iconSize;
    }

    return ret;
}

using TaskListGroupViewModel_GetIconHeight_t = int(WINAPI*)(void* pThis,
                                                            void* param1,
                                                            double* iconHeight);
TaskListGroupViewModel_GetIconHeight_t
    TaskListGroupViewModel_GetIconHeight_Original;
int WINAPI TaskListGroupViewModel_GetIconHeight_Hook(void* pThis,
                                                     void* param1,
                                                     double* iconHeight) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (g_hasDynamicIconScaling) {
        return TaskListGroupViewModel_GetIconHeight_Original(pThis, param1,
                                                             iconHeight);
    }

    int ret = TaskListGroupViewModel_GetIconHeight_Original(pThis, param1,
                                                            iconHeight);

    if (!g_unloading) {
        *iconHeight = g_settings.iconSize;
    }

    return ret;
}

using TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_t =
    double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_t
    TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Hook(
    int enumTaskbarSize) {
    Wh_Log(L"> hasDynamicIconScaling=%d, enumTaskbarSize=%d",
           g_hasDynamicIconScaling, enumTaskbarSize);

    // Even if the feature flag is enabled, the feature may not be actually
    // enabled for some reason. Handle this here by resetting the flag.
    if (g_hasDynamicIconScaling) {
        Wh_Log(L"Setting hasDynamicIconScaling to false");
        g_hasDynamicIconScaling = false;
    }

    if (!g_unloading && (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_settings.iconSize;
    }

    return TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original(
        enumTaskbarSize);
}

using TaskbarConfiguration_GetIconHeightInViewPixels_double_t =
    double(WINAPI*)(double baseHeight);
TaskbarConfiguration_GetIconHeightInViewPixels_double_t
    TaskbarConfiguration_GetIconHeightInViewPixels_double_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_double_Hook(double baseHeight) {
    Wh_Log(L"> hasDynamicIconScaling=%d, baseHeight=%f",
           g_hasDynamicIconScaling, baseHeight);

    // Even if the feature flag is enabled, the feature may not be actually
    // enabled for some reason. Handle this here by resetting the flag.
    if (g_hasDynamicIconScaling) {
        Wh_Log(L"Setting hasDynamicIconScaling to false");
        g_hasDynamicIconScaling = false;
    }

    if (!g_unloading) {
        return g_settings.iconSize;
    }

    return TaskbarConfiguration_GetIconHeightInViewPixels_double_Original(
        baseHeight);
}

// TaskbarFrame::GetMetrics uses the icon height only to pick a posture button
// extent, so it gets the stock height, which also tells the GetMetrics hook
// which extent was picked.
thread_local bool g_inTaskbarFrame_GetMetrics;
thread_local std::optional<double> g_TaskbarFrame_GetMetrics_iconHeight;
thread_local void* g_TaskbarFrame_GetMetrics_config;

using TaskbarConfiguration_GetIconHeightInViewPixels_method_t =
    double(WINAPI*)(void* pThis);
TaskbarConfiguration_GetIconHeightInViewPixels_method_t
    TaskbarConfiguration_GetIconHeightInViewPixels_method_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_method_Hook(void* pThis) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();

    double iconSize =
        TaskbarConfiguration_GetIconHeightInViewPixels_method_Original(pThis);

    // Stock heights tell the postures apart: 16 small, 24 medium, 32 tablet.
    // The customized heights can't, they may be equal.
    g_smallIconSize = iconSize <= 16;

    if (g_inTaskbarFrame_GetMetrics) {
        g_TaskbarFrame_GetMetrics_iconHeight = iconSize;
        g_TaskbarFrame_GetMetrics_config = pThis;
        return iconSize;
    }

    if (!g_unloading) {
        PkSizeSet sizes = PkSizesForConfig(pThis, __FUNCTION__);
        return iconSize <= 16 ? sizes.iconSmall : sizes.icon;
    }

    return iconSize;
}

using TaskListButton_IconHeight_t = void(WINAPI*)(void* pThis, double height);
TaskListButton_IconHeight_t TaskListButton_IconHeight_Original;

size_t GetIconHeightOffset() {
    static size_t iconHeightOffset = []() -> size_t {
        if (!TaskListButton_IconHeight_Original) {
            Wh_Log(L"Error: TaskListButton_IconHeight_Original is null");
            return 0;
        }

        size_t offset =
#if defined(_M_X64)
            OffsetFromAssemblyRegex(
                (void*)TaskListButton_IconHeight_Original, 0,
                std::regex(R"(movsd xmm\d+, qword ptr \[rcx\+0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#elif defined(_M_ARM64)
            OffsetFromAssemblyRegex(
                (void*)TaskListButton_IconHeight_Original, 0,
                std::regex(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"iconHeightOffset=0x%X", offset);
        return offset > 0xFFFF ? 0 : offset;
    }();

    return iconHeightOffset;
}

void TaskListButton_IconHeight_InitOffsets() {
    GetIconHeightOffset();
}

// A property accessor of a C++/WinRT interface is a generic "use a fixed vtable
// slot" thunk, which the linker folds with the identical accessors of unrelated
// interfaces, so a hook on one of them is called for all of them and has to
// confirm what it was called on. pThis is a C++/WinRT wrapper, so it points at
// the ABI interface pointer, and WinRT interfaces are IInspectable derived.
bool IsRuntimeClass(void* pThis, std::wstring_view className) {
    void* abi = pThis ? *(void**)pThis : nullptr;
    if (!abi) {
        return false;
    }

    // Keyed by vtable, so the class name is queried once per interface.
    static std::mutex mutex;
    static std::unordered_map<void*, winrt::hstring> cache;

    std::lock_guard<std::mutex> guard(mutex);

    auto [it, inserted] = cache.try_emplace(*(void**)abi);
    if (inserted) {
        try {
            it->second = winrt::get_class_name(
                *reinterpret_cast<winrt::Windows::Foundation::IInspectable*>(
                    pThis));
            Wh_Log(L"%s", it->second.c_str());
        } catch (const winrt::hresult_error& ex) {
            Wh_Log(L"Error %08X: %s", ex.code().value, ex.message().c_str());
        }
    }

    return it->second == className;
}

// Newer C++/WinRT versions call property setters through consume_general, which
// is passed the ABI method as a pointer to a member function, i.e. a thunk
// which loads the method from the vtable. Returns the thunk's vtable offset.
size_t GetVcallThunkVtableOffset(void* thunk) {
#if defined(_M_X64)
    // mov rax, [rcx]
    // mov rax, [rax+0x90]
    static const std::regex regex(R"(mov \w+, \[\w+\+0x([0-9a-f]+)\])",
                                  std::regex_constants::icase);
#elif defined(_M_ARM64)
    // ldr x16, [x0]
    // ldr x16, [x16, #0x90]
    static const std::regex regex(R"(ldr\s+x\d+, \[x\d+, #0x([0-9a-f]+)\])",
                                  std::regex_constants::icase);
#else
#error "Unsupported architecture"
#endif

    return OffsetFromAssemblyRegex(thunk, 0, regex, 2);
}

// IFrameworkElement vtable offsets, past the 6 IInspectable methods.
constexpr size_t kFrameworkElementPutWidthOffset = (6 + 10) * sizeof(void*);
constexpr size_t kFrameworkElementPutHeightOffset = (6 + 12) * sizeof(void*);

using FrameworkElement_SetDouble_t = void(WINAPI*)(void* pThis,
                                                   void* method,
                                                   double* value);

// enumTaskbarSize is a winrt::WindowsUdk::UI::Shell::TaskbarSize: 0 small, 1
// regular, 2 large. The mod isn't compatible with the small size, so the
// taskbar is made to see the regular size instead.
int OverrideTaskbarSettingsSize(PCSTR sourceFunctionName,
                                void* pThis,
                                int enumTaskbarSize) {
    // The getter is folded with the ones of unrelated interfaces, such as
    // TaskListGroupViewModel::ViewModelCount and Badge::Glyph.
    if (g_unloading || enumTaskbarSize != 0 ||
        !IsRuntimeClass(pThis, L"WindowsUdk.UI.Shell.TaskbarSettings")) {
        return enumTaskbarSize;
    }

    Wh_Log(L"[%S] Overriding the small taskbar size", sourceFunctionName);
    return 1;
}

using TaskbarSettings_Size_t = int(WINAPI*)(void* pThis);

TaskbarSettings_Size_t TaskbarSettings_Size_TaskbarDll_Original;
int WINAPI TaskbarSettings_Size_TaskbarDll_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_TaskbarDll_Original(pThis));
}

TaskbarSettings_Size_t TaskbarSettings_Size_SystemTray_Original;
int WINAPI TaskbarSettings_Size_SystemTray_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_SystemTray_Original(pThis));
}

TaskbarSettings_Size_t TaskbarSettings_Size_TaskbarView_Original;
int WINAPI TaskbarSettings_Size_TaskbarView_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_TaskbarView_Original(pThis));
}

using SystemTrayController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTrayController_GetFrameSize_t SystemTrayController_GetFrameSize_Original;
double WINAPI SystemTrayController_GetFrameSize_Hook(void* pThis,
                                                     int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);

    if (!IsVerticalTaskbar() && g_heightActive &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        // SystemTrayController belongs to the primary taskbar.
        HMONITOR monitor = PkPrimaryTaskbarMonitor();
        if (monitor) {
            return PkHeightForMonitor(monitor, __FUNCTION__);
        }

        PK_LOG_UNRESOLVED(__FUNCTION__);
        return PkDefaultHeight();
    }

    return SystemTrayController_GetFrameSize_Original(pThis, enumTaskbarSize);
}

using SystemTraySecondaryController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTraySecondaryController_GetFrameSize_t
    SystemTraySecondaryController_GetFrameSize_Original;
double WINAPI
SystemTraySecondaryController_GetFrameSize_Hook(void* pThis,
                                                int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);

    if (!IsVerticalTaskbar() && g_heightActive &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        // The scoped context (set by the controller's UpdateFrameSize hook) is
        // used if present, else this controller's learned or sole secondary
        // taskbar, else unknown.
        HMONITOR monitor = PkCurrentContextMonitor();
        if (!monitor && !g_pkContextSet) {
            monitor = PkSecondaryTrayMonitor(pThis, __FUNCTION__);
        }

        if (monitor) {
            return PkHeightForMonitor(monitor, __FUNCTION__);
        }

        PK_LOG_UNRESOLVED(__FUNCTION__);
        return PkDefaultHeight();
    }

    return SystemTraySecondaryController_GetFrameSize_Original(pThis,
                                                               enumTaskbarSize);
}

using TaskbarConfiguration_GetFrameSize_t =
    double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original;
double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);

    if (!g_originalTaskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        g_originalTaskbarHeight =
            TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
    }

    // Static function without an instance, so the monitor comes only from the
    // scoped context (set by the callers' hooks). Unscoped calls get the
    // default height and are logged.
    if (!IsVerticalTaskbar() && g_heightActive &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        if (!PkCurrentContextMonitor() && !g_unloading) {
            PkLogUnscopedCaller(__FUNCTION__, __builtin_return_address(0));
        }

        return PkHeightForCurrentContext(__FUNCTION__);
    }

    return TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
}

#ifdef _M_ARM64
thread_local double* g_TaskbarConfiguration_UpdateFrameSize_frameSize;

using TaskbarConfiguration_UpdateFrameSize_t = void(WINAPI*)(void* pThis);
TaskbarConfiguration_UpdateFrameSize_t
    TaskbarConfiguration_UpdateFrameSize_SymbolAddress;

LONG GetFrameSizeOffset() {
    static LONG frameSizeOffset = []() -> LONG {
        if (!TaskbarConfiguration_UpdateFrameSize_SymbolAddress) {
            Wh_Log(
                L"Error: TaskbarConfiguration_UpdateFrameSize_SymbolAddress is "
                L"null");
            return 0;
        }

        // Find the offset to the frame size.
        // str d16, [x19, #0x50]
        const DWORD* start =
            (const DWORD*)TaskbarConfiguration_UpdateFrameSize_SymbolAddress;
        const DWORD* end = start + 0x80;
        std::regex regex1(R"(str\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"frameSizeOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }

        Wh_Log(L"frameSizeOffset not found");
        return 0;
    }();

    return frameSizeOffset;
}

void TaskbarConfiguration_UpdateFrameSize_InitOffsets() {
    GetFrameSizeOffset();
}

TaskbarConfiguration_UpdateFrameSize_t
    TaskbarConfiguration_UpdateFrameSize_Original;
void WINAPI TaskbarConfiguration_UpdateFrameSize_Hook(void* pThis) {
    Wh_Log(L">");

    LONG frameSizeOffset = GetFrameSizeOffset();
    if (!frameSizeOffset) {
        Wh_Log(L"Error: frameSizeOffset is invalid");
        TaskbarConfiguration_UpdateFrameSize_Original(pThis);
        return;
    }

    g_TaskbarConfiguration_UpdateFrameSize_frameSize =
        (double*)((BYTE*)pThis + frameSizeOffset);

    TaskbarConfiguration_UpdateFrameSize_Original(pThis);

    g_TaskbarConfiguration_UpdateFrameSize_frameSize = nullptr;
}

using Event_operator_call_t = void(WINAPI*)(void* pThis);
Event_operator_call_t Event_operator_call_Original;
void WINAPI Event_operator_call_Hook(void* pThis) {
    Wh_Log(L">");

    if (g_TaskbarConfiguration_UpdateFrameSize_frameSize) {
        if (!g_originalTaskbarHeight) {
            g_originalTaskbarHeight =
                *g_TaskbarConfiguration_UpdateFrameSize_frameSize;
        }

        // ARM64 only (not built for this x86-64 mod). Not made per-monitor.
        if (!IsVerticalTaskbar() && g_heightActive) {
            *g_TaskbarConfiguration_UpdateFrameSize_frameSize =
                PkHeightForCurrentContext(__FUNCTION__);
        }
    }

    Event_operator_call_Original(pThis);
}
#endif  // _M_ARM64

using SystemTrayController_UpdateFrameSize_t = void(WINAPI*)(void* pThis);
SystemTrayController_UpdateFrameSize_t
    SystemTrayController_UpdateFrameSize_SymbolAddress;

LONG GetLastHeightOffset() {
    static LONG lastHeightOffset = []() -> LONG {
        if (!SystemTrayController_UpdateFrameSize_SymbolAddress) {
            Wh_Log(
                L"Error: SystemTrayController_UpdateFrameSize_SymbolAddress is "
                L"null");
            return 0;
        }

        // Find the last height offset to reset the height value.
#if defined(_M_X64)
        // 66 0f 2e b3 b0 00 00 00 UCOMISD    uVar4,qword ptr [RBX + 0xb0]
        // 7a 4c                   JP         LAB_180075641
        // 75 4a                   JNZ        LAB_180075641
        //
        // Newer insider builds (first seen in 2126.5501.20.6000):
        // 660f2e87b0000000 ucomisd xmm0, mmword ptr [rdi+0B0h]
        // 7a02             jp      18006c931
        // 7410             je      18006c941
        //
        // Newer insider builds (first seen in 2604.8002.400.0):
        // 66 0f 2e b7 b0 00 00 00   UCOMISD    XMM6,qword ptr [RDI + 0xb0]
        // 7a 06                     JP         LAB_1800828e3
        // 0f 84 84 00 00 00         JZ         LAB_180082967
        const BYTE* start =
            (const BYTE*)SystemTrayController_UpdateFrameSize_SymbolAddress;
        const BYTE* end = start + 0x400;
        for (const BYTE* p = start; p != end; p++) {
            if (p[0] == 0x66 && p[1] == 0x0F && p[2] == 0x2E &&
                (p[3] & 0xC0) == 0x80 && p[8] == 0x7A &&
                (p[10] == 0x74 || p[10] == 0x75 ||
                 (p[10] == 0x0F && (p[11] == 0x84 || p[11] == 0x85)))) {
                LONG offset = *(LONG*)(p + 4);
                Wh_Log(L"lastHeightOffset=0x%X", offset);
                return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
            }
        }
#elif defined(_M_ARM64)
        // fd405a70 ldr  d16,[x19,#0xB0]
        // 1e702000 fcmp d0,d16
        // 54000080 beq  [...]::UpdateFrameSize+0x6c
        const DWORD* start =
            (const DWORD*)SystemTrayController_UpdateFrameSize_SymbolAddress;
        const DWORD* end = start + 0x100;
        std::regex regex1(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])");
        std::regex regex2(R"(fcmp\s+d\d+, d\d+)");
        std::regex regex3(R"(b\.eq\s+0x[0-9a-f]+)");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            WH_DISASM_RESULT result2;
            if (!Wh_Disasm((void*)(p + 1), &result2)) {
                break;
            }
            std::string_view s2 = result2.text;
            if (!std::regex_match(s2.begin(), s2.end(), regex2)) {
                continue;
            }
            WH_DISASM_RESULT result3;
            if (!Wh_Disasm((void*)(p + 2), &result3)) {
                break;
            }
            std::string_view s3 = result3.text;
            if (!std::regex_match(s3.begin(), s3.end(), regex3)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            // Wh_Log(L"%S", result2.text);
            // Wh_Log(L"%S", result3.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"lastHeightOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#else
#error "Unsupported architecture"
#endif

        Wh_Log(L"lastHeightOffset not found");
        return 0;
    }();

    return lastHeightOffset;
}

void SystemTrayController_UpdateFrameSize_InitOffsets() {
    GetLastHeightOffset();
}

SystemTrayController_UpdateFrameSize_t
    SystemTrayController_UpdateFrameSize_Original;
void WINAPI SystemTrayController_UpdateFrameSize_Hook(void* pThis) {
    Wh_Log(L">");

    if (IsVerticalTaskbar()) {
        SystemTrayController_UpdateFrameSize_Original(pThis);
        return;
    }

    LONG lastHeightOffset = GetLastHeightOffset();
    if (lastHeightOffset) {
        *(double*)((BYTE*)pThis + lastHeightOffset) = 0;
    } else {
        Wh_Log(L"Error: lastHeightOffset is invalid");
    }

    // SystemTrayController belongs to the primary taskbar. The scope covers
    // the frame size and height calls made while the size is updated.
    PkScopedMonitorContext monitorScope(PkPrimaryTaskbarMonitor());

    g_inSystemTrayController_UpdateFrameSize = true;

    SystemTrayController_UpdateFrameSize_Original(pThis);

    g_inSystemTrayController_UpdateFrameSize = false;
}

using TaskbarFrame_MaxHeight_double_t = void(WINAPI*)(void* pThis,
                                                      double value);
TaskbarFrame_MaxHeight_double_t TaskbarFrame_MaxHeight_double_Original;

using TaskbarFrame_Height_double_t = void(WINAPI*)(void* pThis, double value);
TaskbarFrame_Height_double_t TaskbarFrame_Height_double_Original;
void WINAPI TaskbarFrame_Height_double_Hook(void* pThis, double value) {
    Wh_Log(L">");

    if (IsVerticalTaskbar()) {
        TaskbarFrame_Height_double_Original(pThis, value);
        return;
    }

    if (TaskbarFrame_MaxHeight_double_Original) {
        TaskbarFrame_MaxHeight_double_Original(
            pThis, std::numeric_limits<double>::infinity());
    }

    return TaskbarFrame_Height_double_Original(pThis, value);
}

void* TaskbarController_OnGroupingModeChanged_Original;

LONG GetTaskbarFrameOffset() {
    static LONG taskbarFrameOffset = []() -> LONG {
        if (!TaskbarController_OnGroupingModeChanged_Original) {
            Wh_Log(
                L"Error: TaskbarController_OnGroupingModeChanged_Original is "
                L"null");
            return 0;
        }

#if defined(_M_X64)
        // 48:83EC 28               | sub rsp,28
        // 48:8B81 88020000         | mov rax,qword ptr ds:[rcx+288]
        // or
        // 4C:8B81 80020000         | mov r8,qword ptr ds:[rcx+280]
        const BYTE* p =
            (const BYTE*)TaskbarController_OnGroupingModeChanged_Original;
        if (p && p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xEC &&
            (p[4] == 0x48 || p[4] == 0x4C) && p[5] == 0x8B &&
            (p[6] & 0xC0) == 0x80) {
            LONG offset = *(LONG*)(p + 7);
            Wh_Log(L"taskbarFrameOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#elif defined(_M_ARM64)
        // 00000001`806b1810 a9bf7bfd stp fp,lr,[sp,#-0x10]!
        // 00000001`806b1814 910003fd mov fp,sp
        // 00000001`806b1818 aa0003e8 mov x8,x0
        // 00000001`806b181c f9414500 ldr x0,[x8,#0x288]
        const DWORD* start =
            (const DWORD*)TaskbarController_OnGroupingModeChanged_Original;
        const DWORD* end = start + 10;
        std::regex regex1(R"(ldr\s+x\d+, \[x\d+, #0x([0-9a-f]+)\])");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"taskbarFrameOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#else
#error "Unsupported architecture"
#endif

        Wh_Log(L"taskbarFrameOffset not found");
        return 0;
    }();

    return taskbarFrameOffset;
}

void TaskbarController_OnGroupingModeChanged_InitOffsets() {
    GetTaskbarFrameOffset();
}

// With custom scaling, the DPI is the scaling percentage rounded to a whole DPI
// value, e.g. 106 for 110%. The taskbar window height is scaled by the DPI, but
// XAML scales by the exact percentage, and when the two round to a different
// pixel count, the frame leaves a gap below it or gets cut off. Returns the
// height which XAML scales to the window height.
double GetFrameHeightMatchingWindow(FrameworkElement frameElement, int height) {
    auto xamlRoot = frameElement.XamlRoot();
    if (!xamlRoot) {
        return height;
    }

    double scale = xamlRoot.RasterizationScale();
    int dpi = static_cast<int>(std::lround(scale * 96));
    int windowHeight = MulDiv(height, dpi, 96);
    if (std::floor(height * scale + 0.5) == windowHeight) {
        return height;
    }

    return windowHeight / scale;
}

bool ApplyFrameHeightMatchingWindow(FrameworkElement frameElement) {
    if (g_unloading || !g_heightActive || IsVerticalTaskbar()) {
        return false;
    }

    // The frame is in the visual tree here, so its monitor can be resolved. If
    // it can't, the frame is left as it is.
    HMONITOR monitor = PkMonitorFromElement(frameElement, __FUNCTION__);
    if (!monitor) {
        PK_LOG_UNRESOLVED(__FUNCTION__);
        return false;
    }

    int taskbarHeight = PkHeightForMonitor(monitor, __FUNCTION__);
    int defaultHeight = PkDefaultHeight();

    // The frame height was set before the monitor was known, so it may be the
    // default height or the stock one (or their window-matched forms) instead
    // of this monitor's.
    double currentHeight = frameElement.Height();
    auto isHeightFor = [&](int base) {
        return currentHeight == base ||
               currentHeight == GetFrameHeightMatchingWindow(frameElement, base);
    };

    if (taskbarHeight != defaultHeight &&
        (isHeightFor(defaultHeight) || isHeightFor(PkStockHeight()))) {
        Wh_Log(L"Correcting frame height set without a monitor: %f->%d",
               currentHeight, taskbarHeight);
        PkNoteOutcome(__FUNCTION__, kPkReconCorrected);
        currentHeight = taskbarHeight;
        frameElement.Height(currentHeight);
    }

    if (currentHeight != taskbarHeight) {
        if (isHeightFor(taskbarHeight)) {
            PkNoteOutcome(__FUNCTION__, kPkReconMatched);
        } else {
            static std::atomic<int> logCount;
            if (++logCount <= 5) {
                Wh_Log(L"[diag] %S: frame height %f is neither %d nor a known "
                       L"early value for monitor %p",
                       __FUNCTION__, currentHeight, taskbarHeight, monitor);
            }

            PkNoteOutcome(__FUNCTION__, kPkReconOther);
        }

        return false;
    }

    PkNoteOutcome(__FUNCTION__, kPkReconMatched);

    double height = GetFrameHeightMatchingWindow(frameElement, taskbarHeight);
    if (height == taskbarHeight) {
        return false;
    }

    Wh_Log(L"Adjusting frame height for the XAML scale: %d->%f", taskbarHeight,
           height);
    frameElement.Height(height);
    return true;
}

void UpdateTaskbarFrameContentGridHeight(FrameworkElement taskbarFrameElement) {
    auto contentGrid = Media::VisualTreeHelper::GetParent(taskbarFrameElement)
                           .try_as<FrameworkElement>();
    if (contentGrid) {
        double height = taskbarFrameElement.Height();
        double contentGridHeight = contentGrid.Height();
        if (contentGridHeight > 0 && contentGridHeight != height) {
            Wh_Log(L"Adjusting contentGrid.Height: %f->%f", contentGridHeight,
                   height);
            contentGrid.Height(height);
        }
    }
}

using TaskbarController_UpdateFrameHeight_t = void(WINAPI*)(void* pThis);
TaskbarController_UpdateFrameHeight_t
    TaskbarController_UpdateFrameHeight_Original;
void WINAPI TaskbarController_UpdateFrameHeight_Hook(void* pThis) {
    Wh_Log(L">");

    if (IsVerticalTaskbar()) {
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    LONG taskbarFrameOffset = GetTaskbarFrameOffset();
    if (!taskbarFrameOffset) {
        Wh_Log(L"Error: taskbarFrameOffset is invalid");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    void* taskbarFrame = *(void**)((BYTE*)pThis + taskbarFrameOffset);
    if (!taskbarFrame) {
        Wh_Log(L"Error: taskbarFrame is null");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    FrameworkElement taskbarFrameElement = nullptr;
    ((IUnknown**)taskbarFrame)[1]->QueryInterface(
        winrt::guid_of<FrameworkElement>(),
        winrt::put_abi(taskbarFrameElement));
    if (!taskbarFrameElement) {
        Wh_Log(L"Error: taskbarFrameElement is null");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    taskbarFrameElement.MaxHeight(std::numeric_limits<double>::infinity());

    // Frame size calls made while the frame height is updated belong to this
    // taskbar's monitor, or to an unknown one (never an outer scope's).
    HMONITOR monitor = PkMonitorFromElement(taskbarFrameElement, __FUNCTION__);

    // The controller and the frame objects it holds belong to this taskbar's
    // monitor: they are used to learn which configuration and which secondary
    // tray controller belong to it.
    PkNoteOutcome(__FUNCTION__, kPkCalled);
    PkLearnFromObject(pThis, monitor, __FUNCTION__, 0);
    PkLearnFromObject(taskbarFrame, monitor, __FUNCTION__, 1);
    for (int i = 0; i < 2; i++) {
        void* target = ((void**)taskbarFrame)[i];
        if (target && !((uintptr_t)target & 7)) {
            PkLearnFromObject(target, monitor, __FUNCTION__, 2 + i);
        }
    }

    PkScopedMonitorContext monitorScope(monitor);

    TaskbarController_UpdateFrameHeight_Original(pThis);

    // The frame size was requested by code outside this hook (see the unscoped
    // GetFrameSize diagnostics), so the final height is reconciled here, with
    // the monitor of this very frame.
    ApplyFrameHeightMatchingWindow(taskbarFrameElement);

    UpdateTaskbarFrameContentGridHeight(taskbarFrameElement);
}

using SystemTraySecondaryController_UpdateFrameSize_t =
    void(WINAPI*)(void* pThis);
SystemTraySecondaryController_UpdateFrameSize_t
    SystemTraySecondaryController_UpdateFrameSize_Original;
void WINAPI SystemTraySecondaryController_UpdateFrameSize_Hook(void* pThis) {
    Wh_Log(L">");

    // The scope is explicitly unknown (nullptr) unless this controller's taskbar
    // is known (learned, or the only secondary taskbar), so nothing is
    // inherited from an outer scope.
    PkScopedMonitorContext monitorScope(
        PkSecondaryTrayMonitor(pThis, __FUNCTION__));

    g_inSystemTrayController_UpdateFrameSize = true;

    SystemTraySecondaryController_UpdateFrameSize_Original(pThis);

    g_inSystemTrayController_UpdateFrameSize = false;
}

using SystemTrayFrame_Height_t = void(WINAPI*)(void* pThis, double value);
SystemTrayFrame_Height_t SystemTrayFrame_Height_Original;
void WINAPI SystemTrayFrame_Height_Hook(void* pThis, double value) {
    // Wh_Log(L">");

    if (!IsVerticalTaskbar() && g_inSystemTrayController_UpdateFrameSize &&
        g_heightActive) {
        Wh_Log(L">");
        // Set the system tray height explicitly, otherwise it may not match the
        // custom taskbar height.
        value = PkHeightForCurrentContext(__FUNCTION__);
    }

    SystemTrayFrame_Height_Original(pThis, value);
}

// The height setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t SystemTrayFrame_SetDouble_Original;
void WINAPI SystemTrayFrame_SetDouble_Hook(void* pThis,
                                           void* method,
                                           double* value) {
    // Wh_Log(L">");

    if (g_inSystemTrayController_UpdateFrameSize && g_heightActive &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutHeightOffset &&
        !IsVerticalTaskbar()) {
        Wh_Log(L">");
        double height = PkHeightForCurrentContext(__FUNCTION__);
        SystemTrayFrame_SetDouble_Original(pThis, method, &height);
        return;
    }

    SystemTrayFrame_SetDouble_Original(pThis, method, value);
}

// The omni button style and the show desktop button column width are picked by
// comparing the frame height with the stock 24 (collapsed), 32 (small) and 72
// (tablet posture), and collapsed omni buttons don't take input. The checks get
// the stock height, and only they do, as the linker folds the height getter
// with the one of unrelated elements, such as the taskbar frame, on some
// builds.
thread_local bool g_inSystemTrayFrameModeCheck;

using SystemTrayFrame_GetStyle_t = int(WINAPI*)(void* pThis, void** style);
SystemTrayFrame_GetStyle_t SystemTrayFrame_GetStyle_Original;
int WINAPI SystemTrayFrame_GetStyle_Hook(void* pThis, void** style) {
    Wh_Log(L">");

    g_inSystemTrayFrameModeCheck = true;

    int ret = SystemTrayFrame_GetStyle_Original(pThis, style);

    g_inSystemTrayFrameModeCheck = false;

    return ret;
}

using SystemTrayFrame_GetShowDesktopButtonColumnWidth_t =
    int(WINAPI*)(void* pThis, double* width);
SystemTrayFrame_GetShowDesktopButtonColumnWidth_t
    SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original;
int WINAPI SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook(void* pThis,
                                                                double* width) {
    Wh_Log(L">");

    g_inSystemTrayFrameModeCheck = true;

    int ret =
        SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original(pThis, width);

    g_inSystemTrayFrameModeCheck = false;

    return ret;
}

using SystemTrayFrame_Height_get_t = double(WINAPI*)(void* pThis);
SystemTrayFrame_Height_get_t SystemTrayFrame_Height_get_Original;
double WINAPI SystemTrayFrame_Height_get_Hook(void* pThis) {
    // Wh_Log(L">");

    if (g_inSystemTrayFrameModeCheck && !IsVerticalTaskbar() &&
        g_originalTaskbarHeight) {
        return g_originalTaskbarHeight;
    }

    return SystemTrayFrame_Height_get_Original(pThis);
}

// The system tray takes the taskbar mode from the extent it's measured with, so
// a custom height matching a stock one (24, 32, 72) gives it that mode's tray
// icon spacing and compact clock. It gets the stock extent, while the elements
// it lays out are measured with the custom one.
thread_local winrt::Windows::Foundation::Size*
    g_systemTrayFrameMeasureOverrideSize;

using FrameworkElementOverrides_MeasureOverride_t =
    winrt::Windows::Foundation::Size*(
        WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size* result,
                 winrt::Windows::Foundation::Size* availableSize);
FrameworkElementOverrides_MeasureOverride_t
    FrameworkElementOverrides_MeasureOverride_Original;
winrt::Windows::Foundation::Size* WINAPI
FrameworkElementOverrides_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size* result,
    winrt::Windows::Foundation::Size* availableSize) {
    // Wh_Log(L">");

    // The system tray frame calls this once, right away, so consume the size to
    // keep it from reaching the elements measured further down.
    if (g_systemTrayFrameMeasureOverrideSize) {
        availableSize = g_systemTrayFrameMeasureOverrideSize;
        g_systemTrayFrameMeasureOverrideSize = nullptr;
    }

    return FrameworkElementOverrides_MeasureOverride_Original(pThis, result,
                                                              availableSize);
}

using SystemTrayFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
SystemTrayFrame_MeasureOverride_t SystemTrayFrame_MeasureOverride_Original;
int WINAPI SystemTrayFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    Wh_Log(L">");

    FrameworkElement systemTrayFrameElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(systemTrayFrameElement));
    if (systemTrayFrameElement) {
        ApplyFrameHeightMatchingWindow(systemTrayFrameElement);
    }

    // The substitution needs the hook that hands the real available size back
    // to the measure, and has nothing to fix for a vertical taskbar, which
    // marks the mode with the width, not the customized height.
    if (!g_originalTaskbarHeight ||
        !FrameworkElementOverrides_MeasureOverride_Original ||
        IsVerticalTaskbar()) {
        return SystemTrayFrame_MeasureOverride_Original(pThis, size,
                                                        resultSize);
    }

    winrt::Windows::Foundation::Size availableSize = size;
    size.Height = static_cast<float>(g_originalTaskbarHeight);

    g_systemTrayFrameMeasureOverrideSize = &availableSize;

    int ret = SystemTrayFrame_MeasureOverride_Original(pThis, size, resultSize);

    g_systemTrayFrameMeasureOverrideSize = nullptr;

    return ret;
}

using TaskbarFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;
int WINAPI TaskbarFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    g_hookCallCounter++;

    Wh_Log(L">");

    // The XAML scale is only known once the frame is in the visual tree, which
    // it is when measured.
    FrameworkElement taskbarFrameElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(taskbarFrameElement));
    if (taskbarFrameElement &&
        ApplyFrameHeightMatchingWindow(taskbarFrameElement)) {
        UpdateTaskbarFrameContentGridHeight(taskbarFrameElement);
    }

    int ret = TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);

    g_pendingMeasureOverride = false;

    g_hookCallCounter--;

    return ret;
}

// The small frame state is picked by comparing the frame size against the stock
// 32, which a customized taskbar height matches by coincidence, so the buttons
// are laid out for a posture the taskbar isn't in, most visibly the widgets
// button, which renders its card for the small extent. The taskbar is made to
// see the regular size anyway.
using TaskbarFrame_UpdateIsSmallFrame_t = void(WINAPI*)(void* pThis,
                                                        bool isSmallFrame);
TaskbarFrame_UpdateIsSmallFrame_t TaskbarFrame_UpdateIsSmallFrame_Original;
void WINAPI TaskbarFrame_UpdateIsSmallFrame_Hook(void* pThis,
                                                 bool isSmallFrame) {
    Wh_Log(L"> isSmallFrame=%d", isSmallFrame);

    if (isSmallFrame && !g_unloading) {
        Wh_Log(L"Setting isSmallFrame to false");
        isSmallFrame = false;
    }

    // The frame's monitor (through its trusted configuration) is the context of
    // the frame size calls made here. Frames never teach: their monitor is
    // derived, so learning from them would only confirm itself.
    PkNoteOutcome(__FUNCTION__, kPkCalled);
    HMONITOR monitor = g_unloading ? nullptr : PkMonitorForFrameImpl(pThis, __FUNCTION__);
    PkScopedMonitorContext monitorScope(monitor);

    TaskbarFrame_UpdateIsSmallFrame_Original(pThis, isSmallFrame);
}

// TaskbarFrame::OnElementPrepared (ItemsRepeater) calls GetFrameSize for the
// frame it belongs to, which the probe showed to be without any monitor
// context. The frame's own monitor is the context for the call.
using TaskbarFrame_OnElementPrepared_t = void(WINAPI*)(void* pThis,
                                                       void* itemsRepeater,
                                                       void* eventArgs);
TaskbarFrame_OnElementPrepared_t TaskbarFrame_OnElementPrepared_Original;
void WINAPI TaskbarFrame_OnElementPrepared_Hook(void* pThis,
                                                void* itemsRepeater,
                                                void* eventArgs) {
    // Wh_Log(L">");

    PkNoteOutcome(__FUNCTION__, kPkCalled);
    HMONITOR monitor = (g_unloading || !g_heightActive)
                           ? nullptr
                           : PkMonitorForFrameImpl(pThis, __FUNCTION__);
    PkScopedMonitorContext monitorScope(monitor);

    TaskbarFrame_OnElementPrepared_Original(pThis, itemsRepeater, eventArgs);
}

// TaskbarConfiguration::UpdateFrameSize stores GetFrameSize's result in the
// configuration. A configuration belongs to one taskbar; its monitor is the
// one learned from the object which references it (PkLearnFromObject),
// otherwise unknown, in which case the default height is used and logged.
using TaskbarConfiguration_UpdateFrameSize_x64_t = void(WINAPI*)(void* pThis);
TaskbarConfiguration_UpdateFrameSize_x64_t
    TaskbarConfiguration_UpdateFrameSize_x64_Original;
void WINAPI TaskbarConfiguration_UpdateFrameSize_x64_Hook(void* pThis) {
    // Wh_Log(L">");

    PkNoteOutcome(__FUNCTION__, kPkCalled);
    PkNoteKnownConfig(pThis);

    HMONITOR monitor = g_pkConfigMap.Get(pThis, 2);
    if (monitor) {
        PkNoteOutcome(__FUNCTION__, kPkResolvedLive);
    } else if (!g_unloading) {
        PkNoteOutcome(__FUNCTION__, kPkUnscoped);
    }

    PkScopedMonitorContext monitorScope(monitor);
    TaskbarConfiguration_UpdateFrameSize_x64_Original(pThis);
}

// TaskbarFrame looks the button extents up in the resource dictionary once, in
// OnApplyTemplate, and keeps them. The overflow flyout looks them up again and
// fail-fasts unless the metrics extent is one of them, crashing explorer if the
// customized width changed in between, so the metrics get the current extent.
using TaskbarFrame_GetMetrics_t = void*(WINAPI*)(void* pThis, void* metrics);
TaskbarFrame_GetMetrics_t TaskbarFrame_GetMetrics_Original;
void* WINAPI TaskbarFrame_GetMetrics_Hook(void* pThis, void* metrics) {
    Wh_Log(L">");

    g_inTaskbarFrame_GetMetrics = true;
    g_TaskbarFrame_GetMetrics_iconHeight.reset();
    g_TaskbarFrame_GetMetrics_config = nullptr;

    void* ret = TaskbarFrame_GetMetrics_Original(pThis, metrics);

    g_inTaskbarFrame_GetMetrics = false;
    std::optional<double> iconHeight = g_TaskbarFrame_GetMetrics_iconHeight;

    // Without dynamic icon scaling, the icon height isn't consulted and the
    // extent can't be told. 32 is the tablet posture extent, which isn't
    // customized.
    if (!iconHeight || *iconHeight == 32) {
        return ret;
    }

    PkSizeSet sizes = g_unloading ? PkDefaultSizes()
                                  : PkSizesForConfig(
                                        g_TaskbarFrame_GetMetrics_config,
                                        __FUNCTION__);
    double newValue;
    if (*iconHeight == 16) {
        // Either the small extent or the uncustomized small frame extent, but
        // the small button width is a value the overflow flyout accepts, so it
        // fits both.
        newValue = g_unloading ? 32 : sizes.buttonSmall;
    } else {
        newValue = g_unloading ? 44 : sizes.button;
    }

    // The button extent is the second member of TaskbarFrameMetrics.
    double* buttonExtent = (double*)((BYTE*)metrics + sizeof(double));
    if (*buttonExtent >= 1 && *buttonExtent < 10000 &&
        *buttonExtent != newValue) {
        Wh_Log(L"Updating button extent for TaskbarFrame metrics: %f->%f",
               *buttonExtent, newValue);
        *buttonExtent = newValue;
    }

    return ret;
}

using TaskListButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateButtonPadding_t
    TaskListButton_UpdateButtonPadding_Original;
void WINAPI TaskListButton_UpdateButtonPadding_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateButtonPadding_Original(pThis);
        return;
    }

    // Make sure to use a different value for other calculations such as
    // padding. Value 16 and 32 have special treatment.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_UpdateButtonPadding_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using TaskListButton_OverlayIcon_t = void(WINAPI*)(void* pThis, void* param1);
TaskListButton_OverlayIcon_t TaskListButton_OverlayIcon_Original;
void WINAPI TaskListButton_OverlayIcon_Hook(void* pThis, void* param1) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_OverlayIcon_Original(pThis, param1);
        return;
    }

    // Value 16 causes badges to be shown as a small dot. There are still some
    // glitches with the badges, e.g. switching from large icons to small icons
    // doesn't update from the badge to the dot, but new badges are shown as
    // dots with small icons. Fixing it might require hooking several additional
    // functions. Maybe one day...
    //
    // This hook handles non-UWP badges (e.g. the Win7 taskbar sample).
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_OverlayIcon_Original(pThis, param1);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using TaskListButton_UpdateBadge_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateBadge_t TaskListButton_UpdateBadge_Original;
void WINAPI TaskListButton_UpdateBadge_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateBadge_Original(pThis);
        return;
    }

    // Value 16 causes badges to be shown as a small dot. There are still some
    // glitches with the badges, e.g. switching from large icons to small icons
    // doesn't update from the badge to the dot, but new badges are shown as
    // dots with small icons. Fixing it might require hooking several additional
    // functions. Maybe one day...
    //
    // This hook handles UWP badges (e.g. Unigram).
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_UpdateBadge_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using TaskListButton_UpdateMultiWindowClip_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateMultiWindowClip_t
    TaskListButton_UpdateMultiWindowClip_Original;
void WINAPI TaskListButton_UpdateMultiWindowClip_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateMultiWindowClip_Original(pThis);
        return;
    }

    // The size which decides whether the clip has to be recreated is picked by
    // comparing the icon height against 16, which a customized icon size may
    // match by coincidence, so it gets the posture height.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_UpdateMultiWindowClip_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using TaskListButton_CreateMultiWindowClip_t = void(WINAPI*)(void* pThis);
TaskListButton_CreateMultiWindowClip_t
    TaskListButton_CreateMultiWindowClip_Original;
void WINAPI TaskListButton_CreateMultiWindowClip_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_CreateMultiWindowClip_Original(pThis);
        return;
    }

    // The clip of the strip which marks a group of windows is picked the same
    // way. UpdateVisualStates calls this directly, without going through
    // UpdateMultiWindowClip.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_CreateMultiWindowClip_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

void* TaskListButton_UpdateIconColumnDefinition_Original;

LONG GetMediumTaskbarButtonExtentOffset() {
    static LONG mediumTaskbarButtonExtentOffset = []() -> LONG {
#if defined(_M_X64)
        // Search for movsd followed by subsd. In newer builds with vertical
        // taskbar support, there may be an additional movsd without a matching
        // subsd above.
        //
        // f20f10b648030000 movsd   xmm6,mmword ptr [rsi+348h]
        // f20f5cb680030000 subsd   xmm6,mmword ptr [rsi+380h]
        // f20f5cb690030000 subsd   xmm6,mmword ptr [rsi+390h]

        const BYTE* start =
            (const BYTE*)TaskListButton_UpdateIconColumnDefinition_Original;
        const BYTE* end = start + 0x200;
        LONG offsetCandidate = 0;
        LONG offset = 0;
        for (const BYTE* p = start; p != end; p++) {
            if (p[0] == 0xF2 && p[1] == 0x0F && p[2] == 0x10 &&
                (p[3] & 0xC0) == 0x80) {
                offsetCandidate = *(LONG*)(p + 4);
            }

            if (p[0] == 0xF2 && p[1] == 0x44 && p[2] == 0x0F && p[3] == 0x10 &&
                (p[4] & 0xC0) == 0x80) {
                offsetCandidate = *(LONG*)(p + 5);
            }

            if (p[0] == 0xF2 && p[1] == 0x0F && p[2] == 0x5C &&
                (p[3] & 0xC0) == 0x80) {
                offset = offsetCandidate;
                break;
            }

            if (p[0] == 0xF2 && p[1] == 0x44 && p[2] == 0x0F && p[3] == 0x5C &&
                (p[4] & 0xC0) == 0x80) {
                offset = offsetCandidate;
                break;
            }
        }

        Wh_Log(L"mediumTaskbarButtonExtentOffset=0x%X", offset);
        return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
#elif defined(_M_ARM64)
        // ...
        // fd41b670 ldr  d16,[x19,#0x368]
        // fd419e71 ldr  d17,[x19,#0x338]
        // 1e703a31 fsub d17,d17,d16
        // fd41be70 ldr  d16,[x19,#0x378]
        // 1e703a28 fsub d8,d17,d16
        const DWORD* start =
            (const DWORD*)TaskListButton_UpdateIconColumnDefinition_Original;
        const DWORD* end = start + 0x80;
        std::regex regexLdr(R"(ldr\s+(d\d+), \[(x\d+), #0x([0-9a-f]+)\])");
        std::regex regexLdrOther(R"(ldr\s+(d\d+),.*)");
        std::regex regexFsub(R"(fsub\s+d\d+, (d\d+), (d\d+))");
        struct {
            std::string reg;
            std::string regSrc;
            LONG offset;
        } ldrs[32];
        size_t ldrCount = 0;
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result;
            if (!Wh_Disasm((void*)p, &result)) {
                break;
            }

            std::string_view s = result.text;
            if (s == "ret") {
                break;
            }

            if (ldrCount == ARRAYSIZE(ldrs)) {
                Wh_Log(L"Too many ldr instructions");
                break;
            }

            std::match_results<std::string_view::const_iterator> matchLdr;
            if (std::regex_match(s.begin(), s.end(), matchLdr, regexLdr)) {
                // Wh_Log(L"%S", result.text);
                std::string reg = matchLdr[1];
                std::string regSrc = matchLdr[2];
                LONG offset = std::stoull(matchLdr[3], nullptr, 16);
                ldrs[ldrCount++] = {std::move(reg), std::move(regSrc), offset};
                continue;
            }

            std::match_results<std::string_view::const_iterator> matchLdrOther;
            if (std::regex_match(s.begin(), s.end(), matchLdrOther,
                                 regexLdrOther)) {
                // Wh_Log(L"%S", result.text);
                std::string reg = matchLdrOther[1];
                ldrs[ldrCount++] = {std::move(reg), std::string(), 0};
                continue;
            }

            std::match_results<std::string_view::const_iterator> matchFsub;
            if (std::regex_match(s.begin(), s.end(), matchFsub, regexFsub)) {
                // Wh_Log(L"%S", result.text);
                std::string regA = matchFsub[1];
                std::string regB = matchFsub[2];

                std::remove_reference_t<decltype(ldrs[0])>* ldrA = nullptr;
                std::remove_reference_t<decltype(ldrs[0])>* ldrB = nullptr;

                for (size_t i = 0; i < ldrCount; i++) {
                    const auto& [ldrReg, ldrRegSrc, ldrOffset] =
                        ldrs[ldrCount - 1 - i];
                    if (!ldrA && ldrReg == regA) {
                        ldrA = &ldrs[ldrCount - 1 - i];
                    }
                    if (!ldrB && ldrReg == regB) {
                        ldrB = &ldrs[ldrCount - 1 - i];
                    }
                }

                if (ldrA && ldrB && ldrA->regSrc == ldrB->regSrc) {
                    LONG offset = ldrA->offset;
                    Wh_Log(L"mediumTaskbarButtonExtentOffset=0x%X", offset);
                    return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
                }
            }
        }
#else
#error "Unsupported architecture"
#endif

        Wh_Log(L"Error: mediumTaskbarButtonExtentOffset not found");
        return 0;
    }();

    return mediumTaskbarButtonExtentOffset;
}

void TaskListButton_UpdateIconColumnDefinition_InitOffsets() {
    GetMediumTaskbarButtonExtentOffset();
}

// UpdateVisualStates reads the icon height both as the posture marker and as
// the progress indicator size. It gets the posture height, and the progress
// indicator gets the customized height back.
thread_local double g_taskListButtonPostureIconHeight;
thread_local double g_taskListButtonCustomIconHeight;

using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    Wh_Log(L">");

    if (TaskListButton_UpdateIconColumnDefinition_Original &&
        (g_applyingSettings || g_taskbarButtonWidthCustomized)) {
        LONG mediumTaskbarButtonExtentOffset =
            GetMediumTaskbarButtonExtentOffset();
        if (mediumTaskbarButtonExtentOffset) {
            bool updateButtonPadding = false;
            PkSizeSet buttonSizes =
                g_unloading ? PkDefaultSizes()
                            : PkSizesForTaskListButton(pThis, __FUNCTION__);

            double* mediumTaskbarButtonExtent =
                (double*)((BYTE*)pThis + mediumTaskbarButtonExtentOffset);
            if (*mediumTaskbarButtonExtent >= 1 &&
                *mediumTaskbarButtonExtent < 10000) {
                double newValue =
                    g_unloading ? 44 : buttonSizes.button;
                if (newValue != *mediumTaskbarButtonExtent) {
                    Wh_Log(
                        L"Updating MediumTaskbarButtonExtent for "
                        L"TaskListButton: %f->%f",
                        *mediumTaskbarButtonExtent, newValue);
                    *mediumTaskbarButtonExtent = newValue;
                    updateButtonPadding = true;
                }
            }

            double* smallTaskbarButtonExtent =
                g_hasDynamicIconScaling ? mediumTaskbarButtonExtent - 1
                                        : nullptr;
            if (smallTaskbarButtonExtent && *smallTaskbarButtonExtent >= 1 &&
                *smallTaskbarButtonExtent < 10000) {
                double newValue =
                    g_unloading ? 32 : buttonSizes.buttonSmall;
                if (newValue != *smallTaskbarButtonExtent) {
                    Wh_Log(
                        L"Updating SmallTaskbarButtonExtent for "
                        L"TaskListButton: %f->%f",
                        *smallTaskbarButtonExtent, newValue);
                    *smallTaskbarButtonExtent = newValue;
                    updateButtonPadding = true;
                }
            }

            if (updateButtonPadding) {
                g_taskbarButtonWidthCustomized = true;
                TaskListButton_UpdateButtonPadding_Hook(pThis);
            }
        } else {
            Wh_Log(L"Error: mediumTaskbarButtonExtentOffset is invalid");
        }
    }

    double* iconHeight = nullptr;
    double prevIconHeight;
    if (g_hasDynamicIconScaling && !g_unloading) {
        if (size_t iconHeightOffset = GetIconHeightOffset()) {
            iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
            prevIconHeight = *iconHeight;
            double newIconHeight = g_smallIconSize ? 16 : 24;
            Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight,
                   newIconHeight);
            *iconHeight = newIconHeight;
            g_taskListButtonPostureIconHeight = newIconHeight;
            g_taskListButtonCustomIconHeight = prevIconHeight;
        }
    }

    TaskListButton_UpdateVisualStates_Original(pThis);

    if (iconHeight) {
        g_taskListButtonPostureIconHeight = 0;
        *iconHeight = prevIconHeight;
    }

    if (g_applyingSettings && !g_hasDynamicIconScaling) {
        FrameworkElement taskListButtonElement = nullptr;
        ((IUnknown*)pThis + 3)
            ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                             winrt::put_abi(taskListButtonElement));
        if (taskListButtonElement) {
            if (auto iconPanelElement =
                    FindChildByName(taskListButtonElement, L"IconPanel")) {
                if (auto iconElement =
                        FindChildByName(iconPanelElement, L"Icon")) {
                    double iconSize = g_unloading ? 24 : g_settings.iconSize;
                    iconElement.Width(iconSize);
                    iconElement.Height(iconSize);
                }
            }
        }
    }
}

// Taskbar extensions, such as the search button, size their icons with the
// height the host keeps, so it stays customized. UpdateDefaultWidth is the only
// place which uses it as a posture marker, so only it gets the stock height.
using TaskbarComponentHost_IconHeight_t = void(WINAPI*)(void* pThis,
                                                        double height);
TaskbarComponentHost_IconHeight_t TaskbarComponentHost_IconHeight_Original;

size_t GetTaskbarComponentHostIconHeightOffset() {
    static size_t iconHeightOffset = []() -> size_t {
        if (!TaskbarComponentHost_IconHeight_Original) {
            Wh_Log(L"Error: TaskbarComponentHost_IconHeight_Original is null");
            return 0;
        }

        // The setter compares the member before assigning it, so the offset
        // is taken from that load.
        size_t offset =
#if defined(_M_X64)
            OffsetFromAssemblyRegex(
                (void*)TaskbarComponentHost_IconHeight_Original, 0,
                std::regex(R"(movsd xmm\d+, qword ptr \[rcx\+0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#elif defined(_M_ARM64)
            OffsetFromAssemblyRegex(
                (void*)TaskbarComponentHost_IconHeight_Original, 0,
                std::regex(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"taskbarComponentHostIconHeightOffset=0x%X", offset);
        return offset > 0xFFFF ? 0 : offset;
    }();

    return iconHeightOffset;
}

void TaskbarComponentHost_IconHeight_InitOffsets() {
    GetTaskbarComponentHostIconHeightOffset();
}

using TaskbarComponentHost_UpdateDefaultWidth_t = void(WINAPI*)(void* pThis);
TaskbarComponentHost_UpdateDefaultWidth_t
    TaskbarComponentHost_UpdateDefaultWidth_Original;
void WINAPI TaskbarComponentHost_UpdateDefaultWidth_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    double* iconHeight = nullptr;
    double prevIconHeight;
    if (g_hasDynamicIconScaling && !g_unloading) {
        if (size_t iconHeightOffset =
                GetTaskbarComponentHostIconHeightOffset()) {
            iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
            prevIconHeight = *iconHeight;
            double newIconHeight = g_smallIconSize ? 16 : 24;
            Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight,
                   newIconHeight);
            *iconHeight = newIconHeight;
        }
    }

    TaskbarComponentHost_UpdateDefaultWidth_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using ExperienceToggleButton_IconHeight_get_t = double(WINAPI*)(void* pThis);
ExperienceToggleButton_IconHeight_get_t
    ExperienceToggleButton_IconHeight_get_Original;

using ExperienceToggleButton_IconHeight_set_t = void(WINAPI*)(void* pThis,
                                                              double height);
ExperienceToggleButton_IconHeight_set_t
    ExperienceToggleButton_IconHeight_set_Original;

// The icon height setter calls UpdateButtonPadding, reentering the hook below,
// where the flag suppresses it: the padding is calculated with the posture
// height anyway.
thread_local bool g_inExperienceToggleButton_IconHeight;

void SetExperienceToggleButtonIconHeight(void* pThis, double height) {
    g_inExperienceToggleButton_IconHeight = true;
    ExperienceToggleButton_IconHeight_set_Original(pThis, height);
    g_inExperienceToggleButton_IconHeight = false;
}

// The widget content is laid out for the stock icon size, so its margins are
// scaled to the customized one.
void UpdateAugmentedEntryPointContent(FrameworkElement panelElement) {
    FrameworkElement augmentedEntryPointContentGrid =
        FindChildByName(panelElement, L"AugmentedEntryPointContentGrid");
    if (!augmentedEntryPointContentGrid) {
        return;
    }

    PkSizeSet sizes = g_unloading ? PkDefaultSizes()
                                  : PkSizesForElement(panelElement, __FUNCTION__);
    double marginValue = static_cast<double>(40 - sizes.icon) / 2;
    if (marginValue < 0) {
        marginValue = 0;
    }

    // The height of the taskbar this content is on.
    int taskbarHeight = PkHeightForElement(panelElement, __FUNCTION__);

    EnumChildElements(augmentedEntryPointContentGrid, [marginValue,
                                                       taskbarHeight](
                                                          FrameworkElement
                                                              child) {
        if (winrt::get_class_name(child) != L"Windows.UI.Xaml.Controls.Grid") {
            return false;
        }

        FrameworkElement panelGrid =
            FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid");
        if (!panelGrid) {
            return false;
        }

        FrameworkElement panel = FindChildByClassName(
            panelGrid, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel");
        if (!panel) {
            return false;
        }

        Wh_Log(L"Processing %f x %f widget", panelGrid.Width(),
               panelGrid.Height());

        double labelsTopBorderExtraMargin = 0;

        bool widePanel = panelGrid.Width() > panelGrid.Height();
        if (widePanel) {
            auto margin = Thickness{3, 3, 3, 3};

            if (!g_unloading && marginValue <= 3) {
                labelsTopBorderExtraMargin = 3 - marginValue;
                margin.Left = marginValue;
                margin.Top = marginValue;

                // Logically these should be marginValue too, but having no
                // right/bottom margin doesn't seem to matter, while having
                // values which are too tight sometimes cause the icon to
                // disappear for some reason. Relevant issue:
                // https://github.com/ramensoftware/windhawk-mods/issues/726
                margin.Right = 0;
                margin.Bottom = 0;
            }

            Wh_Log(L"Setting Margin=%f,%f,%f,%f for panel", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);

            panel.Margin(margin);

            panelGrid.VerticalAlignment(g_unloading
                                            ? VerticalAlignment::Stretch
                                            : VerticalAlignment::Center);
        } else {
            auto margin = Thickness{8, 8, 8, 8};

            if (!g_unloading) {
                margin.Left = marginValue;
                margin.Top = marginValue;

                // Logically these should be marginValue too, but having no
                // right/bottom margin doesn't seem to matter, while having
                // values which are too tight sometimes cause the icon to
                // disappear for some reason. Relevant issue:
                // https://github.com/ramensoftware/windhawk-mods/issues/726
                margin.Right = 0;
                margin.Bottom = 0;

                if (taskbarHeight < 48) {
                    margin.Top -= static_cast<double>(48 - taskbarHeight) / 2;
                    if (margin.Top < 0) {
                        margin.Top = 0;
                    }
                }
            }

            Wh_Log(L"Setting Margin=%f,%f,%f,%f for panel", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);

            panel.Margin(margin);
        }

        FrameworkElement tickerGrid = panel;
        if ((tickerGrid = FindChildByClassName(
                 tickerGrid, L"Windows.UI.Xaml.Controls.Border")) &&
            (tickerGrid = FindChildByClassName(
                 tickerGrid, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (tickerGrid = FindChildByClassName(
                 tickerGrid, L"Windows.UI.Xaml.Controls.Grid"))) {
            // OK.
        } else {
            return false;
        }

        double badgeMaxValue = g_unloading ? 24 : 40 - marginValue * 2;

        FrameworkElement badgeSmall = tickerGrid;
        if ((badgeSmall = FindChildByName(badgeSmall, L"SmallTicker1")) &&
            (badgeSmall = FindChildByClassName(
                 badgeSmall, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (badgeSmall =
                 FindChildByName(badgeSmall, L"BadgeAnchorSmallTicker"))) {
            Wh_Log(L"Setting MaxWidth=%f, MaxHeight=%f for small badge",
                   badgeMaxValue, badgeMaxValue);

            badgeSmall.MaxWidth(badgeMaxValue);
            badgeSmall.MaxHeight(badgeMaxValue);
        }

        FrameworkElement badgeLarge = tickerGrid;
        if ((badgeLarge = FindChildByName(badgeLarge, L"LargeTicker1")) &&
            (badgeLarge = FindChildByClassName(
                 badgeLarge, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (badgeLarge =
                 FindChildByName(badgeLarge, L"BadgeAnchorLargeTicker"))) {
            Wh_Log(L"Setting MaxWidth=%f, MaxHeight=%f for large badge",
                   badgeMaxValue, badgeMaxValue);

            badgeLarge.MaxWidth(badgeMaxValue);
            badgeLarge.MaxHeight(badgeMaxValue);
        }

        FrameworkElement labelsBorder = tickerGrid;
        if ((labelsBorder = FindChildByName(labelsBorder, L"LargeTicker2"))) {
            auto margin = Thickness{0, labelsTopBorderExtraMargin, 0, 0};

            Wh_Log(L"Setting Margin=%f,%f,%f,%f for labels border", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);

            labelsBorder.Margin(margin);
        }

        return false;
    });
}

using ExperienceToggleButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
ExperienceToggleButton_UpdateButtonPadding_t
    ExperienceToggleButton_UpdateButtonPadding_Original;
void WINAPI ExperienceToggleButton_UpdateButtonPadding_Hook(void* pThis) {
    Wh_Log(L">");

    if (g_inExperienceToggleButton_IconHeight) {
        return;
    }

    // The button extent and the padding are picked by comparing the icon height
    // against the stock 16 and 32, which a customized icon size matches by
    // coincidence, so it gets the posture height. The setter applies the height
    // to the icon element as well, hence the restore right after.
    std::optional<double> prevIconHeight;
    if (g_hasDynamicIconScaling && !g_unloading &&
        ExperienceToggleButton_IconHeight_get_Original &&
        ExperienceToggleButton_IconHeight_set_Original) {
        double postureIconHeight = g_smallIconSize ? 16 : 24;
        double iconHeight =
            ExperienceToggleButton_IconHeight_get_Original(pThis);
        if (iconHeight != postureIconHeight) {
            Wh_Log(L"Setting iconHeight: %f->%f", iconHeight,
                   postureIconHeight);
            prevIconHeight = iconHeight;
            SetExperienceToggleButtonIconHeight(pThis, postureIconHeight);
        }
    }

    ExperienceToggleButton_UpdateButtonPadding_Original(pThis);

    if (prevIconHeight) {
        SetExperienceToggleButtonIconHeight(pThis, *prevIconHeight);
    }

    FrameworkElement toggleButtonElement = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(toggleButtonElement));
    if (!toggleButtonElement) {
        return;
    }

    auto panelElement =
        FindChildByName(toggleButtonElement, L"ExperienceToggleButtonRootPanel")
            .try_as<Controls::Grid>();
    if (!panelElement) {
        return;
    }

    auto className = winrt::get_class_name(toggleButtonElement);

    // AugmentedEntryPointButton::UpdateButtonPadding has no exit of its own,
    // it tail calls this one, so the widgets button arrives here as well.
    if (className == L"Taskbar.AugmentedEntryPointButton") {
        UpdateAugmentedEntryPointContent(panelElement);
        return;
    }

    if (g_hasDynamicIconScaling && g_unloading) {
        return;
    }

    double defaultWidthExtra = -4;

    if (className == L"Taskbar.ExperienceToggleButton") {
        auto automationId = Automation::AutomationProperties::GetAutomationId(
            toggleButtonElement);
        if (automationId == L"StartButton") {
            defaultWidthExtra = -3;
        }
    } else if (className == L"Taskbar.SearchBoxButton") {
        // Only if search icon and not a search box.
        if (panelElement.Margin() != Thickness{}) {
            return;
        }
    } else {
        return;
    }

    double buttonWidth = panelElement.Width();
    if (!(buttonWidth > 0)) {
        return;
    }

    // For the start button, the padding is different depending on the alignment
    // of the taskbar (left/center).
    auto buttonPadding = panelElement.Padding();

    double defaultWidth = g_smallIconSize ? 32 : 44;
    PkSizeSet sizes = g_unloading ? PkDefaultSizes()
                                  : PkSizesForElement(toggleButtonElement,
                                                      __FUNCTION__);
    double overrideWidth =
        g_unloading ? defaultWidth
                    : (g_smallIconSize ? sizes.buttonSmall : sizes.button);

    double newWidth = overrideWidth + buttonPadding.Left + buttonPadding.Right +
                      defaultWidthExtra;
    if (newWidth != buttonWidth) {
        Wh_Log(L"Updating MediumTaskbarButtonExtent for %s: %f->%f",
               className.c_str(), buttonWidth, newWidth);
        panelElement.Width(newWidth);
    }
}

// The search box sizes the icon next to its text with the same property, so
// only the icon-only button gets the customized icon size. The template, which
// the button width code tells the modes apart by, isn't applied when the
// taskbar first hands the icon height over, so the class name is used here.
bool IsSearchIconButton(void* pThis, FrameworkElement* element = nullptr) {
    FrameworkElement buttonElement = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(buttonElement));
    if (!buttonElement) {
        return false;
    }

    if (element) {
        *element = buttonElement;
    }

    return winrt::get_class_name(buttonElement) !=
           L"SearchUx.SearchUI.SearchBoxButton";
}

// The search button sizes its icon with the icon height it's bound to, which
// the taskbar hands over as the stock height of the current posture.
using SearchButtonBase_IconHeight_t = void(WINAPI*)(void* pThis, double height);
SearchButtonBase_IconHeight_t SearchButtonBase_IconHeight_Original;

// The icon height property setter ends with a virtual call to
// UpdateButtonPadding, so setting it reenters the hook below. The padding is
// calculated there with the posture height anyway, and the nested run of the
// restoring call would only put the customized height back in its place.
thread_local bool g_inSearchButtonBase_IconHeight;

void SetSearchButtonIconHeight(void* pThis, double height) {
    g_inSearchButtonBase_IconHeight = true;
    SearchButtonBase_IconHeight_Original(pThis, height);
    g_inSearchButtonBase_IconHeight = false;
}

void WINAPI SearchButtonBase_IconHeight_Hook(void* pThis, double height) {
    Wh_Log(L"> height=%f", height);

    FrameworkElement searchElement = nullptr;
    if (!g_unloading && IsSearchIconButton(pThis, &searchElement)) {
        PkSizeSet sizes = PkSizesForElement(searchElement, __FUNCTION__);
        double iconSize = g_smallIconSize ? sizes.iconSmall : sizes.icon;
        if (height != iconSize) {
            Wh_Log(L"Setting height: %f->%f", height, iconSize);
            height = iconSize;
        }
    }

    SearchButtonBase_IconHeight_Original(pThis, height);
}

Controls::Grid GetSearchButtonRootPanel(FrameworkElement buttonElement) {
    auto panelElement =
        FindChildByName(buttonElement, L"SearchBoxButtonRootPanel")
            .try_as<Controls::Grid>();
    if (!panelElement) {
        return nullptr;
    }

    // Only if search icon and not a search box.
    if (FindChildByName(panelElement, L"SearchBoxTextBlock")) {
        return nullptr;
    }

    return panelElement;
}

void SetSearchButtonRootPanelWidth(Controls::Grid panelElement) {
    double buttonWidth = panelElement.Width();
    if (!(buttonWidth > 0)) {
        return;
    }

    auto buttonPadding = panelElement.Padding();

    double defaultWidth = g_smallIconSize ? 32 : 44;
    PkSizeSet sizes = g_unloading ? PkDefaultSizes()
                                  : PkSizesForElement(panelElement, __FUNCTION__);
    double overrideWidth =
        g_unloading ? defaultWidth
                    : (g_smallIconSize ? sizes.buttonSmall : sizes.button);

    double newWidth =
        overrideWidth + buttonPadding.Left + buttonPadding.Right - 4;
    if (newWidth != buttonWidth) {
        Wh_Log(L"Updating MediumTaskbarButtonExtent: %f->%f", buttonWidth,
               newWidth);
        panelElement.Width(newWidth);
    }
}

// The search button applies the button extent to its root panel on template
// apply and on icon height changes, neither of which a settings change has to
// go through, so the width is applied again in the measure pass.
using SearchButtonBase_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
SearchButtonBase_MeasureOverride_t SearchButtonBase_MeasureOverride_Original;
int WINAPI SearchButtonBase_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    Wh_Log(L">");

    FrameworkElement buttonElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(buttonElement));
    if (buttonElement) {
        if (auto panelElement = GetSearchButtonRootPanel(buttonElement)) {
            SetSearchButtonRootPanelWidth(panelElement);
        }
    }

    return SearchButtonBase_MeasureOverride_Original(pThis, size, resultSize);
}

using SearchButtonBase_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
SearchButtonBase_UpdateButtonPadding_t
    SearchButtonBase_UpdateButtonPadding_Original;
void WINAPI SearchButtonBase_UpdateButtonPadding_Hook(void* pThis) {
    Wh_Log(L">");

    if (g_inSearchButtonBase_IconHeight) {
        return;
    }

    // The button extent and the padding are picked by comparing the icon height
    // against the stock 32, which a customized icon size matches by
    // coincidence, so the button is laid out for a posture the rest of the
    // taskbar isn't in, most visibly on a vertical taskbar, which takes the
    // extent for its height. Hand it the stock height of the current posture,
    // which the property setter also applies to the icon element, so restore it
    // right after.
    std::optional<double> prevIconHeight;
    FrameworkElement searchElement = nullptr;
    if (!g_unloading && SearchButtonBase_IconHeight_Original &&
        IsSearchIconButton(pThis, &searchElement)) {
        double postureIconHeight = g_smallIconSize ? 16 : 24;
        // Every write of the property goes through the hook above, so the
        // customized icon size is the height the button has.
        PkSizeSet sizes = PkSizesForElement(searchElement, __FUNCTION__);
        double iconHeight = g_smallIconSize ? sizes.iconSmall : sizes.icon;
        if (iconHeight != postureIconHeight) {
            Wh_Log(L"Setting iconHeight: %f->%f", iconHeight,
                   postureIconHeight);
            prevIconHeight = iconHeight;
            SetSearchButtonIconHeight(pThis, postureIconHeight);
        }
    }

    SearchButtonBase_UpdateButtonPadding_Original(pThis);

    if (prevIconHeight) {
        SetSearchButtonIconHeight(pThis, *prevIconHeight);
    }

    if (g_hasDynamicIconScaling && g_unloading) {
        return;
    }

    FrameworkElement toggleButtonElement = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(toggleButtonElement));
    if (!toggleButtonElement) {
        return;
    }

    auto panelElement = GetSearchButtonRootPanel(toggleButtonElement);
    if (!panelElement) {
        return;
    }

    SetSearchButtonRootPanelWidth(panelElement);
}

// The hooked setters are folded with the ones of other element types, and other
// elements are given the posture height as well, such as the running indicator,
// whose small posture extent is 16.
bool IsProgressBarPostureWidth(void* pThis, double width) {
    return g_taskListButtonPostureIconHeight &&
           width == g_taskListButtonPostureIconHeight &&
           IsRuntimeClass(pThis, L"Microsoft.UI.Xaml.Controls.ProgressBar");
}

using ProgressBar_Width_t = void(WINAPI*)(void* pThis, double width);
ProgressBar_Width_t ProgressBar_Width_Original;
void WINAPI ProgressBar_Width_Hook(void* pThis, double width) {
    Wh_Log(L"> width=%f", width);

    if (IsProgressBarPostureWidth(pThis, width)) {
        width = g_taskListButtonCustomIconHeight;
        Wh_Log(L"Setting width: %f->%f", g_taskListButtonPostureIconHeight,
               width);
    }

    ProgressBar_Width_Original(pThis, width);
}

// The width setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t ProgressBar_SetDouble_Original;
void WINAPI ProgressBar_SetDouble_Hook(void* pThis,
                                       void* method,
                                       double* value) {
    if (IsProgressBarPostureWidth(pThis, *value) &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutWidthOffset) {
        double width = g_taskListButtonCustomIconHeight;
        Wh_Log(L"Setting width: %f->%f", *value, width);
        ProgressBar_SetDouble_Original(pThis, method, &width);
        return;
    }

    ProgressBar_SetDouble_Original(pThis, method, value);
}

using SHAppBarMessage_t = decltype(&SHAppBarMessage);
SHAppBarMessage_t SHAppBarMessage_Original;
auto WINAPI SHAppBarMessage_Hook(DWORD dwMessage, PAPPBARDATA pData) {
    auto ret = SHAppBarMessage_Original(dwMessage, pData);

    // This is used to position secondary taskbars.
    if (dwMessage == ABM_QUERYPOS && ret && !IsVerticalTaskbar() &&
        g_heightActive) {
        Wh_Log(L">");

        // The window's own monitor, so each taskbar gets its monitor's height.
        HMONITOR monitor = (HMONITOR)GetProp(pData->hWnd, L"TaskbarMonitor");
        UINT dpiX = 0;
        UINT dpiY = 0;

        if (monitor) {
            GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
        }

        if (dpiY) {
            pData->rc.top =
                pData->rc.bottom -
                MulDiv(PkHeightForMonitor(monitor, __FUNCTION__), dpiY, 96);
        } else {
            Wh_Log(
                L"Error: Can't get monitor DPI: monitor=%p, window=%08X (%s)",
                monitor, (DWORD)(DWORD_PTR)pData->hWnd,
                [pData] {
                    WCHAR className[64] = L"";
                    GetClassName(pData->hWnd, className, ARRAYSIZE(className));
                    return std::wstring(className);
                }()
                    .c_str());
        }
    }

    return ret;
}

using SendMessageTimeoutW_t = decltype(&SendMessageTimeoutW);
SendMessageTimeoutW_t SendMessageTimeoutW_Original;
LRESULT WINAPI SendMessageTimeoutW_Hook(HWND hWnd,
                                        UINT Msg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        UINT fuFlags,
                                        UINT uTimeout,
                                        PDWORD_PTR lpdwResult) {
    if (g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId ==
            GetCurrentThreadId() &&
        !g_unloading && Msg == WM_GETICON && wParam == ICON_BIG &&
        (g_smallIconSize ? g_settings.iconSizeSmall : g_settings.iconSize) <=
            16) {
        Wh_Log(L">");
        wParam = ICON_SMALL2;
    }

    LRESULT ret = SendMessageTimeoutW_Original(hWnd, Msg, wParam, lParam,
                                               fuFlags, uTimeout, lpdwResult);

    return ret;
}

void LoadSettings() {
    g_settings.taskbarHeight = Wh_GetIntSetting(L"TaskbarHeight");
    if (g_settings.taskbarHeight < 6) {
        g_settings.taskbarHeight = 6;
    } else if (g_settings.taskbarHeight > 600) {
        g_settings.taskbarHeight = 600;
    }

    g_settings.iconSize = Wh_GetIntSetting(L"IconSize");
    g_settings.taskbarButtonWidth = Wh_GetIntSetting(L"TaskbarButtonWidth");
    g_settings.iconSizeSmall = Wh_GetIntSetting(L"IconSizeSmall");
    g_settings.taskbarButtonWidthSmall =
        Wh_GetIntSetting(L"TaskbarButtonWidthSmall");

    PkHeightConfig config;
    config.defaultHeight = g_settings.taskbarHeight;

    // The list ends at the first row with an empty monitor text.
    for (int i = 0; i < 64; i++) {
        PCWSTR monitor = Wh_GetStringSetting(L"MonitorOverrides[%d].Monitor", i);
        bool end = !monitor || !*monitor;
        if (!end) {
            PkMonitorOverride o;
            o.enabled =
                Wh_GetIntSetting(L"MonitorOverrides[%d].Enabled", i) != 0;
            o.monitor = monitor;
            o.height =
                Wh_GetIntSetting(L"MonitorOverrides[%d].TaskbarHeight", i);
            if (o.height != 0) {
                o.height = std::clamp(o.height, 6, 600);
            }

            auto readSize = [i](PCWSTR name) {
                WCHAR key[80];
                swprintf(key, ARRAYSIZE(key), L"MonitorOverrides[%d].%ls", i,
                         name);
                int value = Wh_GetIntSetting(key);
                return value > 0 ? std::clamp(value, 4, 256) : 0;
            };
            o.iconSize = readSize(L"IconSize");
            o.buttonWidth = readSize(L"TaskbarButtonWidth");
            o.iconSizeSmall = readSize(L"IconSizeSmall");
            o.buttonWidthSmall = readSize(L"TaskbarButtonWidthSmall");
            o.autoSizes =
                Wh_GetIntSetting(L"MonitorOverrides[%d].AutoSizes", i) != 0;

            Wh_Log(L"Override %d: enabled=%d monitor=%s height=%d sizes=%d/%d/%d/%d "
                   L"auto=%d",
                   i, o.enabled, o.monitor.c_str(), o.height, o.iconSize,
                   o.buttonWidth, o.iconSizeSmall, o.buttonWidthSmall,
                   o.autoSizes);
            config.overrides.push_back(std::move(o));
        }

        if (monitor) {
            Wh_FreeStringSetting(monitor);
        }

        if (end) {
            break;
        }
    }

    // The existing buttons' widths are changed only while this is set. It
    // must not depend on ApplySettings having found a taskbar: when Explorer
    // starts with the mod already loaded there is none yet, and the buttons
    // created afterwards would keep the stock width (found live, Test C).
    if (PkButtonWidthsCustomized(config.overrides, PkDefaultSizes())) {
        g_taskbarButtonWidthCustomized = true;
    }

    {
        std::lock_guard<std::mutex> lock(g_pkConfigMutex);
        g_pkConfig = std::move(config);
    }

    PkInvalidate(kPkEventSettingsChanged);
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

bool ProtectAndMemcpy(DWORD protect, void* dst, const void* src, size_t size) {
    DWORD oldProtect;
    if (!VirtualProtect(dst, size, protect, &oldProtect)) {
        return false;
    }

    memcpy(dst, src, size);
    VirtualProtect(dst, size, oldProtect, &oldProtect);
    return true;
}

void ApplySettings() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        Wh_Log(L"No taskbar found");
        g_heightActive = true;
        return;
    }

    Wh_Log(L"Applying settings for taskbar %08X",
           (DWORD)(DWORD_PTR)hTaskbarWnd);

    PkInvalidate(kPkEventSettingsChanged);
    PkLogMonitors();

    g_applyingSettings = true;

    // First report every height one pixel too small, to force a UI refresh
    // even for heights which don't change, then the real ones. Unloading and
    // vertical taskbars only need the final step.
    bool vertical = IsVerticalTaskbar();
    for (int step = vertical || g_unloading ? 1 : 0; step < 2; step++) {
        g_heightActive = true;
        g_heightDelta = step == 0 ? -1 : 0;
        g_pendingMeasureOverride = true;

        // Windows 11 version 21H2 reads a single global constant, so it can't
        // be made per-monitor there; it gets the default height.
        if (!TaskbarConfiguration_GetFrameSize_Original &&
            double_48_value_Original) {
            double tempTaskbarHeight = PkDefaultHeight();
            ProtectAndMemcpy(PAGE_READWRITE, double_48_value_Original,
                             &tempTaskbarHeight, sizeof(double));
        }

        // Trigger TrayUI::_HandleSettingChange.
        SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE,
                    0);

        if (!vertical) {
            // Wait for the change to apply.
            for (int i = 0; i < 100; i++) {
                if (!g_pendingMeasureOverride) {
                    break;
                }

                Sleep(100);
            }
        } else {
            g_pendingMeasureOverride = false;
        }
    }

    g_heightDelta = 0;

    HWND hReBarWindow32 =
        FindWindowEx(hTaskbarWnd, nullptr, L"ReBarWindow32", nullptr);
    if (hReBarWindow32) {
        HWND hMSTaskSwWClass =
            FindWindowEx(hReBarWindow32, nullptr, L"MSTaskSwWClass", nullptr);
        if (hMSTaskSwWClass) {
            // Trigger CTaskBand::_HandleSyncDisplayChange.
            SendMessage(hMSTaskSwWClass, 0x452, 3, 0);
        }
    }

    g_applyingSettings = false;
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
            &TaskbarSettings_Size_SystemTray_Original,
            TaskbarSettings_Size_SystemTray_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2, inlined sometimes.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
            true,     // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::SystemTray::SystemTrayFrame,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::SystemTray::SystemTrayFrame const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
            &SystemTrayFrame_SetDouble_Original,
            SystemTrayFrame_SetDouble_Hook,
            true,  // From SystemTray.dll 2609.4001.0.6000.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetStyle(void * *))"},
            &SystemTrayFrame_GetStyle_Original,
            SystemTrayFrame_GetStyle_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetShowDesktopButtonColumnWidth(double *))"},
            &SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original,
            SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::implementation::SystemTrayFrame>::Height(void)const )"},
            &SystemTrayFrame_Height_get_Original,
            SystemTrayFrame_Height_get_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElementOverrides<struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size const &)const )"},
            &FrameworkElementOverrides_MeasureOverride_Original,
            FrameworkElementOverrides_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    if (SystemTrayController_UpdateFrameSize_SymbolAddress) {
        SystemTrayController_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }

    return true;
}

bool HookTaskbarViewDllSymbols(HMODULE module,
                               bool hookSystemTraySymbolsInline) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] =  //
        {
            {
                // For Windows 11 version 21H2.
                {LR"(__real@4048000000000000)"},
                &double_48_value_Original,
                nullptr,
                true,
            },
            {
                {
                    LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )",

                    // Windows 11 version 21H2.
                    LR"(public: struct winrt::Windows::Foundation::IInspectable __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )",
                },
                &ResourceDictionary_Lookup_TaskbarView_Original,
                ResourceDictionary_Lookup_TaskbarView_Hook,
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListItemViewModel,struct winrt::Taskbar::ITaskListItemViewModel>::GetIconHeight(void *,double *))"},
                &TaskListItemViewModel_GetIconHeight_Original,
                TaskListItemViewModel_GetIconHeight_Hook,
                true,  // Gone in KB5040527 (Taskbar.View.dll 2124.16310.10.0).
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::GetIconHeight(void *,double *))"},
                &TaskListGroupViewModel_GetIconHeight_Original,
                TaskListGroupViewModel_GetIconHeight_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Hook,
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(double))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_double_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_double_Hook,
                true,  // From Windows 11 version 22H2.
            },
            {
                {LR"(public: double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(void))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_method_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_method_Hook,
                true,  // From KB5044384 (October 2024).
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::IconHeight(double))"},
                &TaskListButton_IconHeight_Original,
                nullptr,
                true,  // From KB5058499 (May 2025).
            },
            {
                {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
                &TaskbarSettings_Size_TaskbarView_Original,
                TaskbarSettings_Size_TaskbarView_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                &TaskbarConfiguration_GetFrameSize_Original,
                TaskbarConfiguration_GetFrameSize_Hook,
                true,  // From Windows 11 version 22H2.
            },
#ifdef _M_ARM64
            // In ARM64, the TaskbarConfiguration::GetFrameSize function is
            // inlined. As a workaround, hook
            // TaskbarConfiguration::UpdateFrameSize which its inlined in and do
            // some ugly assembly tinkering.
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::UpdateFrameSize(void))"},
                &TaskbarConfiguration_UpdateFrameSize_SymbolAddress,
                nullptr,  // Hooked manually, we need the symbol address.
            },
            {
                {LR"(public: void __cdecl winrt::event<struct winrt::delegate<> >::operator()<>(void))"},
                &Event_operator_call_Original,
                Event_operator_call_Hook,
            },
#endif
            {
                {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::MaxHeight(double)const )"},
                &TaskbarFrame_MaxHeight_double_Original,
                nullptr,
                true,  // From Windows 11 version 22H2.
            },
            {
                {
                    LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )",

                    // Windows 11 version 21H2.
                    LR"(public: void __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )",
                },
                &TaskbarFrame_Height_double_Original,
                TaskbarFrame_Height_double_Hook,
                true,  // Gone in Windows 11 version 24H2.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnGroupingModeChanged(void))"},
                &TaskbarController_OnGroupingModeChanged_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::UpdateFrameHeight(void))"},
                &TaskbarController_UpdateFrameHeight_Original,
                TaskbarController_UpdateFrameHeight_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
                &TaskbarFrame_MeasureOverride_Original,
                TaskbarFrame_MeasureOverride_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::UpdateIsSmallFrame(bool))"},
                &TaskbarFrame_UpdateIsSmallFrame_Original,
                TaskbarFrame_UpdateIsSmallFrame_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                // Calls GetFrameSize for its frame (per-monitor sizing only).
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::OnElementPrepared(struct winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater const &,struct winrt::Microsoft::UI::Xaml::Controls::ItemsRepeaterElementPreparedEventArgs const &))"},
                &TaskbarFrame_OnElementPrepared_Original,
                TaskbarFrame_OnElementPrepared_Hook,
                true,  // Optional, only improves per-monitor sizing.
            },
#ifndef _M_ARM64
            {
                // Stores GetFrameSize's result in the configuration of one
                // taskbar (per-monitor sizing only). On ARM64 it is hooked
                // manually below, as GetFrameSize is inlined in it.
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::UpdateFrameSize(void))"},
                &TaskbarConfiguration_UpdateFrameSize_x64_Original,
                TaskbarConfiguration_UpdateFrameSize_x64_Hook,
                true,  // Optional, only improves per-monitor sizing.
            },
#endif
            {
                {LR"(public: struct winrt::Taskbar::implementation::TaskbarFrameMetrics __cdecl winrt::Taskbar::implementation::TaskbarFrame::GetMetrics(void)const )"},
                &TaskbarFrame_GetMetrics_Original,
                TaskbarFrame_GetMetrics_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateButtonPadding(void))"},
                &TaskListButton_UpdateButtonPadding_Original,
                TaskListButton_UpdateButtonPadding_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::OverlayIcon(struct winrt::Windows::Storage::Streams::IRandomAccessStream const &))"},
                &TaskListButton_OverlayIcon_Original,
                TaskListButton_OverlayIcon_Hook,
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateBadge(void))"},
                &TaskListButton_UpdateBadge_Original,
                TaskListButton_UpdateBadge_Hook,
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateMultiWindowClip(void))"},
                &TaskListButton_UpdateMultiWindowClip_Original,
                TaskListButton_UpdateMultiWindowClip_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::CreateMultiWindowClip(void))"},
                &TaskListButton_CreateMultiWindowClip_Original,
                TaskListButton_CreateMultiWindowClip_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateIconColumnDefinition(void))"},
                &TaskListButton_UpdateIconColumnDefinition_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
                &TaskListButton_UpdateVisualStates_Original,
                TaskListButton_UpdateVisualStates_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Microsoft::Windows::Taskbar::implementation::TaskbarComponentHost::IconHeight(double))"},
                &TaskbarComponentHost_IconHeight_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Microsoft::Windows::Taskbar::implementation::TaskbarComponentHost::UpdateDefaultWidth(void))"},
                &TaskbarComponentHost_UpdateDefaultWidth_Original,
                TaskbarComponentHost_UpdateDefaultWidth_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: double __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::IconHeight(void)const )"},
                &ExperienceToggleButton_IconHeight_get_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::IconHeight(double))"},
                &ExperienceToggleButton_IconHeight_set_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
                &ExperienceToggleButton_UpdateButtonPadding_Original,
                ExperienceToggleButton_UpdateButtonPadding_Hook,
            },
            {
                // Sizes the progress indicator of a taskbar button.
                {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar>::Width(double)const )"},
                &ProgressBar_Width_Original,
                ProgressBar_Width_Hook,
                true,  // From Windows 11 version 22H2.
            },
            {
                {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
                &ProgressBar_SetDouble_Original,
                ProgressBar_SetDouble_Hook,
                true,  // From Taskbar.View.dll 2609.10000.100.6000.
            },
    };

    // On older Taskbar.View.dll versions (before the SystemTray types moved out
    // into SystemTray.dll), these SystemTray symbols live in Taskbar.View.dll
    // itself, so include them in the same hook batch when
    // hookSystemTraySymbolsInline is set.

    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooksSystemTray[] = {
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2, inlined sometimes.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
            true,     // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetStyle(void * *))"},
            &SystemTrayFrame_GetStyle_Original,
            SystemTrayFrame_GetStyle_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetShowDesktopButtonColumnWidth(double *))"},
            &SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original,
            SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::implementation::SystemTrayFrame>::Height(void)const )"},
            &SystemTrayFrame_Height_get_Original,
            SystemTrayFrame_Height_get_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElementOverrides<struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size const &)const )"},
            &FrameworkElementOverrides_MeasureOverride_Original,
            FrameworkElementOverrides_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };

    // Alias for the extract_mod_symbols.py script.
    using COMBINED_SH = WindhawkUtils::SYMBOL_HOOK;
    COMBINED_SH allHooks[  //
        ARRAYSIZE(symbolHooks) + ARRAYSIZE(symbolHooksSystemTray)];
    int index = 0;

    for (auto& hook : symbolHooks) {
        allHooks[index++] = std::move(hook);
    }

    if (hookSystemTraySymbolsInline) {
        for (auto& hook : symbolHooksSystemTray) {
            allHooks[index++] = std::move(hook);
        }
    }

    if (!HookSymbols(module, allHooks, index)) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    if (TaskListButton_IconHeight_Original) {
        TaskListButton_IconHeight_InitOffsets();
    }
    if (TaskbarComponentHost_IconHeight_Original) {
        TaskbarComponentHost_IconHeight_InitOffsets();
    }

#ifdef _M_ARM64
    if (TaskbarConfiguration_UpdateFrameSize_SymbolAddress) {
        TaskbarConfiguration_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            TaskbarConfiguration_UpdateFrameSize_SymbolAddress,
            TaskbarConfiguration_UpdateFrameSize_Hook,
            &TaskbarConfiguration_UpdateFrameSize_Original);
    }
#endif

    if (hookSystemTraySymbolsInline &&
        SystemTrayController_UpdateFrameSize_SymbolAddress) {
        SystemTrayController_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }

    if (TaskbarController_OnGroupingModeChanged_Original) {
        TaskbarController_OnGroupingModeChanged_InitOffsets();
    }

    if (TaskListButton_UpdateIconColumnDefinition_Original) {
        TaskListButton_UpdateIconColumnDefinition_InitOffsets();
    }

    constexpr UINT kDynamicIconScaling = 29785184;
    if (TaskbarConfiguration_GetIconHeightInViewPixels_method_Original &&
        IsOsFeatureEnabled(kDynamicIconScaling).value_or(true)) {
        g_hasDynamicIconScaling = true;
        Wh_Log(L"Dynamic icon scaling is enabled");
    }

    return true;
}

bool HookSearchUxUiDllSymbols(HMODULE module) {
    // SearchUx.UI.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )"},
            &ResourceDictionary_Lookup_SearchUxUi_Original,
            ResourceDictionary_Lookup_SearchUxUi_Hook,
        },
        {
            {LR"(public: void __cdecl winrt::SearchUx::SearchUI::implementation::SearchButtonBase::IconHeight(double))"},
            &SearchButtonBase_IconHeight_Original,
            SearchButtonBase_IconHeight_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(protected: virtual void __cdecl winrt::SearchUx::SearchUI::implementation::SearchButtonBase::UpdateButtonPadding(void))"},
            &SearchButtonBase_UpdateButtonPadding_Original,
            SearchButtonBase_UpdateButtonPadding_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SearchUx::SearchUI::implementation::SearchButtonBase,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SearchButtonBase_MeasureOverride_Original,
            SearchButtonBase_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            // Pre-DynamicIconScaling.
            {LR"(void __cdecl IconUtils::GetIconSize(bool,enum IconUtils::IconType,struct tagSIZE *))"},
            &IconUtils_GetIconSize_Original,
            IconUtils_GetIconSize_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual bool __cdecl IconContainer::IsStorageRecreationRequired(class CCoSimpleArray<unsigned int,4294967294,class CSimpleArrayStandardCompareHelper<unsigned int> > const &,enum IconContainerFlags))"},
            &IconContainer_IsStorageRecreationRequired_Original,
            IconContainer_IsStorageRecreationRequired_Hook,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::GetMinSize(struct HMONITOR__ *,struct tagSIZE *))"},
            &TrayUI_GetMinSize_Original,
            TrayUI_GetMinSize_Hook,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
            &TaskbarSettings_Size_TaskbarDll_Original,
            TaskbarSettings_Size_TaskbarDll_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual unsigned __int64 __cdecl CIconLoadingFunctions::GetClassLongPtrW(struct HWND__ *,int))"},
            &CIconLoadingFunctions_GetClassLongPtrW_Original,
            CIconLoadingFunctions_GetClassLongPtrW_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual int __cdecl CIconLoadingFunctions::SendMessageCallbackW(struct HWND__ *,unsigned int,unsigned __int64,__int64,void (__cdecl*)(struct HWND__ *,unsigned int,unsigned __int64,__int64),unsigned __int64))"},
            &CIconLoadingFunctions_SendMessageCallbackW_Original,
            CIconLoadingFunctions_SendMessageCallbackW_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(static  ShellIconLoaderV2::LoadAsyncIcon$_ResumeCoro$1())"},
            &ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original,
            ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Hook,
            true,
        },
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
            nullptr,
            true,  // Only for the XAML root resolver, optional.
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl TrayUI::_StuckTrayChange(void))"},
            &TrayUI__StuckTrayChange_Original,
        },
        {
            {LR"(public: void __cdecl TrayUI::_HandleSettingChange(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &TrayUI__HandleSettingChange_Original,
            TrayUI__HandleSettingChange_Hook,
        },
    };

    if (!HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // treat Taskbar.View.dll as the host at this version and above.
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

HMODULE GetSearchUxUiModuleHandle() {
    return GetModuleHandle(L"SearchUx.UI.dll");
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module) {
        return module;
    }

    // SystemTray.dll - skipped here when the resolved module is actually an
    // older Taskbar.View.dll (the block below hooks both in a single batch).
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        module != GetTaskbarViewModuleHandle() &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSystemTraySymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }

    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        // If SystemTray.dll wasn't loaded above and this Taskbar.View.dll is an
        // older version that hosts SystemTray symbols inline, hook them in the
        // same batch.
        bool hookSystemTraySymbolsInline =
            !g_systemTrayModuleHooked &&
            GetSystemTrayModuleHandle() == module &&
            !g_systemTrayModuleHooked.exchange(true);

        if (HookTaskbarViewDllSymbols(module, hookSystemTraySymbolsInline)) {
            Wh_ApplyHookOperations();
        }
    }

    if (!g_searchUxUiDllLoaded && GetSearchUxUiModuleHandle() == module &&
        !g_searchUxUiDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSearchUxUiDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }

    return module;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    bool delayLoadingNeeded = false;

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        // For older Taskbar.View.dll builds the resolved module is the same
        // Taskbar.View.dll handle - in that case, defer hooking SystemTray
        // symbols until HookTaskbarViewDllSymbols runs below so it can do them
        // in a single HookSymbols batch.
        if (systemTrayModule != GetTaskbarViewModuleHandle()) {
            g_systemTrayModuleHooked = true;
            if (!HookSystemTraySymbols(systemTrayModule)) {
                return FALSE;
            }
        }
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        bool hookSystemTraySymbolsInline =
            !g_systemTrayModuleHooked &&
            GetSystemTrayModuleHandle() == taskbarViewModule;
        if (hookSystemTraySymbolsInline) {
            g_systemTrayModuleHooked = true;
        }
        if (!HookTaskbarViewDllSymbols(taskbarViewModule,
                                       hookSystemTraySymbolsInline)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar view module not loaded yet");
        delayLoadingNeeded = true;
    }

    // SystemTray.dll may load after Taskbar.View.dll on newer Windows 11
    // builds, so make sure the LoadLibraryExW hook is installed to catch it.
    if (!g_systemTrayModuleHooked) {
        delayLoadingNeeded = true;
    }

    if (HMODULE searchUxUiModule = GetSearchUxUiModuleHandle()) {
        g_searchUxUiDllLoaded = true;
        if (!HookSearchUxUiDllSymbols(searchUxUiModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Search UX UI module not loaded yet");
        delayLoadingNeeded = true;
    }

    if (delayLoadingNeeded) {
        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    WindhawkUtils::SetFunctionHook(SHAppBarMessage, SHAppBarMessage_Hook,
                                   &SHAppBarMessage_Original);

    WindhawkUtils::SetFunctionHook(SendMessageTimeoutW,
                                   SendMessageTimeoutW_Hook,
                                   &SendMessageTimeoutW_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (systemTrayModule != GetTaskbarViewModuleHandle() &&
                !g_systemTrayModuleHooked.exchange(true)) {
                Wh_Log(L"Got system tray module");

                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    if (!g_taskbarViewDllLoaded) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoaded.exchange(true)) {
                Wh_Log(L"Got Taskbar.View.dll");

                bool hookSystemTraySymbolsInline =
                    !g_systemTrayModuleHooked &&
                    GetSystemTrayModuleHandle() == taskbarViewModule &&
                    !g_systemTrayModuleHooked.exchange(true);

                if (HookTaskbarViewDllSymbols(taskbarViewModule,
                                              hookSystemTraySymbolsInline)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    if (!g_searchUxUiDllLoaded) {
        if (HMODULE searchUxUiModule = GetSearchUxUiModuleHandle()) {
            if (!g_searchUxUiDllLoaded.exchange(true)) {
                Wh_Log(L"Got SearchUx.UI.dll");

                if (HookSearchUxUiDllSymbols(searchUxUiModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    ApplySettings();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    PkLogStats();
    PkLogUnscopedSummary();

    ApplySettings();
}

void Wh_ModUninit() {
    Wh_Log(L">");

    while (g_hookCallCounter > 0) {
        Sleep(100);
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();

    ApplySettings();
}
