# 构建与测试

下列命令从仓库根目录执行。源码环境需要 Python 3.12、Tk 和 LuaJIT，窗口测试使用桌面显示。Windows 打包环境单独安装锁定依赖。

## 运行源码

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r build/requirements-dev.txt
python converter/convert.py --help
```

## 完整构建前准备

| 位置 | 准备方式 |
| --- | --- |
| assets/templates/templates.zip | 准备 Blender、UE 5.1.1 和 Pillow，执行 `bash tools/ue/build.sh "$(mktemp -d)"`。可设置 BLENDER 和 EDITOR_CMD。该命令会重写模板 |
| assets/ui/WBP_IASPal.uasset 和 WBP_IASPal.uexp | 在空的 Pal UE 工程执行 tools/ue/window.py，烘焙 /Game/IASPalUI，将成对产物放入该目录 |
| assets/data/hd2_stock_rigs.json.zlib 和同名元数据 | 按[转换原理](ALGORITHM.md)用对应采集包和 AQ 快照重建。采集前由 tools/stock-rigs/make_targets.py 生成 targets.json |
| local/inputs/IAS-MDL*.zip | 指定版本的 IAS-MDL 源码归档，两个模块的摘要由 converter/physics_source.py 校验。请只使用有权使用的来源 |

Git 不包含上述二进制输入。Linux 不传求解器可构建不内置物理模块的程序。完整的双平台发行流程需要所有输入。

## 回归和打包

```bash
bash build/test.sh
bash build/bundle.sh local/inputs/IAS-MDL*.zip
bash build/bundle_windows.sh local/inputs/IAS-MDL*.zip
bash build/test.sh dist/windows-x64/_internal/runtime/ias_solver.lua
python build/release.py
(cd dist && sha256sum -c SHA256SUMS.txt)
```

每次只传一个物理源码包。Windows 跨平台构建脚本使用独立的 Wine 前缀，会下载并校验 Python 安装组件和依赖。原生 Windows 构建见 build/windows.spec 顶部说明。仅运行源码时可使用 `--solver` 指定物理归档。

测试脚本默认运行转换器与采集器的 Python 用例，以及 Lua 衣橱和骨架测试。提供受信任的求解器路径后还会验证惯性和物理步进。实际游戏画面、动作接缝和连续换肤仍需单独验证。

## 发行清单

dist/ 中仅四个压缩包和 SHA256SUMS.txt 属于候选发行文件。linux-x64/ 与 windows-x64/ 是打包中间目录。运行时更新包用于已有衣橱的安装，首次安装使用转换器导出的皮肤 ZIP。Skill 在打包时从 docs/ 收集手册，使用独立版请解压整个 iaspal-repair.zip。

正式发布前核对[资源清单](../THIRD_PARTY_NOTICES.md)，解压两端发行包，用相同输入执行真实导出，核对安装 ZIP 中的运行时脚本、选项、模型 PAK 摘要和警告。
