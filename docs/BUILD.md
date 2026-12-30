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
| runtime/ias_physics.dll | 由 native/ 构建的 C++17 Win64 模块。Windows 版游戏和 Proton 使用同一模块 |
| runtime/ias_solver.lua | 随源码提供的 IAS 2.2.1 求解器。需要重新生成时可指定对应的 SDK 源码归档，converter/physics_source.py 校验两个模块的摘要 |

先构建并安装原生物理模块，再用仓库中的预编译模板、界面、骨架索引和物理脚本打包两端程序。修改 UE 资产或采集索引时再按上表重建。

## 构建 C++ 物理模块

需要 CMake 3.20+、C++17 和 Windows x64 工具链。首次配置会获取并校验 Lua 5.4.7，也可传入 `-DFETCHCONTENT_SOURCE_DIR_IG_LUA=<解压后的源码目录>`。模块使用与 UE4SS 构建 30afe5ff 匹配的 Lua ABI。原生 Windows 环境下从 IASPal 根目录执行以下命令。

```sh
cmake -S native -B local/physics-win -DCMAKE_BUILD_TYPE=Release
cmake --build local/physics-win --config Release
ctest --test-dir local/physics-win -C Release --output-on-failure
cmake --install local/physics-win --config Release --component physics --prefix .
```

Linux 交叉编译时在配置命令中传入 Windows x64 CMake 工具链，用 Proton 运行生成的 `ig_lua_runner.exe tests/lua/test_native.lua <DLL路径>`。可追加可信的本地 `avatar.lua` 文件以逐帧比较普通骨骼链。Linux 原生构建的 .so 仅用于本机回归。

## 回归和打包

```bash
bash build/test.sh
bash build/bundle.sh
bash build/bundle_windows.sh
bash build/test.sh dist/windows-x64/_internal/runtime/ias_solver.lua
python build/release.py
(cd dist && sha256sum -c SHA256SUMS.txt)
```

建议从两端发行包分别导出同一套带物理的皮肤，对照安装包中的 ias_physics.dll 和 Lua。两个打包脚本均可在命令末尾附加一个 IAS 2.2.1 SDK 源码 ZIP 路径，替换默认的仓库求解器。发布时会校验全部 Lua 与 runtime/ 一致。Windows 跨平台构建脚本使用独立的 Wine 前缀，会下载并校验 Python 安装组件和依赖。原生 Windows 构建见 build/windows.spec 顶部说明。仅运行源码时可使用 `--solver` 指定物理归档。

测试脚本默认运行转换器与采集器的 Python 用例，以及 Lua 衣橱和骨架测试。默认验证仓库求解器的惯性、动态碰撞、衣物曲线、多部件和表情时序。也可显式传入打包后的求解器路径。实际游戏画面、动作接缝和连续换肤仍需单独验证。

## 发行清单

dist/ 中的 Windows 完整版、Linux 完整版、独立 Skill 和 SHA256SUMS.txt 属于候选发行文件。linux-x64/ 与 windows-x64/ 是打包中间目录。首次安装使用转换器导出的皮肤 ZIP。Skill 在打包时从 docs/ 收集手册，使用独立版请解压整个 iaspal-repair.zip。

正式发布前核对[资源清单](../THIRD_PARTY_NOTICES.md)，解压两端发行包，用相同输入执行真实导出，核对安装 ZIP 中的运行时脚本、选项、模型 PAK 摘要和警告。
