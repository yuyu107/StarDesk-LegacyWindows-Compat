# StarDesk 旧版 Windows 兼容补丁

[English](README.md) | [版本发布](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/releases) | [问题反馈](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/issues)

本项目是面向 StarDesk（网易 UU 远程海外版）的非官方兼容项目，目标系统为 Windows 7、8 和 8.1 x64。

本项目与 [UU-Remote-Win7-Compat](https://github.com/yuyu107/UU-Remote-Win7-Compat) 为关联项目，后者面向国内版 UU 远程。两者的补丁不可混用。

## 已知问题与解决方案

### 1. StarDesk 无法在旧版 Windows 上启动

**涉及系统：** Windows 7、Windows 8、Windows 8.1（x64）。

启动原版 StarDesk 时，可能出现以下错误：

```text
StarDesk.exe - 无法找到入口
无法定位程序输入点 GetDpiForWindow 于动态链接库 USER32.dll 上。
```

**原因：** 实测版本的 StarDesk 主程序直接导入了用于获取窗口 DPI 的 `GetDpiForWindow` 函数。该函数从 Windows 10 1607 开始提供，旧版 Windows 无法解析这个导入项，因此程序在主界面显示前就会启动失败。参考 [微软官方 API 文档](https://learn.microsoft.com/zh-cn/windows/win32/api/winuser/nf-winuser-getdpiforwindow)。

**解决方式：** 补丁提供仅供 StarDesk 使用的 DPI 兼容 DLL，在 Windows 7/8 上使用 `GetDeviceCaps`，在 Windows 8.1 上优先使用 `GetDpiForMonitor` 并提供备用实现。不替换系统原有的 USER32.dll。该实现为近似兼容，并非新版 DPI API 的完整复刻。

### 2. Windows 7 无法主动发起远程控制

**涉及系统：** Windows 7 SP1 x64。

即使解决启动问题，StarDesk 仍可能在发起远控时提示：

> Windows 7 devices do not support initiating remote control.
>
> Windows 7 设备不支持发起远程控制。

**原因：** 对实测客户端的分析发现，远控发起流程中存在要求 Windows 8（NT 6.2）及以上系统的版本判断。这与前面的 DPI API 缺失是两个独立问题。

**解决方式：** Win7 兼容补丁对相关客户端流程进行局部兼容处理，不全局伪装系统版本，也不改变原有账号认证或设备授权。经实测，处理后能够正常显示远端屏幕；完整远控功能尚未全面验证。

Windows 8 和 8.1 不需要这项额外处理。

## 主要功能

- 使用应用私有兼容 DLL 解决 `USER32.dll!GetDpiForWindow` 缺失导致的启动失败。
- 对 Win7 已验证的远控发起流程提供局部兼容处理，不全局伪装系统版本。
- 无需 VXKex，不替换系统 DLL，不修改驱动。
- 提供 11 种界面语言、系统语言自动识别、图形化文件夹选择、文件哈希校验、备份与恢复功能。

## 兼容性状态

**最新版本：[v1.1.0](https://github.com/yuyu107/StarDesk-LegacyWindows-Compat/releases/tag/v1.1.0)**（多版本适配）。

| StarDesk 版本 | 系统 | 启动 | 远程屏幕观看 |
| --- | --- | --- | --- |
| 2.0.0.268 | Windows 7 SP1 x64 | 已验证 | 已验证 |
| 2.0.0.268 | Windows 8.1 x64 | 已验证 | 已验证 |
| 2.0.1.283 | Windows 7 SP1 x64 | 已实测成功（v1.1.0） | 未测试 |
| 2.0.1.283 | Windows 8 / 8.1 x64 | 未实测 | 未测试 |
| 后续未知版本 | 旧版 Windows x64 | 实验性识别 | 未测试 |

下方系统汇总包含此前已验证的客户端版本，并不代表每个版本均已实测。

| 操作系统 | 启动 | 远程屏幕观看 |
| --- | --- | --- |
| Windows 7 SP1 x64 | 已验证 | 已验证 |
| Windows 8 x64 | 实验性支持，未实测 | 未实测 |
| Windows 8.1 x64 | 已验证 | 已验证 |

完整键鼠操作、声音、被控端、虚拟设备及远程终端等功能尚未全面验证。Windows 8 的适配依据 API 和版本判断分析，尚无实际运行结果。不支持 32 位系统。

## 使用方法

1. 从 [StarDesk 官网](https://www.stardesk.net/) 安装原版软件。
2. 在版本发布页面获取与当前程序匹配的兼容补丁，解压。
3. 完全退出 StarDesk，并解除调试器附加。
4. 以管理员身份运行 `Install.cmd`，选择语言与安装目录（直接选择 `bin` 目录也可以）。
5. 确认目标程序路径，安装成功后正常启动 StarDesk。

恢复时，退出软件并以管理员身份运行 `Restore.cmd`。自 v1.1.0 起，工具采用动态 PE 导入表解析及兼容性检查，并按不同构建分别保存原始备份。未知版本在结构检查通过且用户明确确认后可尝试实验性适配；无法可靠识别或不兼容的构建将被拒绝。不保证后续所有版本均可使用。

## 支持语言

英语、简体中文、繁体中文、日语、韩语、德语、法语、巴西葡萄牙语、越南语、泰语、印度尼西亚语。系统原生对话框和底层错误可能仍使用操作系统语言。

## 注意事项

- 修改程序会使原 EXE 数字签名失效；软件更新可能覆盖补丁。
- 仅在自己的设备或明确获得授权的设备上使用远控，仍需正常完成登录及设备授权。
- 本项目不能恢复旧版 Windows 的安全更新，也不保证所有软件功能可用。
- 本项目独立维护，与 StarDesk、GearUP 和网易无官方隶属关系，不分发原版专有 EXE。
- [MIT 许可证](LICENSE) 仅适用于本项目原创代码与文档，不适用于第三方专有软件。
