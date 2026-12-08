# Magpie iOS Settings 面板

Magpie 网关的 Settings.app 入口，解决设备 clang 只能生成 arm64e ABI v1、iOS 16 设置进程要求 ABI v2 导致的闪退。

## 内容

- `prefs/MagpieRootListController.m`：设置页（启用 Magpie 网关、状态、版本、网关地址、打开面板、重启服务）
- `prefs/Info.plist`：PreferenceBundle 描述
- `prefs/Magpie.plist`：PreferenceLoader 入口
- `.github/workflows/build.yml`：macOS Xcode 编译 arm64e（ABI v2），打包 `MagpiePrefs.tar.gz`

## 构建

推送到 `main` 或手动 `workflow_dispatch`，Actions 产物里下载 `MagpiePrefs`。

## 安装（rootless / RootHide）

```bash
# 解包到根
tar -xzf MagpiePrefs.tar.gz -C /

# 确认路径
ls /var/jb/Library/PreferenceBundles/MagpiePrefs.bundle
ls /var/jb/Library/PreferenceLoader/Preferences/Magpie.plist

# 刷新设置
killall -9 Preferences 2>/dev/null || true
```

## 开关逻辑

`启用 Magpie 网关` → 写 `/var/mobile/Library/Magpie/enabled`（1/0），`magpie-start` 看门狗 3 秒内起停。
`重启网关服务` → 写 `/var/mobile/Library/Magpie/restart`，看门狗立即重启。
