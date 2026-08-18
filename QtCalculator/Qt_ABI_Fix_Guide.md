# QtCalculator ABI 兼容性修复操作手册

> 适用环境:CLion + Qt 6.5.3 (mingw_64) + MinGW 11.2
> 已实测验证:本机 `D:\Qt\6.5.3\mingw_64\bin\windeployqt.exe`、`D:\Qt\Tools\mingw1120_64\bin\g++.exe / gcc.exe / gdb.exe / mingw32-make.exe / libstdc++-6.dll` 均存在。
> 当前病灶已确认:`cmake-build-debug\CMakeCache.txt` 中 `CMAKE_CXX_COMPILER` 指向 `D:/Clion2/CLion 2026.2.0.1/bin/mingw/bin/c++.exe`(CLion 捆绑 MinGW 14),与 Qt 6.5.3 配套的 MinGW 11.2 不兼容,这是 ABI 报错的根源。

---

## 板块 ① 彻底清理 CLion 的 MinGW 工具链配置

### 1.1 打开工具链设置
菜单路径:`File → Settings…(Ctrl+Alt+S)→ Build, Execution, Deployment → Toolchains`
目的:进入 CLion 管理编译工具链的页面。

### 1.2 移除/停用 CLion 捆绑的 MinGW 14.0 工具链
1. 在 Toolchains 列表中,找到 Toolset 指向 `D:\Clion2\CLion 2026.2.0.1\bin\mingw`(或显示为 Bundled MinGW)的工具链。
2. 选中后点击右侧 **减号(–)** 删除;若该项是内置默认项无法删除,则取消勾选停用,或把它的 Toolset 改成指向别处。
3. 点击 OK 保存。
目的:杜绝 CLion 再用捆绑 MinGW 14 编译本项目,从源头消灭两套编译器混用。

### 1.3 添加 Qt 官方配套的 MinGW 11.2 工具链
1. 仍在 Toolchains 页面,点击 **加号(+)** → 选择 **MinGW**。
2. "Toolset" 右侧点 `…`,选择目录 `D:\Qt\Tools\mingw1120_64`。
3. CLion 会自动检测出 gcc / g++ / gdb / mingw32-make(均已验证存在)。
4. 名称建议改为 `MinGW 11.2 (Qt)`,点击 OK。
目的:让项目统一使用与 Qt 6.5.3 二进制 ABI 兼容的编译器(同一套 MinGW 11.2)。

### 1.4 把 CMake 的 Profile 切换到新工具链(关键一步,很多人漏掉)
菜单路径:`File → Settings… → Build, Execution, Deployment → CMake`
1. 在 CMake Profiles 列表中逐个选中 Debug、Release 等 profile。
2. 每个 profile 的 **Toolchain** 下拉框改为 `MinGW 11.2 (Qt)`。
3. 点击 OK 保存。
目的:CMake 实际调用哪个编译器由 profile 决定,只改 Toolchains 不生效,必须在这里同步切换。

### 1.5 验证 CMake 确实使用 MinGW 11.2
1. 菜单 `Build → Reload CMake Project` 重新加载。
2. 打开 `D:\CppProjects\QtCalculator\cmake-build-debug\CMakeCache.txt`,确认:
   - `CMAKE_CXX_COMPILER:FILEPATH=D:/Qt/Tools/mingw1120_64/bin/c++.exe`
   - `CMAKE_C_COMPILER:FILEPATH=D:/Qt/Tools/mingw1120_64/bin/gcc.exe`
   - `CMAKE_GENERATOR:INTERNAL=Ninja`(Ninja 无碍,关键是编译器)
3. 也可在 CLion 的 CMake 工具窗口查看 "C++ Compiler" 字段。
目的:用文件证据确认编译链已切换,而不是凭感觉。

### 验证设置项清单(逐项打勾)
- [ ] Toolchains 中不存在可用且指向 `D:\Clion2\...\bin\mingw` 的工具链
- [ ] Toolchains 新增工具链 Toolset = `D:\Qt\Tools\mingw1120_64`
- [ ] CMake profile(Debug / Release)的 Toolchain = MinGW 11.2 (Qt)
- [ ] CMakeCache.txt 中 `CMAKE_CXX_COMPILER` 指向 `D:/Qt/Tools/mingw1120_64/bin/c++.exe`
- [ ] CMakeCache.txt 的 `CMAKE_PREFIX_PATH` 包含 `D:/Qt/6.5.3/mingw_64`(CMakeLists.txt 中已写)

---

## 板块 ② 彻底清除项目中的所有旧编译产物

### 2.1 删除旧构建目录(核心)
在 PowerShell(Windows 终端或 CLion 内置 Terminal)执行:
```powershell
Remove-Item -Recurse -Force "D:\CppProjects\QtCalculator\cmake-build-debug"
Remove-Item -Recurse -Force "D:\CppProjects\QtCalculator\cmake-build-release"
```
(Release 目录不存在会报错,属正常,忽略即可。)
目的:清掉两套编译器混编产生的 `.o / .obj / .a` 目标文件和旧 CMakeCache.txt,这是 ABI 混乱的物理根源。

