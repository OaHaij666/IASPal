# IASPal

将 Helldivers 2 的 IAS 2.0 人物包和普通护甲替换包转换为幻兽帕鲁单机皮肤。转换器提供图形界面和命令行，游戏端通过 UE4SS 提供 F4 衣橱、独立差分、动作补偿和附加骨骼物理。

**当前为本地测试版。** 仅转换已识别的原版材质。含自定义 Shader 的包会被拒绝。HD2FF 动态表情尚未移植。连续换肤曾出现卡死，原因仍在排查。

## 使用

1. 从已构建的发行包启动 Linux 或 Windows 版转换器，选择人物包和作者提供的配套材质。
2. 导出安装 ZIP，检查警告和保留的体型、差分与物理信息。
3. 退出游戏，按[安装说明](docs/INSTALL.txt)合并到装有 UE4SS 的游戏目录。进入单机世界按 F4 打开衣橱。

使用打包好的程序无需安装 UE、Blender 或 Python。详见[用户手册](docs/README.md)和[转换故障排查](skills/iaspal-repair/SKILL.md)。需要 AI 协助时可用 [iaspal-repair](skills/iaspal-repair/SKILL.md)。

## 开发

| 目录 | 用途 |
| --- | --- |
| converter/ | Python GUI、CLI、资源解析、转换和安装包生成 |
| runtime/ | 游戏端 Lua 管理器和衣橱 |
| assets/ | 图标、模板、预编译界面和骨架索引 |
| tools/ | UE 模板生成、骨架采集和 HD2 数据检查 |
| tests/ | Python 与 Lua 回归测试 |
| build/ | 双平台打包和发行校验 |
| skills/ | AI 修复 Skill 源文件 |
| docs/ | 使用手册、技术文档和诊断指南 |

[构建与测试](docs/BUILD.md) · [转换原理](docs/ALGORITHM.md) · [第三方资源清单](THIRD_PARTY_NOTICES.md)

源码清单不含全部构建输入。完整构建需要另行准备经授权的物理模块、骨架数据和 UE 资产。
