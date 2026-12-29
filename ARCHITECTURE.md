# ARCHITECTURE.md — 架构设计与源码导航手册

本文档详细记录 **《恶意不息》塞利姆典籍工坊 & 联机补丁套件（v1.3.1）** 的系统架构、线程模型、IL2CPP/Quantum ECS 底层约定、完整 HTTP API 契约以及核心源码行号导航，供开发者与后续接手的 AI 快速查阅。

---

## 1. 总体运行时架构

```text
Steam 启动 NoRestForTheWicked.exe
   │
   ├─► 系统加载同目录 hid.dll (src/hid_proxy.cpp + src/hid.def)
   │      ├── 转发全部 47 个原生 System32\hid.dll 导出函数 (HidD_* / HidP_*)
   │      ├── 校验当前进程为 NoRestForTheWicked.exe（防误注入）
   │      ├── 可选链式加载同目录 hid_chain.dll（多 hid Mod 共存）
   │      ├── 【优先】拉起独立进程 WickedUpdater.exe --watchdog --pid <PID>
   │      │       ├── 后台检查 GitHub Releases 最新版（支持国内镜像自动回退）
   │      │       ├── 若游戏 45s 内异常崩溃 -> 留存弹窗提供【一键更新修复 / 暂时禁用修改器】
   │      │       └── 升级时完整保留 WickedBuilds.json，且绝不误删第三方 version.dll 汉化补丁
   │      └── 加载同目录已启用的核心 DLL：
   │              ├── WickedInsightMod.dll      （主修改器）
   │              ├── WickedDifficultyLock.dll  （联机最高难度锁定，可选）
   │              └── WickedInfiniteLives.dll   （联机瘟疫无限命数，可选）
   │
   └─► WickedInsightMod.dll (src/WickedInsightMod.cpp)
          ├── InitThread()：等待 IL2CPP Runtime::Init 就绪 -> 全动态反射 + RIP 提取 -> 安装 4 个 Detour Hook
          ├── Local HTTP Server (127.0.0.1:19835)：向 WebView2 / 浏览器提供 REST JSON API 与 WickedTrainerUI.html
          ├── HotkeyThread()：监听 F7 / Home 切换 WickedTrainerOverlay.exe 悬浮层（打开时拦截游戏输入防穿透）
          └── 线程安全任务队列（HTTP 线程入队 -> Unity 主线程 / Quantum Verified 仿真帧消费执行）
```

### 为什么使用 `hid.dll` 而不是 `version.dll`？
- `nrfw-zh` 简繁汉化补丁、MelonLoader 等主流社区 Mod 均占用 `version.dll`；BepInEx 占用 `winhttp.dll`；ReShade / Special K 占用 `dxgi.dll` / `d3d11.dll`。
- `NoRestForTheWicked.exe`（Unity 输入子系统）原生导入 `hid.dll`，将其作为代理加载器可实现**长期、零覆盖的多 Mod 原生共存**。

---

## 2. 线程模型与 4 个核心 Detour Hook

`WickedInsightMod.dll` 严格划分三条执行线，避免跨线程直接操作 Quantum ECS 内存引发崩溃或联机不同步：

| 线程 / Hook | 目标方法 | 职责 |
| :--- | :--- | :--- |
| **HTTP Server 线程** (`127.0.0.1:19835`) | `HandleHttpClient()` | 接收前端请求、返回缓存 JSON，或将写操作封装为 Job 推入互斥锁队列并等待完成 |
| **Unity 主线程 Hook** | `RuntimeAssetResolutionContext::UpdatePendingLoads` | 扫描全游戏资源图鉴（武器/防具/戒指/符文/宝石/附魔/特质/核心/Boss 生成器）、执行中文渐进本地化与单物品实时属性推算 |
| **Quantum 仿真主线程 Hook** | `CommandSystem::Update` (`Hook_CommandSysUpdate`) | **仅在 Verified 帧 (`*(uint8_t*)(frame + 0x18) != 0`)** 执行：物品生成/掉落、BD 快照抓取与一键换装、职业洞察发放、Boss 召唤与安全消除、瘟疫/国度难度修改、**玩家等级与货币读写** |
| **属性倍率 Hook** | `StatsComponent::GetStatValue` (`Hook_GetStatValue`) | 按实体类别分别应用**普通敌人血量倍率**与**Boss 血量倍率**（严格互斥，绝不重复叠加） |
| **原版 Boss 血条 Hook** | `BossStatsView::UpdateHudCore` | 当场内存在修改器召唤的 Boss 时，无缝驱动原版 Boss 血条与失衡条显示 |