### 2.2 让 CLion 丢弃内存中的旧 CMake 状态
菜单路径:`File → Invalidate Caches / Restart… → Invalidate and Restart`
目的:重启后 CLion 按新工具链重新生成一切缓存,不残留旧配置。

### 2.3 重新加载 CMake 项目
重启完成后:菜单 `Build → Reload CMake Project`,或在 CMake 工具窗口点刷新图标。
目的:用 MinGW 11.2 从零生成 CMake 缓存。

### 2.4 彻底 Clean + Rebuild(从零编译)
1. 菜单 `Build → Clean`(先清一次)。
2. 菜单 `Build → Rebuild Project`(全量重编)。
注意:必须在「删除目录 + 切换工具链」之后执行,否则只是同一套旧缓存的 Rebuild,没有意义。
目的:确保没有任何一个目标文件来自旧编译器。

### 2.5 关于命令行额外清理(可选)
删除构建目录已是最彻底清理,命令行无需额外操作。若想更保险,可删 `D:\CppProjects\QtCalculator\.idea\workspace.xml`(CLion 会重建,但会丢失窗口布局等设置,一般没必要)。
**备选**:若 Reload 后 CMakeCache.txt 里编译器仍指向旧路径,说明工具链没切成功,回到板块①的 1.4 步重新检查。

---

## 板块 ③ 配置运行/调试环境,解决运行时 dll 加载问题

### 3.1 打开运行配置
菜单路径:`Run → Edit Configurations…` → 左侧选中 `QtCalculator`。

### 3.2 设置环境变量 PATH(核心)
1. 在 "Environment variables" 行点击浏览按钮(小文件夹图标)。
2. 新增一行:
   - Name:`PATH`
   - Value:`D:\Qt\6.5.3\mingw_64\bin;D:\Qt\Tools\mingw1120_64\bin;$PATH$`
3. 点 OK 保存。
要点说明:
- `$PATH$` 是 CLion 专用占位符 = 保留系统原有 PATH,必须写,否则会覆盖系统 PATH。
- **顺序有讲究**:Qt bin 在前(保证加载 Qt 6.5.3 的 Qt6Core.dll),MinGW 11.2 bin 在后(保证 libstdc++-6.dll / libgcc_s_seh-1.dll / libwinpthread-1.dll 是 11.2 版本,与编译工具链 ABI 一致)。
目的:程序运行时 Windows 按 PATH 顺序查找 dll,加载到的 dll 版本与编译时完全一致,从源头消除「无法定位程序输入点 _ZSt21__glibcxx_assert_fail」类报错。

### 3.3 其他环境变量(默认不需要)
- `QT_PLUGIN_PATH` / `QT_QPA_PLATFORM_PLUGIN_PATH`:Qt6 的 Qt6Core.dll 会自动按自身位置向上找 `..\plugins`,只要 PATH 里有 Qt bin 就能找到插件,无需设置。
- 仅当报 "could not find or load the Qt platform plugin windows" 时,再补设:
  - Name:`QT_PLUGIN_PATH` Value:`D:\Qt\6.5.3\mingw_64\plugins`
目的:平时保持配置最小化;仅在插件加载失败时作为兜底方案。

### 3.4 验证配置生效
1. 运行前:`Run → Edit Configurations…` 确认 Environment variables 中显示
   `PATH=D:\Qt\6.5.3\mingw_64\bin;D:\Qt\Tools\mingw1120_64\bin;$PATH$`。
2. 点运行,无任何 dll 弹窗即成功。
3. (可选)运行期间在 PowerShell 执行 `Get-Process QtCalculator | ForEach-Object { $_.Path }` 确认进程路径。

---

## 板块 ④ 构建与启动验证

### 4.1 CMakeLists.txt 关键配置确认
`D:\CppProjects\QtCalculator\CMakeLists.txt` 已检查,以下项全部正确,无需改动:
- `set(CMAKE_PREFIX_PATH "D:/Qt/6.5.3/mingw_64")` — 指定 Qt 位置 ✓
- `set(CMAKE_AUTOMOC ON)` — Qt 元对象(moc)自动处理 ✓
- `find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)` ✓
- `target_link_libraries(QtCalculator PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)` ✓

### 4.2 若 CMake 找不到 Qt6(备选方案)
当前不会发生(已验证 `D:\Qt\6.5.3\mingw_64\lib\cmake\Qt6\Qt6Config.cmake` 存在)。万一以后路径变化,二选一:
- 方式一(改 CMakeLists.txt):把 `set(CMAKE_PREFIX_PATH ...)` 改成新 Qt 路径。
- 方式二(不改代码):`File → Settings → Build, Execution, Deployment → CMake` → 在 profile 的 "CMake options" 里加 `-DCMAKE_PREFIX_PATH=D:/Qt/6.5.3/mingw_64`。
判断标准:Reload 后 CMake 工具窗口出现 `Found Qt6 ... version 6.5.3`。

