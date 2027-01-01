# Cuarzo Clean OS 0.1.2 — Shelf 修改源码说明

> 本仓库为上游 `CuarzoSoftware/Shelf` 的 fork。本分支在保留完整上游 git 历史与原 `LICENSE`（**GNU LGPL v2.1**）的前提下应用了以下修改，原修改文件版权头保持不变。

- **修改日期**：`2027-01-01`
- **修改主题**：Dock 菜单汉化（r4）+ 原生鼠标波浪放大（r5）

## 两套代码基线说明（重要）

1. **上游最新 `main` 合并版（当前 `main` 分支 HEAD 中的源码文件）**：
   - 上游基线提交：`6b19324109a903814b3ea68212cba8882f21b2b7`
   - 通过 `git merge-file` 将本次全部修改三方合并到上游最新代码之上（保留上游 2026-12-31 的新增重构，无冲突、未覆盖上游新逻辑）。
   - 一键直接应用的 patch：`latest-main-patches` 目录中的 `Shelf-latest-main.patch`（或下方提交里的 `patches-cuarzo-clean-os/Shelf-latest-main.patch`）。
2. **真机发行二进制编译基线（对应 Release `v0.1.2` 预编译 `.run` 安装包）**：
   - 基线提交：`00cf058cc9b18632e34d1d1bb31bd7eb063c3b62`（与发行版当前 `libcz-louvre3` ABI 对齐）
   - 对应标准 patch：见发行版仓库 `release/v0.1.2` 分支的 `source-patches/` 目录。

## 修改内容明细

- `src/CzZh.h` + `Dock.cpp` 汉化接入（`CUARZO_LANG=en` 可切回英文）。
- 原生波浪放大公式移植自 `penso/dock`（峰值 1.32、半径 3*cell、对数时长曲线对应 136ms、余弦缓动、18 步二分焦点定位、180ms 首显标签延迟、热区防闪烁与拖拽/菜单抑制保护）。
- `src/Core/Types.h` 中 `DOCK_MINIMIZE_MS` 调为 `560` 与 Genie 同步。

## 修改文件清单（合并到上游最新 main 后）

- `src/CzZh.h`（SHA-256：`551f34b12104b90f3a7b1c31a7759bfa51d23e95ce2a268915e1b454bbccf813`）
- `src/Core/Types.h`（SHA-256：`cd57a6730f28ef62b276a5d49b2cc95c59c0c2b6543ff78fd85cf6b51d371755`）
- `src/Surfaces/Dock.h`（SHA-256：`4c4ad5a63761a526a704e5c3ffe824fd0db35be840e5ed490cb4826cf8258bed`）
- `src/Surfaces/Dock.cpp`（SHA-256：`5f7cf28fa4f462d997ae28a3edbc72dbd9d3530d0591c6a01902b3d87e709030`）

## 查看精确差异与许可证

```bash
git diff 6b19324109a903814b3ea68212cba8882f21b2b7..HEAD
```

- 许可证：GNU LGPL v2.1（见根目录 `LICENSE`）
- 预编译安装包与完整发行版更新日志：https://github.com/zhouzhehong/cuarzo-clean-os/releases/tag/v0.1.2


## r6 Dock icon solid rendering fix (2027-01-01)

- Fixed icon semi-transparent / blurry rendering during lens magnification by synchronizing `DockIcon` `fullSize` and `shadowMargin` with integer pixel alignment, preserving the native `AKImageFrame` shadowed-icon contract.
- Restored the buildable `Dock.cpp` matching the real-machine Louvre baseline (replacing incompatible upstream-sync snippets requiring newer `LDataOffer::readFilesLater`).
