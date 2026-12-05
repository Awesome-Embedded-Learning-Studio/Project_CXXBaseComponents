# AEX: Base Library for the AELS in C++

aex 是一组简单的 C++ 基础库。源自于[TAMCPP](https://github.com/Awesome-Embedded-Learning-Studio/Tutorial_AwesomeModernCPP)，也是那边教程的代码所在地。

目前正在WIP，火热建设中！

## 构建

需要 CMake 和支持 C++23 的编译器。测试用 GoogleTest，系统里找不到时由 CMake 拉取。

```bash
cmake -S . -B build -DAEX_BUILD_TESTS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
```

头文件在 `include/` 下。`add_subdirectory` 或安装后 `find_package(aex CONFIG REQUIRED)` 之后，链接 `aex::core` 就能直接写 `#include <aex/...>`。

如果实际引用 `aex::host::AssertionFailed`，你需要在平台应用、BSP（板级支持包）或适配库中提供唯一实现，并保持 `[[noreturn]]` 和 `noexcept`。aex 不提供默认定义，链接 `aex::host` 也不会提供。实际引用却未提供定义时才会链接失败，纯 core 使用无需实现。

## 格式与文档

格式与静态检查的基线是仓根的 `.clang-format` 与 `.clang-tidy`，CI 作业见 `.github/workflows/aels-check.yml`，三个作业分别跑 clang-format、Doxygen 头文件检查与 clang-tidy diff。

公开文档照 [.claude/word-tidy/doc-standard.md](.claude/word-tidy/doc-standard.md) 写。