---

## 3. 核心源码行号地图

### 3.1 `src/WickedInsightMod.cpp`（~8,740 行）

| 行号区间 | 模块 | 关键内容 |
| :--- | :--- | :--- |
| `L21–L121` | **IL2CPP 反射类型与函数指针** | `il2cpp_domain_*` / `il2cpp_class_*` / `il2cpp_field_*` 最小 C ABI 声明 |
| `L122–L532` | **游戏 ABI 结构体与函数原型** | `QItemRef`、`QItemEnchantmentComponentRaw`、`QSpanHeroRuneSlot`、动态字段偏移 (`g_offLvlBase`/`g_offLvlOffset`/`g_offLvlExp`/`g_offInvGold`) 与全部动态解析的函数指针 |
| `L533–L796` | **全局状态与输入防穿透** | `g_overlayVisible`、低级输入钩子与窗口句柄跟踪 |
| `L797–L1001` | **Win32 OSD 提示条** | 顶部居中圆角透明分层窗口（`CreateRoundRectRgn`，链接依赖 `-lgdi32`） |
| `L1002–L1451` | **图鉴数据结构与分类器** | `ItemRecord`、`ArmorMaterial`（布/皮/锁/板甲识别）、`BossRecord`、`ClassInfo`、`CerimCoreRecord` |
| `L1452–L2292` | **资源扫描与中文渐进本地化** | `ScanAllAssetsOnMainThread()`、`ProcessStatQueryOnMainThread()`、`Hook_UpdatePendingLoads()` |
| `L2293–L2332` | **合法附魔等级映射** | `GetLegalEnchantLevelRange()`、`ComputeLegalEnchantLevel()`（基于 PTR `quantumDatabase.bin` 验证） |
| `L2333–L3101` | **装备生成与强化引擎** | `ExecuteSpawnJobOnSimThread()`（掉落光点 / 直接入包、品质、特质、附魔 Roll+Exalt、宝石孔与融合链接） |
| `L3102–L3625` | **血量倍率 & 原版 Boss 血条 & Boss 召唤** | `Hook_GetStatValue()`、`Hook_BossStatsViewUpdateHudCore()`、随地召唤 Boss（最高 Lv.60）与安全消除 |
| `L3626–L4887` | **BD 持久化 & 智能配装工具函数** | `WickedBuilds.json` 序列化/反序列化、`PickLegalEnchantLocked()`、`MakePresetGearPieceLocked()`（遵守 Lv.11 原版合法上限） |
| `L4888–L5522` | **6 套内置原版合法预设 BD** | 黑冰龙龟流、天幕坠落冰法、腥腐之杵板甲战神、漆木弓、余烬熔石、丧殁之翼（均为 Lv.11 原版合法 + AI 脑测参考） |
| `L5523–L6178` | **BD 抓取与一键智能换装** | `CaptureCurrentBuildOnSimThread()`、`ApplyBuildOnSimThread()`（优先复用背包已有同件，旧装安全回包） |
| `L6179–L6301` | **只读英雄属性诊断** | `/api/debug/hero-stats` 实时核对面板与属性加成 |
| `L6302–L6469` | **玩家等级 & 货币读写（v1.2.0）** | `RefreshPlayerProfileOnSimThread()`、`ProcessPlayerProfileJobsOnSimThread()`（支持上限内升降等级 + 金/银/铜币精准设定与增减） |
| `L6470–L6743` | **仿真主线程总调度 Hook** | `Hook_CommandSysUpdate()`（Verified 帧守卫 + 全部仿真 Job 消费） |
| `L6744–L6824` | **悬浮层进程拉起与切换** | `InstallInputBlockerHooks()`、`ToggleOverlay()` |
| `L6825–L7285` | **轻量 JSON 解析器与响应构造** | `ExtractJsonString/Int/Double/Bool`、`BuildBuildsJson()`、`BuildStatusJson()` |
| `L7286–L7925` | **本地 HTTP 服务器 (`127.0.0.1:19835`)** | `HandleHttpClient()` 全部 REST API 路由与静态页面输出 |
| `L7926–L8245` | **位置无关 Detour 安装器与 IL2CPP 查找** | `InstallDetour()`、`FindClass()`、`FindMethod()`、`HotkeyThread()` |
| `L8246–L8740` | **初始化线程与 100% 动态反射解析** | `InitThread()`：等待 `mono_thread_get_main()` 与程序集稳定 -> 解析全部 IL2CPP 方法、字段偏移与 RIP 槽位 -> 安装 Hook |

