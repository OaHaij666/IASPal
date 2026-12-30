# IASPal 转换故障排查参考

## 诊断命令

```bash
IASPal-cli "人物.7z" --list --json > diagnostic.json
IASPal-cli "人物.7z" --check --json > check.json
IASPal-cli "人物.7z" --check --json --materials "SharedMaterials.zip"
```

退出码 0 仍需检查 JSON 的 `plan.valid`。退出码 1 查看 `error`、`type` 和 `resource`。退出码 2 表示参数错误。使用 `--profile` 时，修复配置只保留诊断输出中 `template` 的内容和 `model_id`。

## 配置边界

`omit_units` 只允许没有任何材质的普通护甲附件，且必须保留 `model_id`。它不能隐藏真实身体部件、绕过自定义 Shader 或补造材质。`--selected-only` 只适用于明确放弃其他差分的情况。关闭物理只用于定位，不能把有物理的成品无提示地当成完整转换。

## 游戏日志

换肤故障需要保留 UE4SS 日志、最后选中的皮肤、切换前后差分、是否启用物理和日志最后完成的阶段。注册、材质应用、骨骼绑定、物理初始化、提交和持续更新要分开判断。没有线程栈时只能报告最后完成的阶段，不能把卡死归咎于某个材质或物理链。不要自动重启或结束用户正在运行的游戏。

## 交付

修复后用相同输入、材质和配置重新导出，检查 ZIP、PAK 摘要及报告中的选项、骨骼、物理链和警告。默认运行时的皮肤描述为 `avatar.json`，Lua 兼容包的皮肤描述为 `Scripts/avatar.lua`。交付修复包、最小配置、复现命令和仍需实机确认的事项。
