# IASPal · 幻兽帕鲁幻化衣橱

把《绝地潜兵 2》（Helldivers 2）的人物模组带进《幻兽帕鲁》。IASPal 将 IAS 角色包和普通护甲替换模组转换成可安装的皮肤。进入单机世界后，按 **F4** 就能换角色、切换服装和配饰，或调整头发与衣物的摆动。

**[下载 Windows x64 版](https://github.com/OaHaij666/IASPal/releases/latest/download/IASPal-windows-x64.zip) · [下载 Linux x64 版](https://github.com/OaHaij666/IASPal/releases/latest/download/IASPal-linux-x64.tar.gz) · [全部版本与发布说明](https://github.com/OaHaij666/IASPal/releases)**

## 第一次使用

准备好一个人物模组，并为《幻兽帕鲁》安装 UE4SS 4.0.0（构建 `30afe5ff`）。转换器可以离线运行，无需安装《绝地潜兵 2》、IAS 客户端、Blender、虚幻引擎或 Python。

1. **打开转换器。** 完整解压下载包，Windows 运行 `IASPal.exe`，Linux 运行 `./IASPal`。
2. **选择人物。** 点击「打开人物包」，选择 `.zip` 或 `.7z`。如果作者将模型和材质分开发布，先打开 `PurePatch`，再点「补充材质包」选择配套的 `SharedMaterials`。
3. **导出安装包。** 选择初始外观，点击「导出安装包」。想在游戏里切换其他外观，请保持「仅导出当前组合」未勾选。
4. **安装并打开衣橱。** 退出游戏，把导出 ZIP 里的 `Pal` 文件夹合并到游戏根目录下已有的 `Pal` 文件夹。进入单机世界，按 **F4** 打开衣橱。

转换器导出的安装包包含全 C++ 游戏运行时。已有 Lua 版皮肤请用新版转换器从 HD2 原包重新导出，并按安装说明移走旧衣橱和旧皮肤。[安装、更新与卸载](docs/INSTALL.txt)

## 在衣橱里能做什么

- **切换皮肤和差分。** 同时安装多套皮肤后，用角色名两侧的箭头切换。每套皮肤会在本次游戏中分别记住服装、配饰等选择。
- **使用自定义骨架。** IAS 角色保留自己的骨架比例。动作补偿会调整手脚落点，减少握持工具或武器时的错位。
- **调节附加骨骼物理。** 在 F4 衣橱调整「物理幅度」，范围为 0%–300%。滑条统一调节重力、动作和碰撞产生的附加骨骼形变，0% 恢复动画姿势。详细操作见[使用说明](docs/README.md)。
- **切换普通护甲和体型。** 一个模组替换多套护甲时，可在「护甲与体型」里切换整套外观和配套头盔。普通护甲使用 HD2 原版骨架，无附加骨骼物理。

| 快捷键 | 功能 |
| --- | --- |
| F4 | 打开或关闭衣橱 |
| F5 | 开关附加骨骼物理 |
| F7 | 切换到下一套皮肤 |
| F8 | 并排预览 |
| F9 | 应用皮肤或恢复原角色 |
| F10 | 开关动作补偿 |
| F11 | 切换第一组差分 |

## 兼容性与故障排查

支持带静态人物描述的 IAS 2.x 纯 Patch 和使用原版骨架的普通人物护甲包。遇到包含多个独立人物的合集，请先解开外层压缩包，按人物分别转换。

支持 IAS 2.2.1 的头发与衣物物理、衣物驱动、形态键和自动眨眼。独立 HD2FF FaceProfile 可通过「补充表情包」或 `--face` 加载。进入单机世界按 F4 打开「表情」调节。旧皮肤需要重新转换才能获得之前未导出的数据。

支持采用 **EFS 1.1** 或 **Workshop Shared v7** 已识别材质布局的皮肤。直接打开皮肤包即可。EFS 脸部用 IASPal 的 SDF 材质，脸部保留场景光照，阴影随头部与主光方向变化。其余 EFS 分区和 Workshop 使用帕鲁内置材质近似。IAS 原生形态键使用辅助骨骼重建顶点位移。未识别的 Shader、AQ Ultra 和独立着色器库仍会导致整包拒绝。

- 转换失败时，点击「导出诊断」，查看[用户手册与 CLI 参数](docs/README.md)，或配合 [iaspal-repair Skill](skills/iaspal-repair/SKILL.md) 排查。
- 连续切换皮肤时曾出现卡死。若遇到此问题，请保留本次的 `UE4SS.log`，在 [Issues](https://github.com/OaHaij666/IASPal/issues) 中注明切换前后的皮肤、差分和物理设置。

## 致谢与授权

感谢 **Estecsky** 开发 [HD2 Integrated Armor System（IAS）](https://github.com/Estecsky/HD2-Integrated-Armor-System/)，并授权 IASPal 将 IAS 移植到《幻兽帕鲁》。IASPal 沿用了 IAS 的自定义骨架和外观差分设计，并适配了原版物理解算器。

也感谢为《绝地潜兵 2》制作人物模组的作者们。分享转换后的皮肤时，请遵守相应作者对模型、贴图和其他素材的使用与分发要求。

## 开发文档

[构建与测试](docs/BUILD.md) · [转换原理](docs/ALGORITHM.md) · [第三方资源说明](THIRD_PARTY_NOTICES.md)