### 4.3 点击运行按钮验证
1. 右上角确认运行配置为 `QtCalculator`。
2. 点绿色运行按钮(或 Shift+F10)。
3. 预期:计算器窗口正常弹出,无任何 dll 弹窗。
4. 若仍报错,进入 4.4。

### 4.4 仍报错时的 3 个排查方向
1. **编译器还是旧的**:看 `cmake-build-debug\CMakeCache.txt` 的 `CMAKE_CXX_COMPILER`。若仍指向 `D:/Clion2/.../bin/mingw/...`,说明板块①未生效,重新执行 1.3/1.4 后删目录重载。
2. **系统 PATH 残留旧 Qt / 旧 MinGW**:`设置 → 系统 → 关于 → 高级系统设置 → 环境变量`,检查系统 PATH 是否残留其他 Qt 版本 bin 或 CLion 捆绑 mingw 的 bin,有则删除。注意 3.2 中 `$PATH$` 会保留系统 PATH,所以系统里的旧项仍可能被加载。
3. **exe 同目录残留旧 dll**:检查 `cmake-build-debug\` 里 exe 旁边是否有旧 `libstdc++-6.dll`、`Qt6Core.dll` 等(Windows 加载 dll 优先级:exe 目录 > 系统目录 > PATH,残留旧 dll 会覆盖 PATH 设置,这也是之前"手动复制陷入死循环"的原因)。如有,**删除它们**(是删除、不是复制,符合你的约束)。

---

## 板块 ⑤ 发布独立 exe 的 windeployqt 操作流程

### 5.1 工具完整路径
`D:\Qt\6.5.3\mingw_64\bin\windeployqt.exe`(已验证存在)

### 5.2 完整操作流程
第一步:构建 Release 版
1. 右上角构建配置下拉框从 Debug 改为 Release;若没有 Release profile:
   `File → Settings → Build, Execution, Deployment → CMake` → 点 `+` 新建,Name 填 `Release`,Build type 选 `Release`,Toolchain 选 `MinGW 11.2 (Qt)`。
2. 菜单 `Build → Rebuild Project`,确认生成 `cmake-build-release\QtCalculator.exe`。

第二步:在 PowerShell 中执行(可整段复制):
```powershell
# 1. 进入项目根目录
Set-Location "D:\CppProjects\QtCalculator"

# 2. windeployqt 自动部署(--compiler-runtime 自动带上 libstdc++-6.dll 等 MinGW 运行库,符合"禁止手动复制 dll")
& "D:\Qt\6.5.3\mingw_64\bin\windeployqt.exe" --release --compiler-runtime --no-translations "D:\CppProjects\QtCalculator\cmake-build-release\QtCalculator.exe"
```
参数说明:
- `--release`:对应 Release 构建,不要对 Debug 版使用。
- `--compiler-runtime`:**关键参数**,自动复制 libstdc++-6.dll / libgcc_s_seh-1.dll / libwinpthread-1.dll 到 exe 目录。
- `--no-translations`:跳过翻译文件减小体积,不需要可去掉。

第三步:打包分发
```powershell
Compress-Archive -Path "D:\CppProjects\QtCalculator\cmake-build-release\*" -DestinationPath "D:\CppProjects\QtCalculator\QtCalculator-Release.zip" -Force
```
把 zip 发给别人,解压后双击 `QtCalculator.exe` 即可运行,对方无需安装 Qt。

### 5.3 执行后生成的目录结构说明
```
cmake-build-release\
├── QtCalculator.exe          ← 主程序
├── Qt6Core.dll               ← Qt 核心库
├── Qt6Gui.dll
├── Qt6Widgets.dll
├── libstdc++-6.dll           ← MinGW 11.2 运行库(--compiler-runtime 自动带入)
├── libgcc_s_seh-1.dll
├── libwinpthread-1.dll
├── platforms\
│   └── qwindows.dll          ← Windows 平台插件(必须与 exe 同级)
├── platforminputcontexts\
├── imageformats\
├── styles\
└── ... (其他 Qt 插件目录)
```

### 5.4 注意事项与备选
- 若双击报 "Qt6Core.dll 缺失":多半是只拷贝了 exe 而没有拷贝整个目录,请分发整个 `cmake-build-release` 目录。
- 若报平台插件错误:确认 `platforms\qwindows.dll` 在 exe 同级的 `platforms\` 子目录中。
- windeployqt 输出的部分警告(如 "Cannot find ...")一般可忽略,以 exe 能双击运行为准。
- **可选进阶(开发阶段自动部署)**:把 windeployqt 集成进 CMake,构建后自动部署,连环境变量都可以不设。在 CMakeLists.txt 末尾追加:
  ```cmake
  add_custom_command(TARGET QtCalculator POST_BUILD
      COMMAND "D:/Qt/6.5.3/mingw_64/bin/windeployqt.exe" --release "$<TARGET_FILE:QtCalculator>"
      COMMENT "Deploying Qt runtime dependencies...")
  ```
  注意:Debug 构建时 windeployqt 会报模式不匹配警告,可接受;想严格区分需用 `if(CMAKE_BUILD_TYPE)` 分支。此步骤非必须,仅为进阶方案。
