# 第三方资源说明

感谢 Estecsky 授权 IASPal 移植 [HD2 Integrated Armor System（IAS）](https://github.com/Estecsky/HD2-Integrated-Armor-System/)。

| 项目 | 来源及使用方式 | 使用与分发说明 |
| --- | --- | --- |
| IAS 物理解算 | converter/physics_source.py 从指定 IAS 2.2.1 SDK 源码包中提取并适配两个模块 | 经 IAS 作者授权移植。参考求解器随 C++ 运行时及 Lua 兼容包分发 |
| Lua 5.4.7 | C++ 衣橱和兼容物理模块静态链接 Lua C API | 许可证见 runtime/LICENSE-Lua.txt，随 DLL 分发 |
| nlohmann/json 3.12.0 | C++ 衣橱用它读取角色描述 | MIT 许可见 runtime/LICENSE-nlohmann-json.txt，随 C++ 衣橱分发 |
| HD2 普通骨架 | tools/stock-rigs/ 将本地采集结果构建为离线索引 | 核对采集数据、目标清单与索引的分发条件，元数据记录快照来源及缺项 |
| UE 模板与界面 | tools/ue/ 的生成脚本和 UE 5.1.1 烘焙产物 | 区分生成脚本和预编译资产，核对随转换器和皮肤包分发的条件 |
| Python 及依赖 | build/ 的 PyInstaller 规格和依赖列表 | 核对 Linux 和 Windows 实际打包的组件与随附许可文本 |
| 皮肤、贴图和演示素材 | 各自的模组作者 | 仅用于本地验收。公开截图、视频或成品前核对各自授权 |

不要用项目源码许可证覆盖第三方内容。即使 Git 忽略了原始输入，发行文件仍可能嵌入其内容。发布者应逐项检查最终产物。
