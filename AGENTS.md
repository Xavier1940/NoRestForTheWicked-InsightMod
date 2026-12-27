# AGENTS.md — AI 协作与项目交接指南

> 本文件专为**接手维护本仓库的 AI Agent / 开发者**编写。打开新对话窗口开始工作前，请先阅读本文件与 [`ARCHITECTURE.md`](ARCHITECTURE.md)，即可在不翻遍 8,700+ 行源码的前提下精准定位并安全修改任何模块。

---

## 1. 仓库定位与核心组件

本项目是 Steam《恶意不息（No Rest for the Wicked）》**PTR 测试版**的开源修改器与联机补丁套件，包含 3 个独立发布包：

| 发布包 | 核心源码 | 作用 |
| :--- | :--- | :--- |
| `WickedInsightMod-vX.Y.Z.zip` | `src/hid_proxy.cpp` + `src/hid.def` + `src/WickedInsightMod.cpp` + `src/WickedTrainerOverlay.cs` + `src/WickedTrainerUI.html` + `src/WickedUpdater.cs` | **主修改器**：动态 IL2CPP 反射核心 + `127.0.0.1:19835` 本地 HTTP 服务 + WebView2 游戏内悬浮面板 + 自动更新与崩溃自救守护进程 |
| `WickedDifficultyLock-vX.Y.Z.zip` | `src/hid_proxy.cpp` + `src/WickedDifficultyLock.cpp` | **联机最高难度锁定补丁**：锁定 4 处国度难度写入点（默认 `2`），单人/联机同装可用 |
| `WickedInfiniteLives-vX.Y.Z.zip` | `src/hid_proxy.cpp` + `src/WickedInfiniteLives.cpp` | **联机瘟疫无限命数补丁**：锁定瘟疫挑战命数为 `999` 永不减少，单人/联机同装可用 |

---

## 2. 必须最先阅读的定位索引

- 完整架构、行号地图、HTTP API 契约、IL2CPP/Quantum ECS 内存规则：见 [`ARCHITECTURE.md`](ARCHITECTURE.md)
- 常见任务速查入口：
  - **新增/修改游戏底层逻辑或 HTTP API**：`src/WickedInsightMod.cpp`
    - 动态反射解析：`InitThread()`（约 L8248–L8700）
    - Quantum 仿真主线程任务消费：`Hook_CommandSysUpdate()`（约 L6470–L6740）
    - HTTP 路由分发：`HandleHttpClient()`（约 L7324–L7920）
    - 内置 6 套预设 BD 生成：`BuildPresetLoadoutsLocked()`（约 L4880–L5520）
    - 玩家等级 & 货币读写：`RefreshPlayerProfileOnSimThread()` / `ProcessPlayerProfileJobsOnSimThread()`（约 L6302–L6468）
  - **修改悬浮面板 UI / 交互**：`src/WickedTrainerUI.html`
    - 面板为单文件纯原生 HTML/CSS/JS（零外部 CDN、零构建步骤），改动后**必须抽取 `<script>` 用 `node --check` 校验语法**
    - 弹窗交互统一走 `#wickedModalBackdrop`（`openBdEditModal` / `openConfirmModal`，约 L3579–L3655），**严禁使用 `window.prompt()` / `window.confirm()` / `window.alert()`**
    - 轮询保护：`pollStatus()` 每 1.8s 刷新状态，**任何包含 `<input>` / `<textarea>` 的面板在周期刷新时严禁重绘破坏焦点**（先检查 `document.activeElement` 或只局部更新文本节点）
  - **修改自动更新 / 崩溃自救**：`src/WickedUpdater.cs`
  - **修改代理加载器（不与汉化冲突）**：`src/hid_proxy.cpp` & `src/hid.def`

---

## 3. 编译环境与标准命令（Windows x64）

本机已验证工具链：
- **C++17 (x64)**：`C:\mingw64\bin\g++.exe`（MinGW-w64）
- **C# (.NET Framework 4.x x64)**：`C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe`
- **一键全量编译脚本**：直接运行 [`scripts/build.bat`](scripts/build.bat)（输出至 `dist\build\`）

单模块常用编译命令（PowerShell 5.1 注意勿用 `&&`，改用 `;` 并检查 `$LASTEXITCODE`）：

```powershell
# 1. 核心修改器 DLL（注意必须带 -lgdi32，否则 OSD 分层窗口符号未定义！）
& 'C:\mingw64\bin\g++.exe' -shared -O2 -s -std=c++17 -static -static-libgcc -static-libstdc++ `
  -Wall -Wno-unused-function -Wno-format `
  src\WickedInsightMod.cpp -o dist\build\WickedInsightMod.dll `
  -lws2_32 -luser32 -lgdi32 -lkernel32

# 2. hid.dll 无冲突代理加载器（必须带 src\hid.def 导出全部 47 个 HidD_*/HidP_* 函数）
& 'C:\mingw64\bin\g++.exe' -shared -O2 -s -static -static-libgcc -static-libstdc++ `
  src\hid_proxy.cpp src\hid.def -o dist\build\hid.dll -Wl,--enable-stdcall-fixup