### 3.2 `src/WickedTrainerUI.html`（~3,716 行）

| 行号区间 | 模块 | 关键函数 |
| :--- | :--- | :--- |
| `L1–L870` | **黑曜石暗金主题 CSS & HTML 骨架** | 三栏布局、统一风格模态弹窗样式 `#wickedModalBackdrop`、顶部更新横幅 |
| `L871–L1188` | **图标、词条格式化与本地桥接** | `getStatSvg`、`renderArmorMatBadge`、`getLevelHintInfo`、`showToast`、`postNative` |
| `L1189–L1476` | **全局 API 通信与轮询** | `pollStatus()`（1.8s 定时刷新，内置输入焦点保护）、`loadAllData()`、洞察/瘟疫/难度/Boss 请求 |
| `L1477–L1714` | **侧栏、子面板路由与搜索过滤** | `renderSidebar`、`renderSubPanel`、`isFinleyKeepsake`、`getFilteredItems` |
| `L1715–L2017` | **角色等级/货币 & 洞察/世界控制面板** | `fetchPlayerProfileState`、`applyPlayerLevelNow`、`applyPlayerCurrencyNow`、`renderClassInsightPanel` |
| `L2018–L2289` | **Boss 随地召唤与双血量倍率面板** | `renderBossInspector`、`renderBossSummonPanel` |
| `L2290–L2767` | **BD 快照存盘、重命名与预设面板** | `fetchBuildsState`（不破坏 `#bdNameInput` 焦点）、`captureCurrentBuildNow`、`renderBuildInspector`、`renderBuildsPanel` |
| `L2768–L3084` | **物品网格、套装分组与筛选器** | `renderCenter`、`renderArmorSets`、`selectItem`、`fetchItemStats`、`getValidEnchantsForItem` |
| `L3085–L3578` | **右侧锻造工坊 & 原版合法性校验器** | `renderInspector`、`bindInspectorEvents`、`doSpawn`、`computeForgeLegalityWarnings`、`refreshForgeLegalityBox` |
| `L3579–L3716` | **内置暗金模态弹窗 & GitHub 更新检查** | `openBdEditModal`、`openConfirmModal`、`closeWickedModal`、`checkModUpdate`、`launchStandaloneUpdater` |

---

## 4. 本地 HTTP API 契约（`http://127.0.0.1:19835`）

