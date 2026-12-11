# UE5-Demo

基于 UE5.6 的 C++ 大逃杀 Demo，单人独立开发。包含从大厅开房、匹配进图、局内搜刮与交火、缩圈、倒地救援、淘汰结算到观战的完整对局链路；另有一套 MassEntity + StateTree 驱动的丧尸集群关卡模式。

🎬 **演示视频**：[27 届 UE5 C++ 客户端_哔哩哔哩_bilibili](https://www.bilibili.com/video/BV19hCHzCEMb/?spm_id_from=333.1387.homepage.video_card.click)

🛠 **技术栈**：GAS｜数据/实例分离背包 + Fragment｜FastArray 增量同步｜CommonUI + WidgetStack｜EnhancedInput｜MassEntity + StateTree｜Steam Sockets / IP 直连 + 延迟补偿

---

## 💻 核心功能

### 🎮 对局流程与机制

- **全链路闭环**：大厅开房 → 房间列表检索 → 组队 → 匹配池收人 → 跨地图旅行（队伍标识随 Travel 传递并合并）→ 局内 → 淘汰结算 → 返回大厅
- **安全区机制**：多阶段缩圈（等待 / 收缩 / 间隔）+ 每秒区外伤害与视觉处理
- **倒地与救援**：服务器计时校验距离与状态，双方显示倒计时，中断可取消
- **淘汰观战**：优先击杀者与队友，无目标退回大厅；判胜立即下发，胜方弹「大吉大利」，其余玩家统一回大厅
- **载具原型**：与出生点、物品点共用表驱动生成；C++ 负责刷点与网络复制，蓝图侧实现乘降交互（手感与碰撞伤害打磨中）

### 🎒 数据驱动的背包系统

- **架构分离**：`BackpackItemDefinition`（全场共享静态配置，不复制）+ `BackpackItemInstance`（运行时数据，Replicated）
- **Fragment 扩展**：13 种 Fragment（武器 / 弹药 / 配件 / 装备 / 药品 / 投掷物等）自由组合，新增道具只需加子类，核心逻辑不动
- **双重容量判定**：按重量与格数双重判定；支持背包内与跨槽位的拖拽、视觉跟随
- **交互**：射线拾取，武器自动填槽，配件自动装枪，各槽位带悬停 Tooltip；战利品按概率与时间预算分帧生成，死亡生成死亡盒

### ⚔️ 战斗与网络同步（GAS）

- **属性与技能**：GAS 驱动（伤害 / 治疗 / 容量修正等），GameplayTag 管理技能可用性与动画层
- **武器系统**：多槽位切枪（蒙太奇 + 动画层），全自动 / 半自动 / 点射；换弹三段动画通知（服务器校验完成时刻）；机瞄与肩射平滑插值、按发记账的后坐力回正
- **网络表现**：枪火、弹道、命中特效走 NetMulticast；投掷物抛物线计算 + 爆炸范围判定
- **击杀反馈**：击杀提示堆叠，右上角全场播报（击杀者 / 受害者 / 队友三视角文案），毒死提示

### 🏃‍♂️ 角色与动画

- 八方向移动、走跑蹲趴、Q/E 侧身探身
- **IK 与动态对齐**：武器 IK 绑定握把，RootYawOffset 旋转补偿；攀爬翻越通过射线检测 + MotionWarping 对齐落点
- 动画层接口分离五套动画层（徒手 / 步枪 / 手枪 / 近战 / 投掷）

### 🖥️ UI 与 HUD

- 28 个 `ActivatableWidget` + 13 个 `CommonUserWidget`，统一 WidgetStack 管理层级与输入模式
- 大厅全套交互（开房 / 房间列表 / 角色预览 / 准备 / 踢人）
- 局内 HUD（血条 / 准星 / 罗盘 / 装备栏 / 弹药 / 拾取提示）
- 大地图与标记（自身 / 队友 / 标点），队伍频道聊天（系统消息单播不重复）

### 🧟 Mass 丧尸模式（性能展示）

- **架构**：MassEntity 承载实体，移动 / 索敌 / 攻击由 Processor 批量处理，不走 Actor Tick；StateTree 做决策（追逐 / 出拳，带阈值死区避免抖动）
- **数据驱动**：数量 / 血量 / 速度 / 伤害 / 掉落全 DataTable 配置；关卡表驱动推进
- **极致优化**：索敌只查附近小列表；身边避让与命中判定走空间哈希（单元格 200，固定查 3×3 邻域）；表现层用实例化 Processor + 僵尸 Actor 承担受击反馈

🔥 **实测数据（`stat unit` 截图）**：一万实体、3840×2160 原生 4K、RenderRes 100%、超高画质，**48.08 FPS**（Frame 20.80 ms / **Game 14.71 ms** / **GPU 19.16 ms**，Draw Calls 2346）。瓶颈在 GPU，逻辑线程仅占 15 ms。

---

## 🌐 网络架构

- **同步机制**：Replicated 属性 + FastArray 增量同步 + Server / Client RPC + NetMulticast 表现广播 + 旅行参数传递
- **延迟补偿（Lag Compensation）**：`LagCompensationSubsystem` 保存 **1.2 秒**位置历史（**30 Hz** 采样），命中判定时通过 `RewindTraceHit` 回溯到开火时刻的敌方位置，实现服务端权威防作弊与手感补偿
- **联机方案**：Steam Sockets / IP 直连，默认端口 7777，在 PIE 多窗口与打包版多进程下验证组队、淘汰与结算

---

## 📁 目录结构

```
PUBG/
├── Source/PUBG/
│   ├── Public/
│   │   ├── Actor/                    # 拾取物、子弹、手雷、死亡盒、刷点、安全区、观战相机
│   │   ├── ActorComponent/           # BackpackManagerComponent
│   │   ├── AttributeSet/             # CharacterAttributeSet
│   │   ├── AbilitySystemComponent/   # CharacterAbilitySystemComponent
│   │   ├── Character/                # PlayerCharacter
│   │   ├── PlayerController/         # GlobalPlayerController
│   │   ├── PlayerState/              # GlobalPlayerState
│   │   ├── GameMode/                 # LobbyGameMode / PlayGameMode / PUBGGameHUD
│   │   ├── GameInstanceSubsystem/    # 房间、匹配池、会话与旅行
│   │   ├── GameplayAbility/          # 绷带、拳击、攀爬翻越
│   │   ├── Object/                   # 背包定义 / 实例 / 13 种 Fragment
│   │   ├── AnimInstance/             # 动画实例与动画层接口
│   │   ├── AnimNotify/               # 换弹三段、脚步、切枪
│   │   ├── CommonActivatableWidget/  # 28 个界面
│   │   ├── CommonUserWidget/         # 13 个列表项与控件
│   │   ├── Mass/                     # 生成器、StateTree 任务、子系统、Processor
│   │   ├── Subsystem/                # LagCompensationSubsystem
│   │   ├── Settings/                 # 用户设置
│   │   └── Localization/             # 本地化工具库
│   └── PUBG.Build.cs
├── Content/                          # 资产目录（不公开）
└── Config/                           # 工程配置、网络驱动、碰撞与输入
```

---

## ⚠️ 已知限制

- `Content` 资产未公开，克隆后可以编译，但无法直接运行完整游戏
- Mass 丧尸模式为本地关卡演示，不与联机对局混合
- 载具为蓝图原型，驾驶手感与网络同步未完全打磨
- 暂无专用服务器与十人以上同局验证
- 天气与完整音效库尚未实现

---

## 🚀 后续规划

- **玩法**：投掷物抛物线预测、天气与昼夜、载具手感与碰撞伤害
- **表现**：动画混合过渡与 IK 贴合、音效库补全、僵尸行为细化
- **联机**：专用服务器、匹配池扩容、十人同局演示
- **工程**：同步数据量压缩、背包 UI 手感与排序、打包体积裁剪

---

**项目仅用于学习目的，不包含 PUBG 原始资产。**
