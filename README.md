CalculatorSuite
一套表达式计算器套件，包含独立核心库与图形界面程序。
模块介绍
Calculator
纯 C++ 控制台程序，实现中缀表达式解析、运算逻辑。
支持四则运算、括号优先级处理，不依赖 Qt，可单独编译运行，也可作为运算核心供其他程序调用。
QtCalculator
基于 Qt6 开发的图形桌面计算器，UI 交互界面，内部调用 Calculator 表达式计算逻辑，实现可视化计算器操作。
开发环境
编译器：MinGW-w64
GUI 框架：Qt6
构建工具：CMake
IDE：CLion
编译说明
项目根目录为 CalculatorSuite，两个子项目各自拥有独立 CMakeLists.txt，可分开编译。
shell
# 示例：编译其中一个模块
cd Calculator
mkdir build && cd build
cmake ..
make
仓库结构
plaintext
CalculatorSuite
├─ Calculator      # 控制台表达式核心
├─ QtCalculator    # Qt图形计算器
├─ .gitignore
└─ README.md
后续计划
扩充表达式支持（小数、负数）
界面优化、增加历史记录功能