| 方法 | 路径 | 用途 | 关键参数 / 返回字段 |
| :--- | :--- | :--- | :--- |
| `GET` | `/` | 返回 `WickedTrainerUI.html`（注入本次启动随机 `wicked-token`） | HTML 文档 |
| `GET` | `/api/status` | 状态心跳与 Hook 健康状态 | `version`, `ready`, `inWorld`, `itemCount`, `hooks` (`assetLoop`/`simLoop`/`statMult`/`bossHud`) |
| `GET` | `/api/catalog` | 全物品图鉴 | 武器/防具/戒指/符文/宝石/耗材/芬利材料完整中英文列表 |
| `GET` | `/api/modifiers` | 附魔词条、升华倍率、宝石家族与融合公式字典 | `enchantments[]`（含 `descRange`/`descL0`/`descL5`/`descL10`/`descL10E3`/`canQ`/`canEx`/`exOk`）, `exaltBonus[]`, `gemFamilies`, `gemFusions[]` |
| `GET` | `/api/inventory` | **v1.3.0 穿戴与背包装备实时快照** | `inWorld`, `equipped[]`, `bag[]`（含 `itemRef`, `level`, `rarity`, `traitGuid`, `gems[]`, `enchantments[]`, `weaponRunes[]`，供克隆改装） |
| `GET` | `/api/item-stats?guid=...&level=...` | 查询指定装备在某强化等级下的实时面板与固有属性 | `stats[]`, `inherent[]` |
| `POST` | `/api/spawn` | 生成/锻造物品 | `guid`, `mode` (`drop`/`inventory`), `customize`, `upgradeLevel`, `rarity`, `traitGuid`, `gemSlotCount`, `fusionLinks`, `gems[]`, `enchantments[]`, `weaponRunes[]` |
| `GET` / `POST` | `/api/player-profile` / `/api/player-level` / `/api/player-currency` | **玩家等级 & 货币** | 等级：`level` (`1..levelCap`, 支持升/降级)；货币：`mode` (`set`/`add`) + `gold`/`silver`/`copper`（或 `totalCopper`） |
| `POST` | `/api/cerim-cores/unlock-all` | **v1.2.1 一键解锁全部塞利姆核心** | 调用 `AttributesAPI::DebugUnlockAllCores` + `TryUnlockCoreFromIchor` 解锁全部商店与 Boss 灵液核心（保留 4 个前置世界事件/阵营核心不强翻） |
| `GET` / `POST` | `/api/class-insight` | 24 职业洞察读取与发放 | `classId` (`-1` 为当前职业, `-2` 为全职业), `amount` |
| `GET` / `POST` | `/api/realm-difficulty` | 动态国度难度 | `level` |
| `GET` / `POST` | `/api/plague-level` | 动态区域/世界瘟疫等级 | `zoneLevel` / `worldLevel` |
| `GET` / `POST` | `/api/boss-hp-multiplier` | Boss 独立血量倍率 | `multiplier` |
| `GET` / `POST` | `/api/enemy-hp-multiplier` | 普通敌人独立血量倍率（与 Boss 互斥） | `multiplier` |
| `GET` / `POST` | `/api/bosses` / `/api/summon-boss` / `/api/clear-bosses` | Boss 列表、随地召唤（最高 Lv.60）、安全消除 | `spawnerGuid`, `level`, `count`, `entity` |
| `GET` / `POST` | `/api/builds` 及 `/capture` `/apply` `/rename` `/delete` `/duplicate` | BD 快照列表、保存、一键换装、改名改备注、删除、复制 | `id`, `name`, `desc`, `tags`（持久化至 `WickedBuilds.json`） |
| `GET` | `/api/debug/hero-stats` | 只读英雄面板与装备词条生效诊断 | 英雄当前各属性原始值与分解详情 |
| `POST` | `/api/overlay-state` | 同步悬浮层显隐状态（驱动游戏输入防穿透） | `visible` |
| `POST` | `/api/launch-updater` | 从面板手动唤起 `WickedUpdater.exe` | 触发独立进程下载更新 |

---

## 5. 已验证的 PTR 底层游戏规则（反编译 & 运行时实证）

