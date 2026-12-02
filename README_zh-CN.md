# StarDesk 旧版 Windows 兼容补丁

[English](README.md) | [版本发布](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/releases) | [问题反馈](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/issues)

本项目是面向 StarDesk（网易 UU 远程海外版）的非官方兼容项目，目标系统为 Windows 7、8 和 8.1 x64。

本项目与 [UU-Remote-Win7-Compat](https://github.com/yuyu107/UU-Remote-Win7-Compat) 为关联项目，后者面向国内版 UU 远程。两者的补丁不可混用。

## 主要功能

- 使用应用私有兼容 DLL 解决 `USER32.dll!GetDpiForWindow` 缺失导致的启动失败。
- 对 Win7 已验证的远控发起流程提供局部兼容处理，不全局伪装系统版本。
- 无需 VXKex，不替换系统 DLL，不修改驱动。
- 提供 11 种界面语言、系统语言自动识别、图形化文件夹选择、文件哈希校验、备份与恢复功能。

## 兼容性状态

| 操作系统 | 启动 | 远程屏幕观看 |
| --- | --- | --- |
| Windows 7 SP1 x64 | 已验证 | 已验证 |
| Windows 8 x64 | 实验性支持，未实测 | 未实测 |
| Windows 8.1 x64 | 已验证 | 已验证 |

完整键鼠操作、声音、被控端、虚拟设备及远程终端等功能尚未全面验证。Windows 8 的适配依据 API 和版本判断分析，尚无实际运行结果。不支持 32 位系统。

## 使用方法

1. 从 [StarDesk 官网](https://www.stardesk.net/) 安装原版软件。
2. 在版本发布页面获取与当前程序匹配的兼容补丁（发布后），解压。
3. 完全退出 StarDesk，并解除调试器附加。
4. 以管理员身份运行 `Install.cmd`，选择语言与安装目录（直接选择 `bin` 目录也可以）。
5. 确认目标程序路径，安装成功后正常启动 StarDesk。

恢复时，退出软件并以管理员身份运行 `Restore.cmd`。工具会校验文件哈希并保留原始备份，遇到未知版本将拒绝修改。

## 支持语言

英语、简体中文、繁体中文、日语、韩语、德语、法语、巴西葡萄牙语、越南语、泰语、印度尼西亚语。系统原生对话框和底层错误可能仍使用操作系统语言。

## 注意事项

- 修改程序会使原 EXE 数字签名失效；软件更新可能覆盖补丁。
- 仅在自己的设备或明确获得授权的设备上使用远控，仍需正常完成登录及设备授权。
- 本项目不能恢复旧版 Windows 的安全更新，也不保证所有软件功能可用。
- 本项目独立维护，与 StarDesk、GearUP 和网易无官方隶属关系，不分发原版专有 EXE。
- [MIT 许可证](LICENSE) 仅适用于本项目原创代码与文档，不适用于第三方专有软件。
