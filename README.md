# ViceHook-CN / ViceHook 简体中文版

基于 [0x000NULL/vicehook](https://github.com/0x000NULL/vicehook) 的中文分支。提供简体中文 ViceMenu 菜单、通知与常用控制台帮助，保留原生函数名称、命令、SDK 和 ABI。

## 安装到 Darner 便携启动器

1. 在本仓库 **Actions → Build ViceHook-CN → Run workflow** 手动构建；成功后下载 **ViceHook-CN-Windows-x64** 构建产物，取出其中的 **ViceHook-CN.zip**。
2. 将压缩包内容解压到 **darner.exe 所在目录**，不是游戏主程序目录，也不是 AppData。布局应为：

```text
Darner/
  darner.exe
  GTA_VI_Launcher.cmd
  ViceHook.ini                 # 热键和字体配置，位于启动器 ./
  mods/
    ViceHook.dll               # Darner 加载此文件
    ViceMenu.asi               # ViceHook 加载此插件
    ViceHook-CN-build.json
```

3. 启动器设置进程级 `DARNER_HOME` 或 `VICEHOOK_HOME` 为启动器目录；无环境变量时从 DLL 的 mods 父目录推导配置位置。不会创建 AppData 配置。
4. 进入世界后按 **F4**，或手柄 **RB＋方向右** 打开菜单。小键盘 **8/2** 选择、**4/6** 调整、**5** 确认、**0** 返回（开启 NumLock）；手柄方向键/A/B 同样可用。
5. 默认控制台键为 **反引号（1左边）**，重新加载插件为 **Insert**。控制台输入 `help`；命令和原生函数名仍使用英文。

## 配置

`ViceHook.ini` 在启动器根目录，使用 **UTF-16LE BOM**，兼容 Windows INI API 和中文路径。修改后完全退出并重启游戏。

- `[Keys] Menu=115`：F4；`Console=192`：反引号；`Reload=45`：Insert。使用十进制 Windows 虚拟键码，范围1–254，建议三者不要重复。
- `[Overlay] Font=Microsoft YaHei UI`：微软雅黑；可改为系统已安装的其他中文字体。
- 所有修改器功能启动时仍默认关闭；**不会自动保存/恢复作弊开关**，避免读档后意外改变游戏状态。
- 插件日志 `mods/ViceHook.log`、`mods/ViceConsole.log`、`mods/ViceTrace.log`，热重载临时副本使用进程 TEMP（便携启动器指定到 ./tmp）。

只用于离线故事模式。请先备份存档；实验性的原生函数和修改器可能造成游戏崩溃。关闭游戏后将 `ViceHook.dll` 改名为 `ViceHook.dll.disabled` 可停用整个模组。卸载时移除两个模组文件即可，配置可保留。

## 汉化与兼容范围

- 134条菜单、选项和通知翻译；中文字体和 zh-CN DirectWrite 文本。
- 常用控制台状态、帮助汉化；技术名、函数名、参数格式及部分研究诊断输出保留英文。
- 同时识别 `darner-image-*.dll` 与旧版 `victory-image-*.dll`；只放进 mods 而不修复此检测，原版无法识别新版 Darner。
- 修正 UTF-8 → UTF-16 转换的终止符缓冲长度；未修改游戏资产、游戏脚本或原生函数语义。

## 自己 Fork 和云端构建

Fork 本仓库后打开 Actions 并启用工作流，再运行 **Build ViceHook-CN**。默认只产出可下载ZIP；勾选 publish 才创建 Release。
构建使用 Windows x64 Release、静态 MSVC 运行库，执行控制台解析、热重载、中文路径/字体/热键便携配置离线测试；不需要游戏文件，不上传任何游戏文件。
ZIP内的 `ViceHook-CN-build.json` 标明此中文分支提交、上游仓库和基线提交。此分支不会在构建时悄悄重置到上游，更新上游请先合并并检查汉化差异。

## English

A Simplified Chinese fork of ViceHook. Extract **ViceHook-CN.zip into the portable Darner launcher directory**. The DLL/ASI live in ./mods; ViceHook.ini lives beside darner.exe. UI text is localized, while native names, command syntax and SDK ABI remain unchanged. F4 opens the menu. Offline story mode only. Fork this repository and manually run **Build ViceHook-CN** in Actions; publishing a release is optional. Upstream MIT license and third-party notices are preserved.

Original documentation: [README.upstream.md](README.upstream.md). Upstream revision: `cbc60af2ac621dd7adf8fbd06ede9f90908fb3d9`.
