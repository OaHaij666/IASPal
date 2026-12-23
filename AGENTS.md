# IASPal

处理人物转换失败前阅读 [诊断指南](skills/iaspal-repair/SKILL.md) 和 [转换原理](docs/ALGORITHM.md)。玩家端修复入口见 [Skill](skills/iaspal-repair/SKILL.md)。

从仓库根目录执行 [构建与测试](docs/BUILD.md)。运行时修改需要重新打包两个平台，核对导出的 Lua 与 runtime/ 一致。共用文档只在 docs/ 修改，发布脚本会同步到软件包与独立 Skill。不要在 dist/ 手改生成物。

local/ 保存用户原包、演示皮肤和实验记录。projects/smoke-tests/ 和 docs/ 下原有中文笔记独立维护。发布时检查 [资源清单](THIRD_PARTY_NOTICES.md)，不要将本地文件或游戏日志随源码提交。
