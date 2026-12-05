# 新增工程章节 — 详细大纲

> 这5章插入 Part 2（工程层），位于原 Ch11（CMake全套）之后。
> 原 Ch12 起的章节顺序不变，整体往后推5位。

---

## Ch12：Sanitizer 全家桶 — ASan / TSan / UBSan / MSan

**插入位置：** Part 2 开头，紧接 CI 章节之后
**涉及领域：** 调试工具 / 内存安全 / 并发安全

**核心知识点：**

- 四种 Sanitizer 的定位与分工：
  - **ASan**（AddressSanitizer）：堆越界 / use-after-free / 栈溢出
  - **TSan**（ThreadSanitizer）：数据竞争 / 死锁检测
  - **UBSan**（UndefinedBehaviorSanitizer）：有符号溢出 / 空指针 / 对齐违规
  - **MSan**（MemorySanitizer）：未初始化内存读取（仅 Clang）
- 编译选项：`-fsanitize=address,undefined` 等，与 `-g` / `-O1` 配合
- 报告解读：stack trace 怎么看，哪一行是根因
- CMake 集成：`add_compile_options` + `target_link_options`，做一个 `ENABLE_SANITIZERS` 开关
- Sanitizer 之间的互斥关系：ASan 和 TSan 不能同时开
- CI 集成：在 GitHub Actions 中单独跑 Sanitizer 构建

**讲法说明：**
准备 4 段故意写坏的代码，每段对应一种 Sanitizer，完整展示：
编译 → 运行 → 看报告 → 定位根因 → 修复 → 再次验证。
重点是"怎么读报告"，这是很多人卡住的地方。

**本章坑：**
- ❌ ASan 和 Release 优化混用导致报告行号不准（要加 `-g -O1`）
- ❌ TSan 有误报，需要用 suppression 文件过滤
- ❌ MSan 只在 Clang 上可用，GCC 用户容易踩空

**迷你项目：** `sanitizer_lab` — 四个触发示例 + 四份 Sanitizer 报告

---

## Ch13：代码质量工具 — clang-format / clang-tidy / cppcheck

**插入位置：** Sanitizer 章之后
**涉及领域：** 代码质量 / 静态分析 / 工程规范

**核心知识点：**

### clang-format（格式化）
- `.clang-format` 文件配置：BasedOnStyle / IndentWidth / ColumnLimit / PointerAlignment
- 命令行用法：`clang-format -i` 原地修改
- CMake 集成：自定义 `format` target，`cmake --build . --target format`
- Git pre-commit hook：提交前自动格式化
- CI 检查：`clang-format --dry-run --Werror`，格式不对就 fail

### clang-tidy（静态分析）
- `.clang-tidy` 配置：checks 列表（`modernize-*` / `bugprone-*` / `readability-*`）
- `compile_commands.json` 的必要性（clang-tidy 依赖它）
- CMake 集成：`CMAKE_EXPORT_COMPILE_COMMANDS=ON`
- 常用 check 精讲：
  - `modernize-use-auto`：该用 auto 的地方
  - `bugprone-use-after-move`：move 后继续用
  - `readability-magic-numbers`：魔法数字
  - `cppcoreguidelines-*`：C++ Core Guidelines 一键检查
- 自动修复：`clang-tidy --fix`

### cppcheck（补充检查）
- 与 clang-tidy 的定位差异：cppcheck 不依赖编译，适合快速扫
- 常见 cppcheck 发现的问题类型
- CMake 集成方式

**讲法说明：**
先给一段"功能正确但风格混乱、有潜在 bug"的代码，
依次过 clang-format → clang-tidy → cppcheck，展示每个工具发现了什么、怎么修。
最后展示 CI 里三个检查全部加入的完整 workflow。

**本章坑：**
- ❌ clang-tidy 没有 compile_commands.json 时静默失败
- ❌ checks 开得太多，误报刷屏，团队直接关掉（给出合理的最小集推荐）
- ❌ pre-commit hook 在 Windows 上路径问题

**迷你项目：** `lint_clean` — 一段脏代码，三工具扫完后干净输出

---

## Ch14：C++ 包管理 — vcpkg 深讲

**插入位置：** 代码质量工具章之后
**涉及领域：** 包管理 / 依赖管理 / CMake 集成

**核心知识点：**

- vcpkg 的定位：Microsoft 出品，CMake 原生集成，二进制缓存
- 两种模式：
  - **Classic 模式**：全局安装，适合快速试用
  - **Manifest 模式**（推荐）：`vcpkg.json` 声明依赖，可重复构建
- `vcpkg.json` 结构：`name` / `version` / `dependencies` / `features`
- CMake 集成：`CMAKE_TOOLCHAIN_FILE` 指向 vcpkg.cmake
- 版本锁定：`vcpkg-configuration.json` + baseline
- 二进制缓存（Binary Caching）：本地缓存 / GitHub Actions 缓存
- 常用包示例：fmt / nlohmann-json / gtest / spdlog / cli11
- 私有包：overlay ports 机制
- CI 集成：GitHub Actions 中使用 vcpkg cache action

**讲法说明：**
从零开始：初始化 manifest 模式 → 声明依赖 → cmake configure → 自动下载编译 →
项目中直接 `find_package`。然后演示"换个机器也能一键构建"的效果。

