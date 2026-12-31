# 构建与测试

下列命令从仓库根目录执行。转换器源码需要 Python 3.12 和 Tk，窗口测试使用桌面显示。Windows 打包使用单独锁定的依赖。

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
| assets/efs/IASPalEFS.pak | 由下方的 EFS 材质构建流程生成，Windows 和 Proton 共用 |
| assets/data/hd2_stock_rigs.json.zlib 和同名元数据 | 按[转换原理](ALGORITHM.md)用对应采集包和 AQ 快照重建。采集前由 tools/stock-rigs/make_targets.py 生成 targets.json |
| runtime/IASPalNative.dll | 使用 UE4SS SDK 构建 Win64 C++ 模块。Windows 版游戏和 Proton 使用同一模块 |

## EFS 脸部 SDF 材质

用 UE 5.1.1 Windows 编辑器创建并烘焙脸部专用材质。生成脚本、HLSL 和默认贴图都在仓库中，从空的 Pal 工程构建即可。Windows 编辑器也可通过独立 Wine 前缀运行。Windows 目标启用 SM5 和 SM6，着色代码内联在材质资源内。

```powershell
python tools/ue/build_efs.py prepare local/efs-cook
$Work = (Resolve-Path local/efs-cook).Path
$Editor = 'C:\UE5.1\Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$Packages = python tools/ue/build_efs.py packages
& $Editor "$Work\Probe\Pal.uproject" -run=pythonscript "-script=$Work\efs.py" -unattended -nop4 -nullrhi -stdout
& $Editor "$Work\Probe\Pal.uproject" -run=cook -cooksinglepackagenorefs -targetplatform=Windows $Packages -unattended -nop4 -nullrhi -stdout
python tools/ue/build_efs.py collect local/efs-cook
```

烘焙后检查日志里的 `/Game/IASPalEFS` 是否有材质编译失败或默认材质回退。运行时通过该包加载 M_Face。该材质使用 UE 的 Default Lit，SDF 调整基础色，遮罩控制平滑法线与原法线的混合。两端转换器随发行包提供同一份预编译资源。

## C++ 游戏运行时

衣橱、姿态补偿、表情和全部物理路径由 C++ 执行。普通点约束链在 `native/solver.cpp` 求解。复杂物理的调度、绑定和约束实现在 `native/game/`，构建直接编译其中已提交的 C++ 源码。

不依赖游戏的原生测试可在 Linux 或 Windows 上运行，需要 CMake 3.22 和 C++17 编译器。首次配置拉取固定版本的 nlohmann/json，也可通过 `-DIASPAL_JSON_SOURCE=<本地源码目录>` 传入 3.12.0。

```bash
cmake -S native/game -B local/native-game -DCMAKE_BUILD_TYPE=Release
cmake --build local/native-game --config Release
ctest --test-dir local/native-game -C Release --output-on-failure
```

游戏 DLL 使用 UE4SS 4.0.0（`30afe5ff`）的 C++ SDK，需与其 Win64 MSVC Shipping ABI 匹配。官方 zDEV ZIP 只有运行文件与调试符号。使用具有授权的 GitHub 帐号检出官方源码和固定的 UEPseudo 子模块后，用 MSVC 或 UE4SS 提供的 clang-cl/xwin 工具链构建。

```bash
cmake -S native/ue4ss -B local/native-ue4ss -G Ninja -DCMAKE_BUILD_TYPE=Game__Shipping__Win64 -DUE4SS_SOURCE_DIR="/path/to/RE-UE4SS"
cmake --build local/native-ue4ss --target IASPalNative
cmake --install local/native-ue4ss --component iaspal-native --prefix .
```

安装目标将 DLL 放到 `runtime/IASPalNative.dll`。两端转换器都会把它作为 `Mods/IASPal/dlls/main.dll` 导出。皮肤描述位于 `Mods/IASPal_<编号>/avatar.json`。

## 回归和打包

```bash
bash build/test.sh
bash build/bundle.sh
bash build/bundle_windows.sh
python build/release.py
(cd dist && sha256sum -c SHA256SUMS.txt)
```

Windows 跨平台构建脚本使用独立 Wine 前缀，会下载并校验 Python 安装组件和依赖。原生 Windows 构建见 `build/windows.spec` 顶部说明。用两端发行程序导出同一套带物理的皮肤，核对 DLL、描述和模型 PAK 的摘要。衣橱 DLL 必须是本次 C++ 构建产物。

CTest 覆盖物理幅度、扫掠碰撞、衣物曲线、父子姿态、多部件以及衣橱交互。实际游戏画面、动作接缝和连续换肤需在游戏里验证。

需要重做 IAS 2.2.1 基线迁移时，从根目录运行以下命令。Lua 参考文件用于历史对照和离线生成。平时直接维护原生内核，使用 CTest 验证。独立参考测试可用 `bash build/test.sh --lua-reference` 运行，需要 LuaJIT。

```bash
python3 tools/native-port/emit.py tests/lua/reference/ias_solver.lua native/game/generated
```

## 发行清单

dist/ 中的 Windows 完整版、Linux 完整版、独立 Skill 和 SHA256SUMS.txt 属于候选发行文件。linux-x64/ 与 windows-x64/ 是打包中间目录。首次安装使用转换器导出的皮肤 ZIP。Skill 在打包时从 docs/ 收集手册，使用独立版请解压整个 iaspal-repair.zip。

正式发布前核对[资源清单](../THIRD_PARTY_NOTICES.md)，解压两端发行包，用相同输入执行真实导出，核对安装 ZIP 中的 DLL、选项、模型 PAK 摘要和警告。
