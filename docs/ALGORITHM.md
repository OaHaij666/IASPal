# IASPal 转换原理与兼容边界

## HD2 原版骨架库

采集来自 HD2 Steam BuildID `27243501`。装备目录和标准关节列表取自 AQ SDK 提交 `f999f3375407020d4ea827db132b2b53b655aa89`。装备登记文件的整体摘要与 SDK 快照不同。构建时逐项比对归档、Unit ID 和原版 Unit 主记录的 SHA-256。采到的 3279 条装备引用均匹配，第三人称 Avatar 的 Unit 摘要也和 SDK 一致。该比对未覆盖 GPU 数据。

| 采集项目 | 已读引用 / 目标引用 |
| --- | --- |
| 139 个身体归档 | 3114 / 3114 |
| 164 个头盔归档 | 165 / 166 |
| 第三人称 Avatar | 1 / 1 |

B-02 阴霾守望者头盔的归档 `782350ebeb6de6d8` 未找到，Unit `f6951a878a05b33c` 标为缺失。查这一项时报告具体归档和 Unit。全部范围仅限本次采集目标。另有 290 个节点哈希没有原始名称，按 `hash_XXXXXXXX` 保留。采集数据未包含原版网格、贴图、程序或动画。

`stock_rigs.standard_skeleton()` 从 Avatar 的 108 个场景节点中取出 AQ 登记的 64 个关节，按原始父子顺序重建父索引，以 `root` 为起点。每个关节保留原始 `source_index`。普通人物转换和独立诊断读取索引。已有 IAS 人物继续使用作者骨架。

`stock_rigs.recipes(archive)` 返回该物理归档的装备键、体型编号、槽位和 Unit ID。按 AQ 的 `lifecycle.physical_contracts` 规则处理共用归档和具体变体的归属，共保留 280 条身体组合和 164 条头盔组合。通过 `rig_for(archive, unit)` 取原始记录，`named_nodes` 返回名称、哈希、零基父索引和全局绑定矩阵。部件有自己的节点顺序、父链及姿态，不能将标准骨架索引直接当作部件索引。2050 条去重记录共 49935 个节点，按原始 float32 位模式共用 1111 个矩阵。保留源文件的矩阵顺序，转换到列向量约定时需要转置。

从 IAS 项目根目录执行以下命令可在独立目录重建并核对全部节点，使用采集器返回的内层 ZIP。脚本只读取指定数据，校验通过后再将生成的两份文件一起放入 `assets/data/`。两平台都需重新构建。

```sh
python tools/stock-rigs/build_index.py hd2-stock-rigs.zip aq.zip --out rebuilt-rigs
```

## 从作者的导出流程确定输入

