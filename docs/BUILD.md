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

## C++ 游戏运行时

发行版默认导出 C++ 衣橱，负责换肤、姿态、表情和骨骼物理。普通点约束链直接使用 C++ 求解器。复杂配置以 IAS 2.2.1 为基准，骨架采样、固定步进、粒子积分、连续扫掠、链条拟合、多链约束和局部姿态回写的主要循环已接入 C++。内嵌 Lua 仍执行配置绑定、部分衣物与碰撞约束调度和特殊接触响应。外置 Lua 求解器也用于兼容导出和对照测试。

不依赖游戏的原生测试可在 Linux 或 Windows 上运行，需要 CMake 3.22 和 C++17 编译器。首次配置拉取固定版本的 nlohmann/json，也可通过 `-DIASPAL_JSON_SOURCE=<本地源码目录>` 传入 3.12.0。

```bash
cmake -S native/game -B local/native-game -DCMAKE_BUILD_TYPE=Release
cmake --build local/native-game --config Release
ctest --test-dir local/native-game -C Release --output-on-failure
```

游戏 DLL 目标使用 UE4SS 4.0.0（`30afe5ff`）的 C++ SDK，需与其 Win64 MSVC Shipping ABI 匹配。官方 zDEV ZIP 只有运行文件与调试符号。使用具有授权的 GitHub 帐号检出官方源码和固定的 UEPseudo 子模块后，再用 MSVC 或 UE4SS 提供的 clang-cl/xwin 工具链构建。

```bash
cmake -S native/ue4ss -B local/native-ue4ss -G Ninja -DCMAKE_BUILD_TYPE=Game__Shipping__Win64 -DUE4SS_SOURCE_DIR="/path/to/RE-UE4SS"
cmake --build local/native-ue4ss --target IASPalNative
cmake --install local/native-ue4ss --component iaspal-native --prefix .
```

安装目标将 DLL 放到 `runtime/IASPalNative.dll`。转换器默认使用该模块。可指定 `--game-runtime native` 明确要求原生模块，或指定 `--game-runtime lua` 导出兼容包。发行打包需要原生模块，安装方法见导出包内的 `INSTALL.txt`。

## 回归和打包

```bash
bash build/test.sh
bash build/bundle.sh
bash build/bundle_windows.sh
bash build/test.sh dist/windows-x64/_internal/runtime/ias_solver.lua
python build/release.py
(cd dist && sha256sum -c SHA256SUMS.txt)
```

从两端发行包分别导出同一套带物理的皮肤。默认模式使用 `dlls/main.dll` 和 `avatar.json`，复杂物理使用 DLL 内嵌的求解代码。另用 `--game-runtime lua` 验证兼容包，其中的 `Scripts/` 包含外置 Lua 脚本和可选的 `ias_physics.dll`。检查各模式下的模型 PAK 摘要一致，并将 DLL 和脚本与 `runtime/` 的构建产物逐一核对。两个打包脚本允许追加 IAS 2.2.1 SDK 源码 ZIP 路径，用于替换兼容包的求解器。发行校验要求两端程序内的脚本和 DLL 与 `runtime/` 一致。

Windows 跨平台构建脚本使用独立的 Wine 前缀，会下载并校验 Python 安装组件和依赖。原生 Windows 构建见 `build/windows.spec` 顶部说明。也可用转换器的 `--game-runtime lua --solver <源码 ZIP>` 为单次导出指定兼容求解器。

测试脚本默认运行转换器与采集器的 Python 用例，以及 Lua 衣橱和骨架测试。默认验证仓库运行时的物理幅度、动态碰撞、衣物曲线、多部件和表情时序。也可显式传入打包后的求解器路径。实际游戏画面、动作接缝和连续换肤仍需单独验证。

## 发行清单

dist/ 中的 Windows 完整版、Linux 完整版、独立 Skill 和 SHA256SUMS.txt 属于候选发行文件。linux-x64/ 与 windows-x64/ 是打包中间目录。首次安装使用转换器导出的皮肤 ZIP。Skill 在打包时从 docs/ 收集手册，使用独立版请解压整个 iaspal-repair.zip。

正式发布前核对[资源清单](../THIRD_PARTY_NOTICES.md)，解压两端发行包，用相同输入执行真实导出，核对安装 ZIP 中的运行时脚本、选项、模型 PAK 摘要和警告。
