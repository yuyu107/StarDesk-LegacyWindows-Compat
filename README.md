# StarDesk Legacy Windows Compatibility

[简体中文](README_zh-CN.md) | [Releases](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/releases) | [Report an issue](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/issues)

An unofficial compatibility project for **StarDesk**, the international edition of NetEase UU Remote (网易UU远程), targeting Windows 7, Windows 8 and Windows 8.1 (x64).

This is a companion project to [UU-Remote-Win7-Compat](https://github.com/yuyu107/UU-Remote-Win7-Compat), which targets the Chinese edition. The patches are not interchangeable.

## What it does

- Addresses the missing `USER32.dll!GetDpiForWindow` startup dependency using an application-local compatibility DLL.
- Enables the tested remote-session initiation path on Windows 7 without globally spoofing the Windows version.
- Does not require VXKex or replace Windows system DLLs or drivers.
- Provides a graphical folder picker, automatic language selection, 11 interface languages, executable hash validation, and backup/restore scripts.

## Compatibility status

| Operating system | Startup | Remote screen viewing |
| --- | --- | --- |
| Windows 7 SP1 x64 | Confirmed | Confirmed |
| Windows 8 x64 | Experimental, untested | Untested |
| Windows 8.1 x64 | Confirmed | Confirmed |

Full keyboard/mouse control, audio, remote hosting, virtual devices and terminal features have not been comprehensively verified. Windows 8 support is based on the API and version-check analysis, not a runtime test. 32-bit Windows is not supported.

## Installation

1. Install the original StarDesk client from [its official website](https://www.stardesk.net/).
2. Obtain the matching compatibility package from Releases when available, and extract it.
3. Exit StarDesk completely and detach any debugger.
4. Run `Install.cmd` as administrator. Select a language, then select either the StarDesk installation folder or its `bin` folder.
5. Confirm the detected executable path and launch StarDesk after installation.

To undo the patch, close StarDesk and run `Restore.cmd` as administrator. The tool retains an original backup and rejects unknown executable hashes. Compatibility is version-specific; it is not a universal patch for every StarDesk release.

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