**本章坑：**
- ❌ vcpkg baseline 不锁定导致不同时间构建结果不一致
- ❌ Windows 上编译 native 依赖失败（缺 Visual Studio 组件）
- ❌ CI 中没有配 binary cache，每次 CI 重新编译依赖（很慢）
- ❌ vcpkg 和系统已安装的同名库冲突

**迷你项目：** `vcpkg_demo` — 用 vcpkg manifest 模式引入 fmt + nlohmann/json，写 JSON 格式化工具

---

## Ch15：C++ 包管理 — Conan 深讲

**插入位置：** vcpkg 章之后
**涉及领域：** 包管理 / 依赖管理 / 多配置支持

**核心知识点：**

- Conan 的定位：JFrog 出品，更灵活，支持多版本共存，企业级特性更强
- Conan 2.x vs 1.x 的重大变化（重点讲 2.x）
- `conanfile.txt` vs `conanfile.py`：简单依赖 vs 复杂定制
- Profile：定义编译器 / OS / 架构 / build_type 组合
- 基本流程：`conan install` → `cmake preset` → `cmake build`
- CMakeDeps + CMakeToolchain generator：与 CMake 的集成方式
- 依赖版本范围与锁文件：`conan.lock`
- 私有 Artifactory 仓库：企业环境下的 Conan 服务器
- Conan Center Index：官方包仓库，搜索包的方法

**vcpkg vs Conan 横向对比：**

| 对比维度 | vcpkg | Conan |
|---------|-------|-------|
| 上手难度 | 较低 | 较高 |
| CMake 集成 | 原生 | 需要 generator |
| 多版本共存 | 弱 | 强 |
| 私有仓库 | overlay ports | Artifactory |
| 企业使用 | 中等 | 较多 |
| 包数量 | 多 | 多 |
| Windows 友好 | 非常好 | 好 |

**讲法说明：**
用和 vcpkg 章完全相同的需求（fmt + nlohmann/json），用 Conan 实现一遍，
对比两者的工作流差异，最后给出"什么场景选哪个"的建议。

**本章坑：**
- ❌ Conan 1.x 和 2.x 配置文件不兼容（要明确版本）
- ❌ Profile 没配好导致 ABI 不兼容（debug 包混 release）
- ❌ `conan install` 后 CMake 找不到包（generator 路径问题）

**迷你项目：** `conan_demo` — 同样功能用 Conan 实现，README 里有 vcpkg vs Conan 对比表

---

## Ch16：Docker 构建环境隔离

**插入位置：** Conan 章之后
**涉及领域：** 容器化 / 构建重现性 / CI/CD

**核心知识点：**

- 为什么要 Docker 构建：解决"在我机器上能跑"问题
- 写 C++ 构建用的 Dockerfile：
  - 基础镜像选择：`ubuntu:22.04` / `debian:bookworm` / `gcc:12`
  - 安装工具链：gcc / clang / cmake / ninja / git
  - 多阶段构建（multi-stage build）：builder 阶段 + 最终镜像只含二进制
- 构建命令：`docker build` / `docker run --rm -v`
- 挂载源码 vs COPY 源码的取舍
- Docker Compose：定义构建服务，一条命令跑完
- GitHub Actions 中用 Docker 容器跑 CI（`container:` 字段）
- 构建缓存：`--cache-from` / BuildKit cache mount
- 产出物提取：从容器中 `docker cp` 出二进制

**讲法说明：**
从一个"我在 Ubuntu 22.04 编译，你在 Ubuntu 20.04 跑，动态库版本不对"的问题开场，
引出 Docker 的必要性。然后带着写 Dockerfile，走一遍多阶段构建流程，
最终产出一个只有几 MB 的可执行文件镜像。

**本章坑：**
- ❌ 忘记 `--rm` 导致容器堆积
- ❌ 构建缓存失效：COPY 顺序不对，每次都重新安装依赖
- ❌ 多阶段构建没有正确 COPY 动态库依赖，容器内运行失败
- ❌ 宿主机 x86 构建的镜像在 ARM 机器（如 M1 Mac）上跑不了

**迷你项目：** `docker_build` — Dockerfile + docker-compose.yml，容器内构建 sysmon，产出二进制

---

## 更新后的章节总览（Part 2 重排）

```
Part 2：工程层（Ch10 - Ch24）

Ch10  CMake 进阶（静态库/动态库/install/export）
Ch11  CMake 全套工程（CI/CD基础/CTest/CPack）
Ch12  Sanitizer 全家桶（ASan/TSan/UBSan/MSan）  ← 新增
Ch13  代码质量工具（clang-format/clang-tidy/cppcheck）  ← 新增
Ch14  C++ 包管理 — vcpkg  ← 新增
Ch15  C++ 包管理 — Conan  ← 新增
Ch16  Docker 构建环境  ← 新增
Ch17  项目结构设计（分层架构与依赖控制）  ← 原Ch12
Ch18  手写日志系统  ← 原Ch13
Ch19  手写配置系统  ← 原Ch14
Ch20  手写线程池  ← 原Ch15
Ch21  CLI 框架设计  ← 原Ch16
Ch22  测试体系（gtest/mock/覆盖率）  ← 原Ch17
Ch23  模块化与 API 设计  ← 原Ch18
```
