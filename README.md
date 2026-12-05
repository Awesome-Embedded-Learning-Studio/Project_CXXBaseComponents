# aex

AELS 组织通用的 C++ 基础库：一组只有头文件的组件，给组织内各项目共用。它提供两类东西，一类是嵌入式和资源受限环境也能编译的运行时检查与编译期能力探测，另一类是 `expected`、`scope_guard`、`span`、`singleton` 这类日常工具。

写给在 AELS 项目里写 C++ 的开发者。你需要一个支持 C++23 的编译器和 CMake；测试用 GoogleTest，系统里找不到时由 CMake 自动拉取。

## 构建

```bash
cmake -S . -B build -DAEX_BUILD_TESTS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## 接入你的项目

两种方式任选。把本仓作为子目录加进你的构建，或者先安装再用 `find_package` 找到它：

```bash
cmake --install build --prefix <prefix>
```

```cmake
find_package(aex CONFIG REQUIRED)
target_link_libraries(<your-target> PRIVATE aex::core)
```

安装后的头文件在 `<prefix>/include/aex/` 下。

### 选哪个目标

本仓导出三个目标，各自对应一组头文件，彼此不兼容，不要同时链接到同一个目标上。

`aex::core` 是当前主线。它只含与平台无关的头文件，能在 `-fno-exceptions -fno-rtti` 下编译，也能在 `-ffreestanding` 下逐头编译。它包含编译器和架构探测、源码位置，以及运行时条件检查。链接它之后就能写 `#include <aex/runtimes/...>` 和 `#include <aex/debug/...>`。

`aex::host` 在 `aex::core` 之上补充一层由使用方实现的绑定。如果你引用了 `aex::host::AssertionFailed`，你要在自己的平台应用、BSP（板级支持包）或适配库里给出唯一实现，并保持 `[[noreturn]]` 和 `noexcept`。本仓不提供默认定义，链接 `aex::host` 也不会提供。只有实际引用却没有定义时才会链接失败，纯 `aex::core` 使用不需要实现。

`aex::patterns` 是冻结的旧版工具头，覆盖 `expected`、`scope_guard`、`span`、`singleton`、`factory`、`lockfree` 等组件。它的接口与 `aex::core` 不兼容，两组头文件之间没有依赖。它只给已经在用这批头文件的项目过渡用，新代码请用 `aex::core`。链接它之后 `#include <aex/expected/expected.hpp>` 这类路径不需要改。

`aex::aex` 是兼容用的总目标，等价于同时链接 `aex::core` 和 `aex::patterns`。

## 文档

头文件里的 Doxygen 注释是 API 的参考，CI 会检查注释格式。本仓不写教程，讲解性的内容归 AELS 的教学仓。

## 贡献与维护

格式与静态检查的基线是仓根的 `.clang-format` 与 `.clang-tidy`，CI 作业在 `.github/workflows/aels-check.yml`，分别跑 clang-format、Doxygen 头文件检查与 clang-tidy diff。公开文档的写法见 [.claude/word-tidy/doc-standard.md](.claude/word-tidy/doc-standard.md)。

## License

MIT，见 [LICENSE](LICENSE)。
