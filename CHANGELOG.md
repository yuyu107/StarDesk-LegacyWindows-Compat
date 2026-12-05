# Changelog

## v1.1.0

- Added multi-version support for StarDesk 2.0.0.268 and 2.0.1.283.
- Dynamic PE import analysis and compatibility checks; experimental support for unregistered builds after explicit confirmation.
- Separate original backups for different builds.
- Retains the graphical folder picker and 11 interface languages; new experimental-build confirmation text is available in English, Simplified Chinese and Traditional Chinese.
- Post-release runtime feedback: StarDesk 2.0.1.283 successfully opens on Windows 7 SP1 x64 with v1.1.0. Remote sessions, input and audio were not tested on this build. Windows 8 and 8.1 runtime testing for 2.0.1 remains pending.
- Future builds are not guaranteed to work.

## v1.0.0 (pre-release)

Initial public compatibility package, based on Stage 6B2.

- Windows 7 SP1 and Windows 8.1 x64: startup and remote screen viewing verified during compatibility research.
- Windows 8 x64: experimental DPI compatibility; runtime testing pending.
- Application-local DPI compatibility shims.
- Windows 7 remote-session initiation compatibility.
- Graphical folder selection accepting either the installation root or bin directory.
- 11 interface languages, automatic language detection, SHA-256 checks, backup and restore.
- Legacy PowerShell compatibility.

Known limitations: full remote-control input, audio, hosting, and additional drivers/features are not comprehensively tested. In v1.0.0, compatibility was limited to known executable hashes.