1. **货币单位换算（`Quantum.HeroInventoryComponent`）**：
   - `Gold`（`Int32`）实际存储**总铜币数**：`1 金币 = 100 银币 = 10,000 铜币`。
   - 增减优先调用原版 `Quantum.InventoryAPI::AddGold(5)` / `RemoveGold(3)` 以触发原版 HUD 同步与事件通知；无法定位 API 时再安全回退至直接写入 `Gold` 字段。
2. **玩家等级上限与组件布局（`Quantum.LevelComponent`）**：
   - 开放等级上限通过 `Progression::GetPlayerLevelCap(frame)` 动态读取（当前 PTR 为 `30`），严禁写入超过上限的值。
   - `LevelComponent` 真实字段偏移通过 `il2cpp_class_get_fields` 动态解析并写入 `WickedInsight.log`（`LevelComponent fields: ...`），修改等级时同步重置 `m_levelOffset = 0` 并清零当前经验避免瞬间跳级，随后触发 `MarkStatsDirty` 重算基础属性。
3. **装备附魔、宝石槽与崇高余烬原版规则**：
   - **附魔移除宝石槽**：`EnchantmentsAPI::RemoveGemSlotsForEnchant` 证实，对白装附魔变为蓝装/紫装时，原版会清空宝石槽（蓝/紫装合法宝石槽为 `0`）。
   - **各品质合法结构**：
     - **白装（`rarity=0`）**：最多 `4` 个宝石槽（最多 2 组融合），`0` 条附魔；
     - **蓝装（`rarity=1`）**：最多 `4` 条蓝色词条（`type==0`），`0` 宝石槽，无紫词条/诅咒；
     - **紫装（`rarity=2`）**：最多 `4` 条蓝色词条（`type==0`）+ 最多 **`1` 条紫色特质词条（`type==1`）** + `1` 条红色诅咒（`type==2`），`0` 宝石槽；
     - **金装（`rarity=3`）**：保留固有铭文，最多 `2` 个宝石槽（`1` 组融合）。
   - **崇高余烬（Sublime Ember）**：每件装备最多使用 **4 次**（单条词条 `ExaltStacks <= 3`，但整件装备所有词条/宝石的 `ExaltStacks` 总和原版合法上限为 `4`）。
   - **强化等级上限**：PTR 满级 3★ 铁匠强化上限为 **`Lv.11`**；`Lv.12~14` 属于超越铁匠上限的 30 级人物可穿戴极限值。

---

## 6. 目录结构与打包发布流

```text
NoRestForTheWicked-InsightMod/
├── AGENTS.md                        # AI 交接与维护红线指南
├── ARCHITECTURE.md                  # 本文件：架构、行号索引与 API 契约
├── README.md                        # 玩家向总览与下载入口
├── assets/maomao-avatar.png         # 作者头像
├── src/                             # 全部 C++ / C# / HTML 源码
│   ├── hid_proxy.cpp & hid.def      # 无冲突通用代理加载器 (47 导出)
│   ├── WickedInsightMod.cpp         # 核心修改器 DLL
│   ├── WickedTrainerOverlay.cs      # WebView2 游戏内悬浮层
│   ├── WickedTrainerUI.html         # 前端单页应用
│   ├── WickedUpdater.cs             # 自动更新 + 崩溃自救守护进程
│   ├── WickedDifficultyLock.cpp     # 联机最高难度锁定补丁
│   └── WickedInfiniteLives.cpp      # 联机瘟疫无限命数补丁
├── packaging/                       # 三个发布包的说明文本、version.txt 与批处理脚本
└── scripts/build.bat                # 一键编译脚本（输出至 dist/build/）
```

> 排查现场问题时，优先查看游戏根目录生成的 **`WickedInsight.log`**，其中完整记录了 IL2CPP 反射地址、`LevelComponent` / `HeroInventoryComponent` 实时字段偏移、4 个 Hook 安装状态及 HTTP 服务启动结果。
