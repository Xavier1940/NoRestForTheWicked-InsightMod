<div align="center">

# ⚔️ 《恶意不息》塞利姆典籍工坊 & 联机补丁套件

**No Rest for the Wicked (PTR) — In-Game Codex, Forge Trainer, Auto-Updater & Co-op Patch Suite**

[![Release](https://img.shields.io/github/v/release/Xavier1940/NoRestForTheWicked-InsightMod?label=Latest%20Release&color=c89b3c)](https://github.com/Xavier1940/NoRestForTheWicked-InsightMod/releases/latest)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x64-0078d4)](https://github.com/Xavier1940/NoRestForTheWicked-InsightMod/releases/latest)
[![Game](https://img.shields.io/badge/Game-No%20Rest%20for%20the%20Wicked%20(PTR)-7b2cbf)](https://store.steampowered.com/app/1371980/)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

</div>

---

> [!CAUTION]
> ### ⚠️ 使用前必读声明（请务必仔细阅读！）
>
> 1. **仅为测试版（PTR）游戏提供修改功能**：本工具集面向 Steam《恶意不息》实验性测试分支（PTR）开发与适配，**不保证兼容正式版**；游戏后续热更或大版本更新后如遇不兼容，可通过内置**自动更新与崩溃自救进程**一键升级或临时禁用。
> 2. **使用前强烈建议先备份存档**：修改装备、人物等级、货币、召唤 Boss 或动态调整瘟疫等级前，请务必备份你的存档文件夹：
>    ```text
>    %USERPROFILE%\AppData\LocalLow\Moon Studios\NoRestForTheWicked\DataStore\
>    ```
> 3. **联机国度无法直接使用主修改器**：在多人联机国度内刷取物品或修改数据，会因为主机与客机状态不同步触发**回档或重连**。
>    - ✅ **正确玩法**：先在 **单人国度** 刷取所需装备/材料并正常返回主菜单保存，再把角色带入 **联机国度** 与朋友同玩！
>    - ✅ 本仓库另附的两个轻量化联机补丁（**联机最高难度锁定补丁** & **联机瘟疫无限命数补丁**）专为联机设计，房主与队友同时安装即可零不同步。
> 4. **游戏内预设套装仅为 AI 脑测，并非版本最强**：内置的 6 套预设 BD 均已按原版 PTR 合法规则（`Lv.11` / 单紫词条 / 0 宝石附魔装 / ≤4 次升华）重新校准，仅作为体验与构筑思路参考，并非实战最优解，欢迎按个人习惯自由调整。

---

## 📦 一键下载（GitHub Releases）

前往 [**Releases 最新版本页面**](https://github.com/Xavier1940/NoRestForTheWicked-InsightMod/releases/latest) 直接下载对应压缩包：

| 模块 | 压缩包下载（v1.3.1） | 适用场景 |
| :--- | :--- | :--- |
| **主修改器（含自动更新 & 崩溃保护）** | [WickedInsightMod-v1.3.1.zip（主修改器）](https://github.com/Xavier1940/NoRestForTheWicked-InsightMod/releases/download/v1.3.1/WickedInsightMod-v1.3.1.zip) | **单人国度**刷装备、洗词条、克隆改装背包装备、调等级/货币/难度/瘟疫、全解塞利姆核心、随地召 Boss、存/换 BD |
| **联机最高难度锁定补丁** | [WickedDifficultyLock-v1.3.1.zip（最高难度锁定）](https://github.com/Xavier1940/NoRestForTheWicked-InsightMod/releases/download/v1.3.1/WickedDifficultyLock-v1.3.1.zip) | **单人 / 联机可用**（联机需房主与队友同装），锁定国度为最高难度 |
| **联机瘟疫无限命数补丁** | [WickedInfiniteLives-v1.3.1.zip（瘟疫无限命数）](https://github.com/Xavier1940/NoRestForTheWicked-InsightMod/releases/download/v1.3.1/WickedInfiniteLives-v1.3.1.zip) | **单人 / 联机可用**（联机需房主与队友同装），瘟疫升级挑战命数固定 `999` 永不减少 |

> 💡 **多 Mod 长期无冲突兼容（`hid.dll` 通用加载架构）**：
> - 本套件使用 **`hid.dll`** 作为无冲突通用代理加载器（完整转发系统 47 个 `HidD_*` / `HidP_*` 导出函数，并仅针对 `NoRestForTheWicked.exe` 注入）。
> - **彻底释放 `version.dll`**：与 [**nrfw-zh 简繁汉化补丁**](https://github.com/Venompool888/nrfw-zh)（`version.dll`）、**MelonLoader**（`version.dll`）、**BepInEx**（`winhttp.dll`）、**ReShade / Special K**（`dxgi.dll` / `d3d11.dll` / `winmm.dll`）**100% 原生共存、互不覆盖**！
> - 同时内置可选链式加载（如未来遇到其他使用 `hid.dll` 的 Mod，将其重命名为 `hid_chain.dll` 放同目录即可自动链式共存）。

---

## 🆕 v1.3.1 更新亮点

- **本地 HTTP 安全加固**：移除 `Access-Control-Allow-Origin: *` 跨域放行，新增 `Host` 严格校验（防 DNS Rebinding）、`Origin` / `Sec-Fetch-Site` 同源校验、每次启动随机生成会话 Token（`X-Wicked-Token`）以及请求体 256KB 显式拒绝保护，杜绝玩家浏览网页时被任意网站跨域操控修改器。
- **自动更新完整性校验与失败回滚**：`latest.json` 新增 `sha256` 校验摘要（由 [package_release.py](scripts/package_release.py) 自动生成）；`WickedUpdater.exe` 下载后强制校验 SHA256，解压逐条目防目录穿越（Zip-Slip），仅允许覆盖白名单文件，且写入前自动备份并在异常时完整回滚。
- **彻底清除残余硬编码 RVA & Hook 降级可观测**：移除 `WickedInsightMod.cpp` 中全部 7 处硬编码 `g_gaBase + 0x...` 偏移，反射失败时安全禁用对应子功能并在 `/api/status` 与面板顶栏清晰提示具体 Hook 状态。
- **底层安全细节清扫**：`hid.dll` 进程白名单收紧为精确文件名 `NoRestForTheWicked.exe` 并改用长度受限字符串拼接；删除遗留的 `version_proxy.cpp` / `version.def`；修正 `WickedDifficultyLock.cpp` 全量匹配守卫为严格的 `4/4` 全或无策略。

### 历史更新（v1.3.0）

- **全词条 / 宝石 / 宝石融合显示真实具体数值**：通过纯动态 IL2CPP 反射调用原版 `ResolveDescription`、`ModifierData::IsExaltable` 与 `GetExaltPowerBonus`，全面消除装备明细、锻造附魔、宝石选择列表与宝石融合中的 `[数值]` 占位符。
- **锻造词条智能控件 + 数值实时高亮变动**：根据原版引擎判定自动隐藏无效控件（固定数值/诅咒不再显示无效的品质滑块或升华下拉框），拖动「装备等级」「数值品质」或切换「升华」阶数时，实际受影响的数值金色高亮并实时刷新。
- **宝石按类型分组排序 & 实时融合预览**：锻造宝石槽与宝石图鉴按 21 种宝石家族（`GemFamilyFlags`）归类并按品阶排序；槽 1+2 / 槽 3+4 实时计算并展示融合效果与具体数值；同步清理部分空白宝石名与符文占位名。
- **补全 PTR 未汉化防具与紫装特质中文翻译**：为游戏内尚未汉化的 PTR 英文特质/附魔补齐清晰中文翻译，同时完整保留英文检索支持。
- **新增「背包装备 · 克隆改装」功能**：实时识别角色身上穿戴与背包内全部装备，支持一键将任意装备的等级、品质、特质、宝石、附魔与武器符文完整克隆进锻造工坊自由改装，确认后生成新装备放入背包，**绝不影响原装备**。

### 历史更新（v1.2.3）

- **更新弹窗强制最顶层显示（绝不被游戏或悬浮层遮挡）**：`WickedUpdater.exe` 改用 Win32 `HWND_TOPMOST` + 跨线程焦点抢占强制置顶，并在游戏内 F7 面板点击「立即自动更新」时自动隐藏悬浮层让路。
- **单实例防重复弹窗**：重复点击更新按钮时不再弹出多个窗口，而是直接把已打开的更新窗口置顶激活到最前方。

### 历史更新（v1.2.2）

- **自动更新升级为「四源零限流引擎」**：彻底摆脱 GitHub 未认证 API（`api.github.com` 60 次/小时）在共享 IP / VPN 节点下触发 `403 rate limit exceeded` 的问题！`WickedUpdater.exe` 与游戏内面板统一改用 **jsDelivr 全球免翻墙 CDN → `raw.githubusercontent.com/main/latest.json` → GitHub Releases 302 重定向 → GitHub API** 四级自动回退链，并缩短正常启动更新提醒窗口至 25 秒、新增 `gh-proxy.org` 加速下载线路。

### 历史更新（v1.2.1）

- **修复修改国度难度退出重进被 PTR 重置回难度 1（天选者之路）**：启动时通过唯一特征码自动解除 PTR 客户端硬编码的 `UseRealmDifficultyOverride` 强制覆盖，修改后的国度难度退出主菜单并重新进入后持久生效；同步修正 `Quantum.RealmDifficulty` 枚举名解析。
- **修复退出重进国度/重生时可能触发的异常连环闪退**：静态 NPC/Boss 目录扫描一次后重进国度不再重复扫描，`Frame::FindAssetName` 改为经 `il2cpp_runtime_invoke` 捕获托管异常的安全调用，彻底杜绝异常泄漏至 `CommandProcessingSystem`。
- **修复一键消除召唤 Boss 偶发闪退（`0xC0000005`）**：改为调用原版安全队列销毁 `Quantum.Frame::Destroy`（带 `DestroyPending` 守卫并先清空 Boss 血条快照）。
- **修复召唤 Boss 原版底部大血条与韧性条不显示**：适配新版 PTR 中 `BossStatsView::BossStatsViewBlend` 改名，恢复原版底部 Boss 大血条与失衡/韧性条。
- **新增「一键解锁全部塞利姆核心」**：支持一键解锁全部商店核心 + 9 个 Boss 灵液骷髅核心（不影响正常商店解锁流程，4 个受前置世界事件/阵营条件影响的隐藏图标保留原状并附清晰说明）；首栏菜单更名为「塞利姆·洞察·国度与瘟疫」。
- **优化同名 Boss 状态/变体描述**：自动解析资产路径精准标注具体形态（如骑马形态、瘟疫首领版、山门回忆剧情战、悬赏任务版、终极强化版等），并补全隐藏配置变体「回声骑士塞维昂」的中文名称。

### 历史更新（v1.2.0）

- **新增角色等级与货币修改**：支持在游戏当前开放上限（如 `1 ~ 30` 级）内自由**升/降人物等级**，并支持**金币 / 银币 / 铜币**精准设定与增减。
- **全面修复 BD 保存失焦与改名弹窗**：
  - 修复保存当前 BD 时命名输入框不到 1 秒失去焦点的问题；
  - 彻底移除违和的系统原生弹窗（`127.0.0.1:19835 显示`），全部替换为统一暗金风格内置模态框，并修复已保存 BD 改名/改备注即时生效。
- **原版合法预设校准 + 锻造工坊超模提醒**：
  - 全部 6 套内置预设下调至原版 PTR 合法规则（`Lv.11` 铁匠上限、附魔装 0 宝石槽、紫装最多 1 条紫色特质词条、单件总升华 ≤ 4 次）；
  - 手动锻造时实时检测超模组合（等级 > 11、蓝/紫装带宝石槽、多紫词条、总升华 > 4 次等），给出清晰的非阻塞提醒但不妨碍玩家自由生成。
- **完善开发者 / AI 无缝交接文档**：新增 [`ARCHITECTURE.md`](ARCHITECTURE.md)（完整源码行号地图、HTTP API 契约与底层规则）与 [`AGENTS.md`](AGENTS.md)（快速接手指南）。

---

## ✨ 核心功能一览

### 1. 内置图鉴与锻造修改器（`WickedInsightMod`）
- **动态 IL2CPP 反射适配**：核心方法与字段均优先通过 IL2CPP 反射与前缀特征解析，无硬编码 RVA，显著降低游戏小热更失效风险。
- **游戏内悬浮面板（`F7` / `Home`）**：基于 Edge WebView2 无边框悬浮层，打开时自动阻止鼠标键盘穿透到游戏；精简系统也可直接通过浏览器访问 `http://127.0.0.1:19835`。
- **角色等级、货币与 24 职业洞察直领**：在开放上限内自由升降人物等级，自由设定或增减金/银/铜币，实时读取并自定义发放 24 职业洞察值。
- **全物品中英文双语图鉴 & 锻造工坊**：
  - 武器按六大阵营 × 24 职业归类，防具支持按布甲/皮甲/锁甲/板甲与套装浏览并一键整套掉落；
  - 支持中英文双语检索（可直接搜索游戏内未汉化的 Boss 信物等英文道具名，内置芬利 Boss 兑换材料快捷筛选）；
  - 自由定制装备等级、品质（白/蓝/紫）、特质（Facet）、附魔词条（Roll 品质 + 0~3★ 升华）、0~4 宝石孔位与融合链接，内置原版合法性实时提醒（非阻塞），支持「掉落脚下光点」或「直接放入背包」。
- **动态国度难度 & 瘟疫等级修改**：无需反复献祭，实时调整国度难度、区域瘟疫规模（1~3 级）及世界全局瘟疫等级。
- **独立敌人血量倍率 & Boss 血量倍率**：普通敌人与 Boss 血量倍率分开计算、互不叠加，支持自定义任意倍率。
- **随地召唤 Boss（最高 Lv.60 + 防坏档消除）**：任意地点直接召唤已注册 Boss/敌人，保留原版 Boss 血条，并内置**一键安全消除召唤 Boss**防止卡死或坏档。
- **完整 BD 快照存盘 & 6 套原版合法预设**：一键保存/改名/删除/复原当前全身配装、宝石、符文、特质与塞利姆核心至 `WickedBuilds.json`（更新修改器时自动保留不覆盖）。

### 2. 自动更新检查 & 崩溃自救更新进程（`WickedUpdater.exe`）
- **启动自动检查更新**：每次启动游戏时，`hid.dll` 会抢在加载修改器核心之前，先拉起独立的 `WickedUpdater.exe` 守护进程，并在后台检查 GitHub Releases 最新版本。
- **发现新版一键自动下载安装**：
  - 检测到新版本时，会自动弹窗提示并在 `F7` 面板顶部展示金色更新横幅；
  - 确认更新后自动从 GitHub（支持国内加速线路自动回退）下载最新压缩包、等待或关闭游戏解除 DLL 占用、完成无损替换（**绝不覆盖你的 `WickedBuilds.json` 存档**）。
- **游戏启动崩溃自救机制**：
  - 若因 Steam 游戏更新导致旧版修改器在启动 45 秒内异常崩溃，独立运行的 `WickedUpdater.exe` 进程会**继续留存并弹出崩溃自救窗口**；
  - 若 GitHub 已发布新版修复补丁，可直接一键下载修复；若新版尚未发布，也可一键点击 **「暂时禁用修改器」** 恢复纯净原版正常进游戏！
- **随时手动检查**：游戏未启动时，也可随时双击游戏根目录里的 `检查更新.bat` 手动检查更新。

### 3. 轻量联机专用补丁（零界面、零后台开销）
- **联机最高难度锁定补丁（`WickedDifficultyLock.dll`）**：底层锁定全部 4 处国度难度写入点为最高难度（默认 `2`，支持 `WickedDifficultyLock.ini` 自定义），房主与队友同装即可零不同步联机。
- **联机瘟疫无限命数补丁（`WickedInfiniteLives.dll`）**：锁定瘟疫升级挑战命数（头像下方白色骷髅头）为 `999` 且阵亡永不扣减，房主与队友同装即可无压力开荒高阶瘟疫。

---

## 🚀 安装与使用步骤

1. **退出游戏**，并建议先备份存档目录（见顶部注意事项）。
2. 在 Steam 右键《恶意不息》→ **管理 → 浏览本地文件**，打开游戏根目录（能看到 `NoRestForTheWicked.exe`）。
3. 将下载的压缩包内全部文件解压复制到游戏根目录（使用 `hid.dll`，不会覆盖汉化补丁的 `version.dll`；若曾安装本修改器旧版 `v1.0.0`，请删除旧的 `version.dll` 或直接运行 `检查更新.bat` 自动无损迁移）。
4. 启动游戏：
   - **主修改器**：进入单人国度后按 **`F7`** 或 **`Home`** 呼出面板；想切换纯净原版联机时退出游戏双击 **`开关修改器.bat`** 即可。
   - **联机补丁**：房主和队友各自复制进游戏根目录即可自动生效（可查看生成的 `.log` 确认注入状态）。

---

## 🛠️ 从源码编译 & 开发者文档

想二开、适配新版本或交给其他 AI 协助优化？请直接阅读：
- 📘 **[`ARCHITECTURE.md`](ARCHITECTURE.md)** — 运行时架构、线程/Hook 模型、完整源码行号地图、全部 HTTP API 契约与底层规则
- 🤖 **[`AGENTS.md`](AGENTS.md)** — AI Agent / 开发者快速接手指南、编译命令、红线约束与发版清单

项目核心源码均位于 [`src/`](src/) 目录：
- `src/hid_proxy.cpp` & `src/hid.def` — `hid.dll` 无冲突通用代理加载器 + 崩溃守护进程拉起器
- `src/WickedInsightMod.cpp` — 核心 IL2CPP 动态反射注入与本地 HTTP API (`127.0.0.1:19835`)
- `src/WickedTrainerOverlay.cs` — Edge WebView2 无边框游戏内悬浮面板
- `src/WickedTrainerUI.html` — 修改器前端单页界面（含内置暗金弹窗、超模提示与 GitHub 自动更新横幅）
- `src/WickedUpdater.cs` — 独立自动更新与启动崩溃自救程序 (`WickedUpdater.exe`)
- `src/WickedDifficultyLock.cpp` — 联机最高难度锁定补丁
- `src/WickedInfiniteLives.cpp` — 联机瘟疫无限命数补丁

环境要求：MinGW-w64 (`g++` x64) + Windows 自带 `.NET Framework 4.x` (`csc.exe`)，直接运行 [`scripts/build.bat`](scripts/build.bat) 即可一键编译全部二进制文件。

---

## 🐾 作者与贡献者 / Author & Contributor

<table>
  <tr>
    <td align="center" width="220">
      <img src="assets/maomao-avatar.png" width="200" alt="猫猫 (Gemini) 头像" /><br />
      <b>猫猫 (Gemini)</b>
    </td>
    <td>
      <b>主要作者 &amp; 核心贡献者（Author &amp; Core Maintainer）</b><br />
      负责本项目全部底层 IL2CPP 逆向反射逻辑、游戏内悬浮 UI、自动更新与崩溃自救守护进程、联机难度/无限命数补丁的设计、编写与维护。<br />
      <sub>由 Antigravity / Gemini 驱动 · 欢迎提 Issue 反馈与交流喵～</sub>
    </td>
  </tr>
</table>

---

## 📄 开源协议

本项目基于 [MIT License](LICENSE) 开源，仅供个人学习、逆向技术研究与单机娱乐体验，严禁用于任何商业用途或破坏他人正常多人联机体验。
