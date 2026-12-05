# StarDesk Legacy Windows Compatibility

[简体中文](README_zh-CN.md) | [Releases](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/releases) | [Report an issue](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/issues)

An unofficial compatibility project for **StarDesk**, the international edition of NetEase UU Remote (网易UU远程), targeting Windows 7, Windows 8 and Windows 8.1 (x64).

This is a companion project to [UU-Remote-Win7-Compat](https://github.com/yuyu107/UU-Remote-Win7-Compat), which targets the Chinese edition. The patches are not interchangeable.

## Known issues and solutions

### 1. StarDesk fails to start on older Windows

**Affected systems:** Windows 7, Windows 8 and Windows 8.1 (x64).

The following Windows loader error may appear when launching StarDesk:

```text
StarDesk.exe - Entry Point Not Found
The procedure entry point GetDpiForWindow could not be located
in the dynamic link library USER32.dll.
```

**Cause:** The tested StarDesk executable directly imports `GetDpiForWindow`, a DPI-related API introduced in Windows 10 version 1607. Older versions of Windows cannot resolve that import, so the program fails before its main window opens. See [Microsoft's API documentation](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getdpiforwindow).

**Solution:** The compatibility package supplies an application-local DPI shim using older Windows APIs. It uses `GetDeviceCaps` on Windows 7/8 and `GetDpiForMonitor` with a fallback on Windows 8.1. The original Windows system DLL is left untouched. The DPI behavior is an approximation of the newer API, not a complete implementation.

### 2. Windows 7 cannot initiate remote control

**Affected system:** Windows 7 SP1 x64.

Even after the startup problem is resolved, StarDesk may display:

> Windows 7 devices do not support initiating remote control.

**Cause:** Analysis of the tested client identified a Windows version check requiring Windows 8 (NT 6.2) or later in the remote-session initiation path. This is separate from the missing DPI API.

**Solution:** The Windows 7 compatibility package includes a targeted compatibility adjustment for the affected client path. It does not globally spoof the Windows version or change account authentication or device authorization. Remote screen viewing was successfully tested after the adjustment; full remote-control functionality has not been comprehensively verified.

Windows 8 and 8.1 do not require this additional adjustment.

## What it does

- Addresses the missing `USER32.dll!GetDpiForWindow` startup dependency using an application-local compatibility DLL.
- Enables the tested remote-session initiation path on Windows 7 without globally spoofing the Windows version.
- Does not require VXKex or replace Windows system DLLs or drivers.
- Provides a graphical folder picker, automatic language selection, 11 interface languages, executable hash validation, and backup/restore scripts.

## Compatibility status

**Latest release: [v1.1.0](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/releases/tag/v1.1.0)** — multi-version support.

| StarDesk build | OS | Startup | Remote screen viewing |
| --- | --- | --- | --- |
| 2.0.0.268 | Windows 7 SP1 x64 | Confirmed | Confirmed |
| 2.0.0.268 | Windows 8.1 x64 | Confirmed | Confirmed |
| 2.0.1.283 | Windows 7 SP1 x64 | Confirmed (v1.1.0) | Not tested |
| 2.0.1.283 | Windows 8 / 8.1 x64 | Not runtime-tested | Not tested |
| Future builds | Legacy Windows x64 | Experimental detection | Not tested |

The OS-level summary below includes earlier verified builds, not every client version.

| Operating system | Startup | Remote screen viewing |
| --- | --- | --- |
| Windows 7 SP1 x64 | Confirmed | Confirmed |
| Windows 8 x64 | Experimental, untested | Untested |
| Windows 8.1 x64 | Confirmed | Confirmed |

Full keyboard/mouse control, audio, remote hosting, virtual devices and terminal features have not been comprehensively verified. Windows 8 support is based on the API and version-check analysis, not a runtime test. 32-bit Windows is not supported.

## Installation

1. Install the original StarDesk client from [its official website](https://www.stardesk.net/).
2. Obtain the matching compatibility package from Releases, and extract it.
3. Exit StarDesk completely and detach any debugger.
4. Run `Install.cmd` as administrator. Select a language, then select either the StarDesk installation folder or its `bin` folder.
5. Confirm the detected executable path and launch StarDesk after installation.

To undo the patch, close StarDesk and run `Restore.cmd` as administrator. Starting with v1.1.0, the tool uses dynamic PE import analysis and compatibility checks, and maintains separate original backups for different builds. Unregistered builds may be considered experimentally after structural checks and explicit user confirmation; ambiguous or incompatible builds are rejected. Future versions are not guaranteed to work.

## Languages

English, Simplified Chinese, Traditional Chinese, Japanese, Korean, German, French, Brazilian Portuguese, Vietnamese, Thai and Indonesian. Native Windows dialogs and low-level errors may still follow the operating system language.

## Important notes

- Modifying the application executable invalidates its original digital signature. Application updates may overwrite the patch.
- Use remote access only on your own devices or devices for which you have explicit authorization. Normal account authentication and device authorization are still required.
- Legacy Windows versions are no longer generally supported by Microsoft. This project does not restore OS security updates or guarantee full functionality.
- This is an independent project, not affiliated with StarDesk, GearUP or NetEase. No original proprietary StarDesk executable is distributed here.
- The [MIT License](LICENSE) applies to the original project code and documentation, not to third-party proprietary software.

## Related project

[UU-Remote-Win7-Compat](https://github.com/yuyu107/UU-Remote-Win7-Compat) — compatibility research for the Chinese edition of UU Remote.