对照了 [IAS 版本仓库](https://github.com/Estecsky/HD2-Integrated-Armor-System/tree/8ff87c5e2d05a1481f9fb9a6f89ade452321fd5b) 和 [HD2SDK AQ Edition](https://github.com/Estecsky/HD2SDK-AQ-Edition/tree/f999f3375407020d4ea827db132b2b53b655aa89) 的固定快照。前者记录 IAS 2.1.3 的角色、引导包、旧 Mod 和挂点行为，后者包含实际导出器。下表按制作顺序说明。

| 作者端 | 成品里可用的数据 | 转换端处理 |
| --- | --- | --- |
| 用 SDK 为身体或头盔选择装备，隔离原始资源，保存模型和配套骨架 | 私有 Unit、Bones、网格与资源引用 | 按类型和 64 位 ID 建索引，读取真正用于穿戴的私有 Unit |
| 配置自由差分或一组同时换色的部件 | 来源部件、默认目标、组、选项、局部路由表 | 展开当前体型使用的来源部件，保留作者的联动关系 |
| 编译辅助骨、绑定姿态、PhysBone 和可选服装姿态规则 | 静态人物描述、每个目标 Unit 的动画配置及独立物理表 | 从绑定矩阵重建骨架，以原始索引和名称校验链、碰撞体、父子关系 |
| 导出人物、材质和可选的军械库预览 | 多个 `.patch_N` 和同名附属数据，独立材质可另发 | 数字槽叠加材质，按路由寻找可见网格。忽略预览宿主在军械库中的摆放方式 |

核对代码时可以从 [solver_export.py](https://github.com/Estecsky/HD2SDK-AQ-Edition/blob/f999f3375407020d4ea827db132b2b53b655aa89/hd2_system/ias_pure/solver_export.py) 的 `compile_owner` 开始。重点函数如下。

- [ias_appearance.py](https://github.com/Estecsky/HD2SDK-AQ-Edition/blob/f999f3375407020d4ea827db132b2b53b655aa89/hd2_system/ias_pure/ias_appearance.py) 的 `body_groups`、`appearance` 区分整组配色和自由搭配。
- [export_appearance.py](https://github.com/Estecsky/HD2SDK-AQ-Edition/blob/f999f3375407020d4ea827db132b2b53b655aa89/hd2_system/ias_pure/export_appearance.py) 的 `model_shapes` 为不同装备方案收集实际来源。配套 [rc64_model.py](https://github.com/Estecsky/HD2SDK-AQ-Edition/blob/f999f3375407020d4ea827db132b2b53b655aa89/hd2_system/ias_pure/rc64_model.py) 的 `target_sets`、`build_hosts` 和 `render_owner` 分别限定差分归属、生成预览宿主和写出静态描述。
- [patch_layout.py](https://github.com/Estecsky/HD2SDK-AQ-Edition/blob/f999f3375407020d4ea827db132b2b53b655aa89/hd2_system/ias_pure/patch_layout.py) 定义附属文件及材质覆盖顺序。[export_profiles.py](https://github.com/Estecsky/HD2SDK-AQ-Edition/blob/f999f3375407020d4ea827db132b2b53b655aa89/hd2_system/ias_pure/export_profiles.py) 描述共享链、姿态规则、版本和物理表。

## 普通护甲的识别和重绑定

对照上述 AQ 快照的 [ordinary.py](https://github.com/Estecsky/HD2SDK-AQ-Edition/blob/f999f3375407020d4ea827db132b2b53b655aa89/hd2_system/ias_pure/ordinary.py)、`ordinary_archive.py`、`lifecycle.py` 和 `live_stock.py`。IASPal 离线读取本地装备目录和绑定矩阵，直接生成帕鲁的资源与衣橱描述。

1. 所有 Patch 先扫描着色器。按完整相对路径判重，在人物描述或匹配原版 Unit 的上级目录识别清单。两条路径都先处理 Include、Exclude、Options 和 SubOptions，再检查生效补丁的重名、附属文件、冲突和 Lua 类型。对主体中存在的 Lua 必须通过 IAS 静态解析。单独分发的原生 render_config 仅在它是该 Patch 唯一记录且 ID 与归档一致时忽略。跨归档同 ID 材质逐层比对。只自动合并两组独立、无重叠、归档和部件均能确认分别属于身体与头盔的选项。互斥版本需要分开输入。
2. 按物理归档及通用启动归档 `9ba626afa44a3aa3` 中的 Unit ID 查询装备键、体型、域和槽位。对应多个 Unit 的槽位必须完整。局部替换需要明确的物理来源或该归档独有的部件。共用部件形成另一完整方案的子集时，移除这种重复的局部匹配。原生变体需要实际物理归档证据。相同槽位和相同部件的别名放入 `alternatives`，保留有明确来源的不同护甲。
3. 去除装备名称中的头盔标记后配对。同一护甲的多种体型共享头盔。若整个包仅有一个身体系列和一个名称不同的头盔，关联并提示。多个无明确归属的头盔默认不附加，单一身体系列可显式选头盔。不会把每个身体和每个头盔任意组合。
4. 用 Unit 原始顺序解码关节调色板。允许缺省 Bones，用 32 位哈希补名并检查父链、名称与唯一性。核对被替换 Unit 的标准关节，只有同装备同槽的各体型均恰有一个 Unit，且所有共有帧的绝对误差不超过 0.00002 时，才可认定使用另一体型的参考。记录 `stock`、`alternate` 或 `authored` 供排查。
5. 每个有权重的关节都从实际作者绑定矩阵 A 映射到共享 Avatar 绑定矩阵 B，顶点按权重混合 `B × inverse(A)`，法线用线性部分的逆转置再归一化。参考姿态用于确认来源，烘焙始终保留作者的真实起点。缺少的标准关节追加到调色板尾部供 IK 使用。实际蒙皮需要躯干，局部替换还检查腿部权重。不会填入原版身体网格。普通包关闭附加骨物理。
6. 每个通过初检的整套方案生成一个 `equipment` 选项。按域、槽位、槽内序号覆盖全部路由，空槽写 `hidden`。运行时按选项 ID 区分可见部件相同的选项。完全相同的几何、权重、UV、切线和材质可复用同一个渲染组件。存在分片或多套调色板时保留各自的资源。若只有一个方案或启用单独导出则省略该组。

对于已用 AQ 转成 IAS 的普通护甲，`ordinary.unwrap` 核对每份 legacy 描述的 ordinaryReplacement、共同命名空间、原始归档、装备、体型、完整槽位和私有 Unit 引用。恢复原 ID 后共用普通护甲流程。独立 IAS 人物仍要求一份人物描述。普通护甲的多套方案和缺件方案在衣橱合并前按真实权重验证，缺少躯干的部件、缺少腿部蒙皮的局部护甲在候选中标记失败。只要其他候选通过，仍可导出。

## 附加骨骼物理

`physics_source.py` 从本地 IAS 2.2.1 SDK 源码包分别核对两个源文件的 SHA-256，保留原始固定步、输入采样、按链根保存和插值形状、普通链及接触求解路径。仅适配引擎的姿态读写与统计，不执行待转换皮肤中的 Lua。每个活动部件维护自己的余量，使用作者的 `fixed_dt`，省略时取 1/60 秒。超过八个步长或链根在求解空间跳变超过三米会重置。切换无关差分保留仍在使用的部件历史。日志的 profileSteps 和 profileResets 在所有部件间求和。

运行时先用 IAS 绑定器校验每个部件，确定碰撞和驱动的依赖关系。带 `shareable` 或 `shareKey` 的链保留 IAS 的 Lua 参考路径，以维持多个部件之间共享动画采样的语义。普通点约束链由 `native/` 的 C++ 模块独立采样、积分和回写。C++ 使用双精度，保持 IAS 的计算顺序、固定步长、锚点空间插值、嵌套链挂接、球体、胶囊体、平面和关节限制。独立姿态规则支持线性、平滑、PCHIP、可编辑 Hermite 和五次平滑曲线。每个部件保留自己的 Verlet 历史，差分复用只更换输入表。C++ 每帧按需读取源骨和驱动骨，写入复用的输出表。显示姿势不会反馈到下一轮计算。

带关联条带、动态碰撞体、连续线段碰撞或同一步物理反馈驱动的配置整体保留 IAS 的 Lua 求解，避免拆开耦合的求解时钟。模块缺失时可完全由 Lua 运行。若原生步进报告错误，仅该部件回到本帧动画姿势重新初始化。日志中的 `Physics profiles` 记录绑定时的后端分配。

求解器接收完整的角色位移和旋转，按作者配置计算重力、弹性、阻尼和碰撞。回写时以本帧动画姿势为基准，将物理解算得到的位置偏移和最短旋转角乘以「物理幅度」，范围 0% 至 300%。100% 直接回写求解结果。超过 100% 的外推可能改变可见的骨段长度或让衣物穿过原本的碰撞边界。回写姿势与求解历史独立，0% 跳过求解，从 0% 调回正值时按当前动画姿势重新初始化。

导出时保留原始父索引、物理资源版本、衣物驱动与参考骨。运行时依据实际层级、关节所有权、链条连接和碰撞体选择普通链、接触求解或衣物路径。V2 衣物支持五种曲线类型和作者指定的链顺序。每个部件保留附加骨及其子骨的独立输出，同名附加骨互不覆盖。同一角色的部件按 Unit ID 排序，Lua 路径沿用 IAS 的共享链判定，C++ 路径独立求解相同输入的链。分支分别写出局部位置和旋转后，再按父骨顺序重建世界姿态。被动辅助骨采用本帧动画的局部变换。

## 形态键与表情

- 原生 v3 要求 `native_vertex_morph_v1` 描述、匹配的 Addon 资源 ID、私有材质路径、控制标量、绘制部件和 160 或 208 字节的扩展顶点布局。检查 GPU 数据头和原版材质实例的纹理、参数与继承链，转换只读取实例和顶点数据。该检查确认的是数据布局，无法证明二进制程序的作者身份。不会把原程序写入安装包。
- 按 SDK 顺序拼接前三组 UV 的 zw 与后续 float4，读取 6 或 9 个位置增量。每个辅助骨与原蒙皮骨共用绑定矩阵，权重和原父骨不变。单个绘制段的不同位移组合超过 160 个时，以最远点选择代表向量。报告给出源骨架单位的最大单通道采样误差。独立的目标法线未应用，表情光照有差异。
- HD2FF 读取静态表，核对 Unit ID、场景大小、头部、节点名、父级与绑定位置。局部位移通过头骨绑定矩阵转换到模型空间。F4 仅显示当前可见部件的通道，按皮肤保留会话状态。IAS 权重使用 `(value - baseline) / scale`。闭眼采用正弦半波，默认间隔 3.8 秒、时长 0.16 秒。手动调节优先于自动眨眼和元音口型。

## IAS 人物的自动规划

1. 只解析 Patch 目录和 Lua 字面量。输入要求一份 `local model = {...}` 人物描述，可以有多份 `return {...}` 物理表。接受 schema 1 的 pose164 和 legacy。legacy 从 Unit 读取绑定矩阵，并通过同一组人形关节校验。区分角色、配套骨架、前置与独立材质。流式贴图优先读 `.stream`，无流式段再取 `.gpu_resources`。每条资源先检查自定义 Shader，通过后才允许同一归档中的更高数字槽覆盖同 ID 材质和贴图。跨归档内容不同、独立补充包互相冲突时停止，避免猜测加载顺序。
2. 枚举作者声明的身体与头部组合，最多 1024 个。仅有身体时增加空头部方案。组内一个选项可以改变多个来源部件。对一个体型，取所有选项涉及的来源与该体型来源的交集。每个选项均补齐这些键，缺项回到默认 Unit，避免切换后残留上个选项的衣物。跨组争用同一键会报错。
3. 对当前组合取所有可能使用的目标 Unit 的并集。举例来说，十组互相独立、每组控制一个部件、每个部件三个选择，共有 59,049 种穿法，最多只需处理 30 个不同的 Unit。启用「仅导出当前组合」才会缩减到初始所选的部件。空 Unit 用 `hidden` 保留开关，不创建网格。合并效果完全一样的选项，拒绝能把整个角色隐藏的组合。
4. 检查每个唯一 Unit 的 LOD0、材质绑定、骨架和物理索引。每个输入包与修复配置对应一个 SourceModel。预检、窗口切换、导出共用解析结果，菜单和网格都使用同一份候选路由。先排除不符合用户指定方案和差分的候选，优先顺序是有效性、可切换差分组数、来源部件数、作者声明顺序。固定体型编号、皮肤名和部件哈希均不参与打分。
5. `--list` 只做初检。`--check` 和实际导出会解码网格并验证骨骼合并、权重和尺寸。自动模式下首选网格失败就试下一个符合约束的候选，并记录原因。图形界面按当前下拉框的明确选择导出。不会自动关闭物理、丢弃未选差分或把未知 shader 当作已支持。
6. 对每个部件读取全部可见的 LOD0 网格，跨组重复引用只展开一次。按绘制段的起始顶点、局部索引和骨骼调色板重建三角面。检查蒙皮通道配对，先合并重复骨索引，再取最多四个影响，权重归一并量化到总和 255。按原始骨名及有效别名合并，要求父级、绑定位置和旋转相容。自动比例使用 0.808 米除以两侧大腿根到足部的平均竖直距离。双腿比例达到 1.12 或更大时暂停自动估算。帕鲁运行时根据当前动作计算手脚目标并补偿不同肢长。
7. 对 Advanced 使用底色和 Nar.RG，估算 IlluminateData.R 金属度、Nar.A 粗糙度及 Nar.B 环境遮蔽。对 Basic 系列和 Albedo/Normal/Mra 用 Mra 的 RGB 近似这三项。缺少辅助槽时用中性值，缺底色会报错。支持部分常见二维 DDS 编码，包括 BC1–5、BC7 和部分 RGBA/BGRA。按最终贴图、用途、通道设置去重，同一皮肤的变体共享贴图。
8. 通过预制 UE 模板生成资源。一个可见 Unit 可生成多个网格目录，衣橱脚本按路由显示当前组合。内容编号计入骨架、部件选择、网格、切线、UV、权重及实际贴图数据，可区分复用 ID 的不同配色。转换器先在目标目录写临时 ZIP，校验 CRC 后发布，输出含皮肤编号和 PAK 摘要的报告。

## 超出单个 UE 模板容量的角色

全局骨架保留所有动画、物理和碰撞关系。超过 239 骨时，优先把未蒙皮且不属于必要父链的辅助骨保留在脚本中。如果单个 Unit 仍过大，按材质段和完整三角形拆分，复制接缝处已经算好的切线。每个子网格最多 32 个材质槽，按父骨闭包合并成局部骨架。若单个三角形及其必要父链已超过容量，报告错误。衣橱只管理原始 Unit，子网格跟随它同步显隐。

## 从 HD2 参数到帕鲁材质

### 先拒绝包含自定义程序的输入

`shader_policy.require_stock` 在资源去重、覆盖和差分规划前检查每个 Patch 记录。窗口、列举、预检和导出共用 `prepare`。检查人物包及独立材质包中的所有 Patch，包括未选差分和预览。独立程序与 Ultra 材质立即拒绝。疑似 IAS 形态材质暂存到静态描述和补充材质解析完成，只有匹配上文全部条件且仍是当前生效的原记录时才允许转换，未启用或被覆盖的自定义资源仍会拒绝。配置只对已通过检查的已知原版模板有效。

- 按 AQ 的 [is_embedded_shader_root](https://github.com/Estecsky/HD2SDK-AQ-Edition/blob/f999f3375407020d4ea827db132b2b53b655aa89/utils/ultra_material.py) 判定无父级且携带 GPU 程序的材质根。除上述 IAS 形态材质，沿用官方 ID 也拒绝。程序不对 GPU 字节码做来源鉴定，因此原样重打包的着色器根也会被保守拒绝。
- 拒绝独立的 `shader_library` 和 `shader_library_group`。根据新版 Ultra 的六个纹理语义槽和旧版 Ultra 的附加槽与三个参数识别独立分发的实例。仅改贴图值、颜色或亮度的原版实例不会因值改变触发检查。
- 按子到父的路径读取材质，子级覆盖父级，禁止成环。到达包外引用时，按 `shader_layouts.STOCK` 确认父材质。使用到的未识别父级会使对应候选失败，诊断会保留 ID。缺少外置依赖时，单凭一个实例无法判断另一台机器有无其他着色器补丁。转换器不执行输入中的 GPU 程序或 Lua。

### 原版模板与映射

核对 AQ 的 `utils/constants.py`、`TextureTypeLookup`、`hashlists/shadervariables.txt`、[Community Edition](https://github.com/Boxofbiscuits97/HD2SDK-CommunityEdition/tree/c0f06ed9a7d740e41d424c5a814ed4b9cbd7ed46) 及两套 SDK 的 `materials`。两个注册表去重后共 16 个父 ID。另有原版采集记录里的 `87da288c087e87e2`、`9e0a4db5c90ed6d3` 和 Filediver 标记的裁剪护甲 `8e7efcdf45ac19cf`。这 19 个 ID 是当前支持范围，HD2 本体可能还有其他布局。

| 来源 | 重建方式 |
| --- | --- |
| Basic、Basic+、旧 Basic+、Albedo/Normal/Mra | 底色、法线、Mra 的金属度、粗糙度和 AO |
| Advanced 含各发光预设 | 底色 Alpha 乘发光色，强度由动态材质控制。IlluminateData.A 与 TintMaskColor 用于局部染色，RGB 通道按上文估计 |
| Original 两版 | 清漆图的 G、B 为粗糙度和 AO，清漆不计入金属度。读取独立裁剪和发光图 |
| Alpha Clip、Alpha Clip+、Bloom / Emissive | 底色 Alpha 为金属度。独立发光贴图与裁剪遮罩分别处理。裁剪按阈值处理，保留全网格 |
| Glass / Translucent | 使用 BaseColor、OpacityBase 和打包的法线 RG、粗糙度 B、透明度 A。通过 Jewel 材质近似透明 |
| Flowing、Translucent Flow | 用帕鲁 M_Cloud 的两层 UV 滚动近似，读取噪声、色调和速度 |
| Scope、Cutout Scope、Reticle | 静态镜头遮罩、准星色及发光。受 UV0 限制，缺少第三套 UV 和镜头距离计算 |
| Armor LUT、裁剪护甲、Weapon LUT | 按 ID 遮罩的切片与 RGBA 选行。取主 LUT 第 1 列 RGB、第 7 列 A、第 11 列 R，分别用作基础线性颜色、金属度和粗糙度。法线与 AO 来自 BaseData。裁剪护甲用第二层 Alpha 反向裁剪。未还原迷彩、图案、贴花、污渍和细节层 |

AQ Cutout Scope 与社区版 Weapon LUT 共用父 ID `6b9f33361b025760`。社区版多出的迷彩和细节槽与 ID 遮罩、主 LUT 同时出现时按武器查色表处理。避免把该布局下的贴花表当成整张底色。查色表采样参考 [Filediver 的材质预览](https://github.com/xypwn/filediver/blob/bab9e230bdd599b03410c7d44a989bac24ae5f0f/cmd/filediver-gui/widgets/previews/materials/shaders/lut.frag) 与 [Paydex 的通道说明](https://github.com/paytonrog/paydex-lut-editor/blob/b714a9c762783db54ca9512f21fd3ffdaeeb2916/mappings/MaterialMappingNotes.txt)。支持最多 16 层的标准 DX10 二维 ID 遮罩数组，按包含 mip 的切片长度读取。浮点数据会限制到 0 至 1，按 8 位烘焙。

贴图缓存按通道语义区分，材质段合并另外比较效果、遮罩、亮度、颜色和速度。裁剪模板接收 AO、粗糙度、金属度顺序，普通模板使用金属度、粗糙度、AO。需要透明通道时使用 DXT5。每个动态实例只作用于换装部件。若游戏版本缺少某个父材质，运行时记录 `Material fallback` 后回到服装材质。旧版三贴图皮肤仍走原有路径。

运行时只在一次同步换装操作内按路径复用网格、贴图和父材质。切换差分时可继续使用当前角色已挂载的组件。切走皮肤会销毁组件，之后 UE 可能把同一地址分配给其他资源，旧 Lua 引用即使通过 `IsValid()` 也可能指向另一件物品。切回时按完整资源路径重新取得对象。已有皮肤只需更新共用运行时即可使用此修复。

## 需人工判断的情况

IASPal 将作者提供的私有骨架适配到帕鲁。帕鲁继续使用自己的装备挂点和动作补偿。游戏内需核对关节、手脚、衣物与表情的表现。通用修复方式见 [iaspal-repair Skill](../skills/iaspal-repair/SKILL.md)。