# 3. 独立自动更新与崩溃自救程序 WickedUpdater.exe
& 'C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe' /nologo /target:winexe /optimize+ /platform:x64 `
  /r:System.dll /r:System.Drawing.dll /r:System.Windows.Forms.dll `
  /r:System.IO.Compression.dll /r:System.IO.Compression.FileSystem.dll `
  /out:dist\build\WickedUpdater.exe src\WickedUpdater.cs

# 4. 游戏内 WebView2 悬浮层 WickedTrainerOverlay.exe
& 'C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe' /nologo /target:winexe /optimize+ /platform:x64 `
  /r:System.dll /r:System.Drawing.dll /r:System.Windows.Forms.dll `
  /out:dist\build\WickedTrainerOverlay.exe src\WickedTrainerOverlay.cs
```

---

## 4. 不可违背的工程硬约束（Invariants）

1. **严禁硬编码 GameAssembly.dll RVA**：
   - 所有游戏方法与字段必须优先使用 `il2cpp_*` 动态反射（`FindClass` / `FindMethod` / `il2cpp_class_get_fields`）或从已反射方法的机器码做 RIP-relative 特征提取，确保游戏小热更零崩溃。
   - **Quantum ECS 值类型组件偏移陷阱**：`il2cpp_field_get_offset(fi)` 返回的是装箱（Boxed）对象偏移，读取 Quantum ECS 原始非装箱结构体内存时必须 **`off - 0x10`**！
   - **只改真实仿真帧**：`Hook_CommandSysUpdate` 内必须严格校验 `*(uint8_t*)(frame + 0x18) != 0`（`IsVerified`），绝不在预测帧（Predicted Frame）里写入物品、属性或货币。
2. **坚持 `hid.dll` 无冲突加载策略**：
   - 严禁改回 `version.dll`（会与 `nrfw-zh` 简繁汉化补丁及 MelonLoader 冲突）。
   - `hid_proxy.cpp` 必须保留进程名白名单检查（仅 `NoRestForTheWicked.exe` 注入）与 `hid_chain.dll` 可选链式加载，防止系统或其他工具进程误加载。
3. **绝对保护用户本地 BD 存档**：
   - `WickedUpdater.exe` 更新覆盖文件时**绝不能覆盖或删除游戏目录下的 `WickedBuilds.json`**。
   - `WickedUpdater.exe` 清理旧版 `v1.0.0` 遗留 `version.dll` 前必须检查导出/特征指纹，**绝不能误删第三方汉化补丁的 `version.dll`**。
4. **遵循原版 PTR 装备合法规则**：
   - **预设套装（Presets）**必须严格遵循原版合法上限：`Lv.11`（满级 3★ 铁匠）、蓝/紫附魔装 `0` 宝石槽、紫装最多 `1` 条紫色特质词条（`type == 1`）+ `1` 条诅咒（`type == 2`）、单件总崇高余烬升华 `<= 4` 次、白装最多 `4` 孔无附魔、金装保留固有铭文最多 `2` 孔。
   - **手动锻造工坊**允许玩家自由突破原版限制，但必须在前端通过 `computeForgeLegalityWarnings()` 给出清晰的**非阻塞提示**，绝不阻止生成。
5. **安全与隐私纪律**：
   - 严禁将任何 GitHub Token / PAT / 私密信息写入代码、文档、`.git/config` 或提交记录。
   - Git 提交与仓库文档统一保持开源项目规范，不得写入个人隐私信息。

---

## 5. 发版 Checklist（每次升级 `vX.Y.Z` 必改 5 处）

每次发布新版本前，确认以下 **5 处版本号** 同步递增：
1. `src/WickedInsightMod.cpp` — `BuildStatusJson()` 中的 `"version":"X.Y.Z"`
2. `src/WickedTrainerUI.html` — `LOCAL_MOD_VERSION = 'X.Y.Z'` 及侧栏版本号展示
3. `src/WickedUpdater.cs` — 默认回退版本号 `ReadLocalVersion()`
4. `packaging/trainer-mod/version.txt` & `scripts/build.bat` — 写入 `X.Y.Z`
5. `README.md` & `packaging/trainer-mod/使用说明.txt` — 更新下载链接与版本说明

**GitHub Releases 附件命名铁律**：
- GitHub 会剥离 Release 附件 `name` 中的中文字符导致 HTTP 422 冲突！
- 上传 Release 资产时，**`name` 必须使用纯 ASCII 文件名**（且主修改器必须包含 `Insight` 供 `WickedUpdater.exe` 自动匹配）：
  - `WickedInsightMod-vX.Y.Z.zip`
  - `WickedDifficultyLock-vX.Y.Z.zip`
  - `WickedInfiniteLives-vX.Y.Z.zip`
- 中文名称可放在 `label` 参数中展示。
