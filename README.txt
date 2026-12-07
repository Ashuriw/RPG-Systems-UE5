RPG Systems for UE5 (UE5 RPG 核心系统模块)
环境：Unreal Engine 5.7 / C++ / Blueprint

一、项目简介
    A. 概述
        本项目包含两套为 UE5 量身定制的可复用游戏系统：智能目标选择系统 (RPGTargetSelection) 与 基于栈的相机管理系统 (RPGCameraSystem)。
        两个系统均采用数据驱动与接口解耦架构，所有配置通过 UDataAsset 完成，支持 100% 蓝图扩展，可直接作为独立插件嵌入到任何 RPG 或动作游戏项目中。
    B. 目录结构
        1. Plugins/RPGTargetSelection：目标选择系统源码与配置
        2. Plugins/RPGCameraSystem：相机系统源码与配置

二、RPG 智能目标选择系统 (RPGTargetSelection)
    A. 核心功能
        1. 组件
            a. 提供 URPGTargetSelectorComponent 组件，可挂载到任意 Pawn。
            b. 通过 USphereComponent 实时检测范围内 Actor，自动维护候选目标缓存。
        2. 多模式选取
            a. 支持 5 种选取算法：手动 (Manual)、最近距离 (AutoNearest)、屏幕中心角度 (AutoAngle)、加权评分 (AutoScored)、威胁值优先 (AutoThreat)。
            b. 通过 ERPGTargetSelectionMode 枚举切换。
			c. 也可通过继承URPGTargetScoreStrategy来自己提供选取标准
        3. 实时过滤机制
            a. FOV 视锥过滤：基于控制器旋转或 Actor 朝向，过滤视野外的目标。
            b. 视线校验 (LOS)：通过 LineTrace 检测目标是否被障碍物遮挡。
            c. GameplayTag 过滤：支持必须包含或必须排除的标签，可配置为要求所有标签或任意标签。
        4. 历史与覆盖
            a. 目标历史记录：根据近期选中频率给予评分加成，并随时间衰减，避免频繁来回切换。
            b. 运行时参数覆盖：通过 FRPGTargetSelectionOverrides 在技能或特殊状态下临时修改搜索半径、权重等，支持 Duration 自动恢复。
    B. 技术亮点
        1. 数据驱动配置：所有参数封装在 URPGTargetSelectionDataAsset 中，策划无需改代码即可调整手感。
        2. 接口解耦：通过 IRPGTargetableInterface 标记可被锁定的目标，组件只依赖接口，不关心具体 Actor 类型。
        3. 策略模式扩展：默认按距离、角度、威胁值加权计算，可通过派生 URPGTargetScoreStrategy 自定义评分逻辑。
        4. 生命周期安全：目标销毁自动解绑、丢失视线宽限时间、自动清除失效目标，避免空指针。

三、RPG 相机系统 (RPGCameraSystem)
    A. 核心功能
        1. 镜头栈架构
            a. 提供 URPGCameraComponent 替代默认相机，内置 URPGCameraModeStack 管理多镜头层叠。
            b. 支持镜头平滑混合 (BlendIn/BlendOut)，过渡期自动进行位置线性插值与旋转 Slerp。
        2. 优先级仲裁
            a. 通过 URPGCameraTagPriorityAsset (GameplayTag 树) 定义镜头优先级。
            b. 栈自动按优先级插入、处理越权阻塞 (CanBlockTags)，同 Tag 自动体面退场。
        3. 智能避障
            a. URPGCameraPenetrationPreventer 使用主探测器 + 多个侧探测器 (Feeler) 进行球体扫描。
            b. 支持预测性避障，通过 DistBlockedPct 平滑推离相机，避免穿墙硬切。
        4. 生命周期管理
            a. FRPGCameraModeGuard 提供 RAII 守卫，构造 Push 镜头、析构自动 Pop，避免手动管理。
            b. 支持一次性演出镜头 (OneShot)，播完自动退场。
    B. 技术亮点
        1. 混合架构：稳定态直接取栈顶位姿保证性能，过渡期加权混合保证平滑。
        2. 数据资产驱动：镜头参数与优先级均通过 DataAsset 配置，编辑器内实时刷新。
        3. 预测性避障：侧探测器提前检测即将发生的碰撞，视觉表现更自然。
        4. 接口扩展：IRPGCameraAssistInterface 允许外部控制忽略碰撞的 Actor、指定避障目标、监听穿透事件。

四、快速开始
    A. 安装步骤
        1. 将 Plugins/RPGTargetSelection 和 Plugins/RPGCameraSystem 文件夹复制到目标项目的 Plugins/ 目录下。
        2. 右键目标项目的 .uproject 文件，选择 Generate Visual Studio project files。
        3. 编译项目，在 UE 编辑器的插件列表中启用这两个插件。
    B. 基础用法
        1. C++ 集成
            a. 在 Pawn 的构建脚本中添加对应模块的依赖。
            b. 创建 URPGTargetSelectionDataAsset 和 URPGCameraTagPriorityAsset 数据资产进行配置。
        2. 蓝图调用
            a. 将 RPGTargetSelectorComponent 添加到 Pawn。
            b. 在蓝图中调用 AcquireTarget、SwitchTarget 等函数。
            c. 通过 PushMode 和 PopMode 管理相机镜头。

