# 现代 C++ 工程实践教程 — 完整大纲（详细版）

> 每章格式：章节名 → 涉及领域 → 核心知识点列表 → 讲法说明 → 本章坑 → 与大项目 sysmon 的衔接

---

## Part 0：启程 — 工程思维建立

---

### Ch00：为什么你的 C++ 需要重新学

**涉及领域：** 学习方法论 / C++ 发展史

**核心知识点：**
- C++98 → C++11 → C++17 → C++20 的核心转变是什么
- "能运行"和"工程化"的差距在哪里
- 本教程的学习路径图（给读者建立整体地图）
- 什么是"现代 C++ 思维"：资源所有权 / 零开销抽象 / 表达意图

**讲法说明：**
用一个对比案例开场：同一个"读文件并解析"的需求，C++98 写法 vs C++17 写法，直接展示代码，不解释细节（留悬念），让读者感受到差距。然后给出整门课的地图。

**本章坑：**
- 无实际坑（认知章），但引出"UB 是最大的敌人"这个主题预告

**sysmon 衔接：** 介绍 sysmon 项目的最终形态（截图/演示），告诉读者"这门课结束时你能独立写出这个"

---

### Ch01：开发环境搭建

**涉及领域：** 工具链 / Linux / Windows / 编译器

**核心知识点：**
- Linux 环境：GCC 12+、Clang 15+、CMake 3.25+、GDB、Valgrind、VSCode / CLion 配置
- Windows 环境：WSL2（推荐路径）、MSYS2 / MinGW（备用）、MSVC 工具链简介
- 编译器三大家差异：GCC / Clang / MSVC 诊断信息风格、扩展差异
- compile_commands.json 是什么，为什么重要
- AddressSanitizer / UBSanitizer 开启方式（埋伏笔，后续章节用到）
- `.clang-format` / `.clang-tidy` 基础配置

**讲法说明：**
纯操作章，跟着敲命令。重点是讲清楚"为什么这样配"而不是"照抄就行"。每个工具给一句话定位："Valgrind 是内存问题的照妖镜"，"ASan 是编译进去的 Valgrind，速度更快"。

**本章坑：**
- ❌ WSL2 与宿主机路径互通问题（文件权限）
- ❌ CLion 找不到 CMake toolchain（配置路径问题）
- ❌ 不同 GCC 版本 C++17 支持差异

**sysmon 衔接：** 创建 sysmon 的 GitHub 仓库，建好基本目录，推第一个 commit

---

### Ch02：CMake 基础 — 从 Hello World 到多目标项目

**涉及领域：** 构建系统 / 工程结构

**核心知识点：**
- 为什么不用 Makefile：CMake 的 target-based 思维模型
- `add_executable` / `add_library` / `target_link_libraries`
- PUBLIC / PRIVATE / INTERFACE 的语义（这是 CMake 最核心的概念）
- `target_include_directories` vs 全局 `include_directories`（坑）
- 变量 vs 目标属性：为什么属性优先
- 多目录项目结构：`add_subdirectory` 组织方式
- CMakePresets.json 简介

**讲法说明：**
从一个错误的 CMakeLists.txt 开始：用全局 include 和 link，然后在多目标场景下出错，引出 target-based 模型的必要性。"先踩坑，再修路"。

**本章坑：**
- ❌ `include_directories` 污染全局命名空间
- ❌ `target_link_libraries` 顺序导致链接失败（静态库的链接顺序问题）
- ❌ Debug / Release 未区分导致性能误判

**sysmon 衔接：** 建立 sysmon 的 CMake 骨架（core 库 + main 可执行文件 + 测试目标）

---

## Part 1：语言层 — Modern C++ 系统导读

---

### Ch03：值类型与所有权 — move semantics 彻底讲清楚

**涉及领域：** C++ 语言核心 / 内存模型 / 性能

**核心知识点：**
- 左值 / 右值 / 将亡值（xvalue）的本质区别
- 拷贝 vs 移动：移动是"转移所有权"而不是"快速拷贝"
- `std::move` 的本质：它不移动任何东西，只是 cast
- 移动构造函数 / 移动赋值运算符的写法与 noexcept
- 完美转发：`std::forward` 与 forwarding reference（`T&&`）
- 五法则（Rule of Five）和零法则（Rule of Zero）
- 返回值优化（RVO / NRVO）：什么时候靠编译器，什么时候要手动 move

**讲法说明：**
用"搬家"类比：拷贝是复印文件，移动是把原件搬走（原件作废）。代码示例从 `std::string` 和 `std::vector` 入手，肉眼可见的性能差异。然后手写一个 `Buffer` 类演示五法则。

**本章坑：**
- ❌ `move` 后继续使用原对象（use-after-move）
- ❌ 忘记 noexcept 导致 vector 扩容时退化为拷贝
- ❌ forwarding reference 与 rvalue reference 混淆

**sysmon 衔接：** sysmon 的数据结构（采样数据包）使用 move 而非 copy 传递

---

### Ch04：RAII — C++ 最重要的惯用法

**涉及领域：** 资源管理 / 异常安全 / 设计模式

**核心知识点：**
- RAII 的本质：将资源生命周期绑定到对象生命周期
- 三类资源：内存 / 文件句柄 / 锁
- 手写 RAII 包装器：`FileHandle`, `MutexGuard`
- `std::lock_guard` / `std::unique_lock` / `std::scoped_lock` 的选择
- RAII vs 手动管理的对比（异常路径下的泄漏）
- 析构函数不能抛异常：为什么，怎么处理

**讲法说明：**
从一段有 bug 的 C 风格代码入手（手动 malloc/free，中间有 early return 导致泄漏），然后用 RAII 改写，对比代码量和安全性。

**本章坑：**
- ❌ 析构函数中抛异常导致 `std::terminate`
- ❌ `unique_lock` 锁定后忘记 unlock（误以为会自动处理）
- ❌ 跨线程传递 RAII 对象时所有权混乱

**sysmon 衔接：** sysmon 的文件读取（/proc 文件）封装为 RAII FileReader

---

### Ch05：智能指针 — 所有权的显式表达

**涉及领域：** 内存管理 / 设计哲学 / 性能

**核心知识点：**
- 为什么裸指针是问题：所有权语义不明确
- `unique_ptr`：独占所有权，零开销，transfer via move
- `shared_ptr`：共享所有权，引用计数，线程安全性边界
- `weak_ptr`：打破循环引用，observer 场景
- `make_unique` / `make_shared` vs 直接 new 的差异
- `enable_shared_from_this` 的使用场景
- 工厂函数模式与智能指针配合

**讲法说明：**
用"书的借阅"类比：unique_ptr 是私有书（只能转让），shared_ptr 是图书馆藏书（多人借阅），weak_ptr 是书的目录条目（书没了目录也该失效）。然后演示循环引用导致内存泄漏，用 Valgrind 检测，用 weak_ptr 修复。

**本章坑：**
- ❌ `shared_ptr` 循环引用导致永久泄漏（重点演示）
- ❌ 从裸指针多次构造 `shared_ptr`（双重释放）
- ❌ `shared_ptr` 的引用计数不是对象内部状态的保护

**sysmon 衔接：** sysmon 模块管理器使用 `unique_ptr` 持有各子模块

---

### Ch06：泛型编程实战 — template / concepts / type_traits

**涉及领域：** 元编程 / 类型系统 / 抽象设计

**核心知识点：**
- 函数模板 / 类模板基础（工程用法，不是算法竞赛）
- 模板特化与偏特化
- `if constexpr`：编译期分支
- `type_traits`：`std::is_same`, `std::enable_if`, `std::decay`, `std::conditional`
- C++20 Concepts：`requires` 子句，自定义 concept，`auto` 参数简写
- SFINAE vs Concepts 的对比（为什么 Concepts 更好）
- 实际工程用法：序列化框架 / 类型安全的容器包装

**讲法说明：**
从工程需求驱动：写一个"打印任意类型"的函数，先用重载，再用模板，再用 concepts 约束。每一步解决前一步的问题，让读者感受到演进。

**本章坑：**
- ❌ 模板实例化错误信息难以阅读（给出阅读技巧）
- ❌ 头文件与实现文件分离导致链接错误
- ❌ concepts 约束不够精确产生意外匹配

**sysmon 衔接：** sysmon 的数据格式化模块使用模板支持多种输出类型

---

### Ch07：标准库精讲 — 你真正需要的那些

**涉及领域：** 标准库 / 实用工具 / 跨平台

**核心知识点：**
- `std::filesystem`：路径操作、目录遍历、文件状态（跨平台坑重点讲）
- `std::chrono`：时间点、时间段、steady_clock vs system_clock
- `std::format`（C++20）：格式化字符串，替代 printf 和 stringstream
- `std::string_view`：零拷贝字符串引用，生命周期陷阱
- `std::optional`：值可能不存在的正确表达
- `std::variant` + `std::visit`：类型安全的联合体
- `std::span`：非拥有的连续内存视图

**讲法说明：**
每个工具用"之前怎么做 → 现在怎么做 → 为什么更好"三段式。filesystem 重点讲路径拼接的跨平台坑（Windows 的反斜杠问题）。

**本章坑：**
- ❌ `string_view` 指向临时字符串（悬垂引用）
- ❌ `filesystem::path` 在 Windows 上的 UTF-16 编码问题
- ❌ `system_clock` 用于计时（时钟可能回拨）

**sysmon 衔接：** sysmon 的配置文件路径管理、时间戳生成全部使用标准库

---

### Ch08：并发基础 — thread / mutex / atomic / future

**涉及领域：** 多线程 / 并发模型 / 同步原语

**核心知识点：**
- `std::thread` vs `std::jthread`（C++20，自动 join）
- 数据竞争（data race）是 UB：为什么不是"随机结果"而是"未定义"
- `std::mutex` / `std::recursive_mutex` / `std::shared_mutex`
- `std::atomic`：原子操作，内存顺序（memory order）基础
- `std::future` / `std::promise` / `std::async` 的使用与陷阱
- `std::condition_variable`：生产者-消费者模式
- ThreadSanitizer（TSan）：检测数据竞争的工具

**讲法说明：**
从一个有 data race 的计数器开始，先让它跑出错误结果，用 TSan 检测，然后用 mutex 修复，再用 atomic 优化。让读者亲眼看到"并发 bug 是怎么出现又怎么消失的"。

**本章坑：**
- ❌ `std::async` 的 future 析构时阻塞（默认 deferred 策略）
- ❌ 死锁：两个线程各持一锁互相等待（用 GDB 分析死锁）
- ❌ 虚假唤醒：`condition_variable` 不用 while 检查条件

**sysmon 衔接：** sysmon 的采样线程与主线程之间的数据传递

---

### Ch09：语言级地雷 — UB / 生命周期 / 静态初始化

**涉及领域：** C++ 语言规范 / 调试 / 安全

**核心知识点：**
- 什么是未定义行为（UB）：编译器的假设与优化的关系
- 常见 UB 清单：越界访问、有符号整数溢出、空指针解引用、use-after-free
- 悬垂引用（dangling reference）：返回局部变量的引用
- 对象生命周期：构造顺序、析构顺序、成员初始化顺序
- 静态初始化顺序问题（Static Initialization Order Fiasco）
- UBSanitizer 和 AddressSanitizer 实战
- `[[nodiscard]]` / `[[deprecated]]` / `[[likely]]` 属性

**讲法说明：**
用一系列"看起来正确但会崩"的短代码，配 Sanitizer 输出，逐一分析。不是背诵清单，是培养"看到这种写法就要警惕"的直觉。

**本章坑：**（本章全是坑，系统梳理）
- ❌ 函数返回局部变量的引用（典型悬垂引用）
- ❌ 跨翻译单元的全局变量初始化顺序未定义
- ❌ 有符号整数溢出导致循环优化消失

**sysmon 衔接：** 用 ASan 跑一遍 sysmon 当前代码，修复潜在问题

---

### Ch10：CMake 进阶 — 静态库 / 动态库 / install / export

**涉及领域：** 构建系统 / 库设计 / 包管理

**核心知识点：**
- 静态库（`.a` / `.lib`）vs 动态库（`.so` / `.dll`）的本质差别
- CMake 构建动态库：`SHARED` 库，符号导出（`__declspec(dllexport)` / visibility）
- `install()` 规则：把库安装到系统或自定义前缀
- `export()` + `*Config.cmake`：让别人 `find_package` 找到你的库
- `find_package` 的两种模式：Module mode vs Config mode
- `FetchContent`：在构建时自动拉取依赖
- CMake 版本兼容性策略

**讲法说明：**
手动把 sysmon 的 core 库拆出来，走一遍完整的"build → install → 另一个项目 find_package 使用"流程。让读者感受到"可被复用的库"是怎么诞生的。

**本章坑：**
- ❌ 动态库在 Linux 上 rpath 没设置，运行时找不到 .so
- ❌ Windows 上 DLL 符号未导出，链接成功但运行崩溃
- ❌ Config.cmake 生成路径错误导致 find_package 失败

**sysmon 衔接：** sysmon 的 core 库拆分并配置 install/export

---

## Part 2：工程层 — 构建可维护系统

---

### Ch11：CMake 全套工程 — CI/CD / CTest / CPack

**涉及领域：** 构建系统 / 自动化 / 持续集成

**核心知识点：**
- CTest：CMake 内置测试框架，`add_test()` 集成 gtest
- CPack：打包成 .deb / .tar.gz / NSIS installer
- GitHub Actions 配置：Linux + Windows 矩阵构建
- CMakePresets.json：统一开发者本地和 CI 的构建配置
- ccache：加速重复编译
- `cmake --build` / `cmake --install` / `ctest` 命令行使用

**讲法说明：**
带着读者写一个完整的 `.github/workflows/ci.yml`，矩阵化 Linux GCC / Linux Clang / Windows MSVC 三种构建，跑测试，产出 artifact。

**本章坑：**
- ❌ CI 环境 CMake 版本太旧不支持 Presets
- ❌ Windows CI 上路径含空格导致构建失败
- ❌ CPack 打包时 install 规则没配完整

**sysmon 衔接：** sysmon 接入 GitHub Actions CI，每次 push 自动构建+测试

---

### Ch12：项目结构设计 — 分层架构与依赖控制

**涉及领域：** 软件架构 / 模块设计 / 依赖管理

**核心知识点：**
- 为什么"平铺"的项目难以维护：依赖爆炸
- 分层原则：`core`（无依赖）→ `platform`（OS 相关）→ `module`（功能）→ `app`（入口）
- 接口 vs 实现分离：只依赖接口，不依赖实现
- Pimpl 惯用法：隐藏实现细节，稳定 ABI
- 依赖倒置原则（DIP）在 C++ 中的具体写法
- 头文件设计：public API 头 vs 内部头

**讲法说明：**
从 sysmon 当前的"全部堆在一起"的结构出发，演示当新增功能时的痛点，然后逐步重构成分层结构。重构不是一步到位，而是展示过程。

**本章坑：**
- ❌ 循环依赖（A 依赖 B，B 依赖 A）导致构建失败
- ❌ 头文件暴露了不该暴露的内部类型

**sysmon 衔接：** 重构 sysmon 目录为 core/platform/module/app 四层

---

### Ch13：手写日志系统

**涉及领域：** 系统编程 / 多线程 / RAII / 性能

**核心知识点：**
- 日志系统需求分析：level / sink / 格式化 / 线程安全
- 同步日志实现：mutex 保护，简单但性能有瓶颈
- 异步日志：生产者-消费者队列，后台线程写文件
- Sink 抽象：控制台 sink / 文件 sink / 多 sink 路由
- 日志格式化：`std::format` 实现 pattern 格式
- 程序退出时的日志刷新问题（atexit 的陷阱）

**讲法说明：**
从最简单的 `printf` 包装开始，每一步提出新需求（要线程安全 → 要异步 → 要多输出），代码随需求演进。对比 spdlog 的设计，说明为什么它这样设计。

**本章坑：**
- ❌ 异步日志：程序崩溃时队列中的日志丢失
- ❌ 日志对象在 main 结束后被析构，但其他静态对象还在用它
- ❌ 格式化日志字符串的性能热点（用 perf/gprof 定位）

**sysmon 衔接：** sysmon 集成自研日志模块，替换所有 printf

---

### Ch14：手写配置系统

**涉及领域：** 文件 IO / 并发 / 热更新 / JSON

**核心知识点：**
- 配置需求：加载 / 访问 / 验证 / 热更新
- 手写 JSON 解析器（简化版）：递归下降解析
- 或引入 nlohmann/json（工程项目场景），讲清楚它的设计理念
- 配置访问的类型安全：模板 `get<T>(key)` 的实现
- 热更新：`inotify`（Linux）监听文件变化
- 并发安全：`shared_mutex` 实现读多写少的配置访问

**讲法说明：**
先手写简化 JSON 解析器（理解原理），再引入 nlohmann/json 处理真实需求，说明"工程中何时自己写，何时用库"的判断依据。

**本章坑：**
- ❌ 热更新时主线程读配置，更新线程写配置 → data race
- ❌ inotify 在文件被替换（而非修改）时触发方式不同
- ❌ JSON 整数溢出（nlohmann 的 number_integer_t 范围）

**sysmon 衔接：** sysmon 加载配置文件，支持采样间隔、日志级别等配置热更新

---

### Ch15：手写线程池

**涉及领域：** 并发 / 任务调度 / 同步原语

**核心知识点：**
- 线程池设计：固定线程数 / 任务队列 / 工作线程
- `std::packaged_task` + `std::future`：任务提交与结果获取
- 优雅退出：停止标志位 + condition_variable 通知
- 任务优先级（可选进阶）：priority_queue 实现
- 线程池 vs `std::async`：为什么要自己造

**讲法说明：**
从最朴素的实现（全局锁 + 队列）开始，跑压力测试，找性能瓶颈，逐步优化。强调"先让它正确，再让它快"。

**本章坑：**
- ❌ 线程池析构时工作线程还在跑（未正确等待退出）
- ❌ 任务中抛异常未捕获导致 `std::terminate`
- ❌ 死锁：任务提交时持锁，任务执行又要拿锁

**sysmon 衔接：** sysmon 的多路采集任务用线程池并行执行

---

### Ch16：CLI 框架设计

**涉及领域：** 工具开发 / 接口设计 / 字符串处理

**核心知识点：**
- 参数解析器需求：位置参数 / 选项 / 子命令
- 手写解析器：`argc/argv` 处理，选项注册，类型转换
- 引入 CLI11（工程场景），讲其设计模式：链式 API
- 子命令设计（git 风格）：`sysmon cpu`、`sysmon mem --watch`
- 帮助信息自动生成
- 错误处理：非法参数的友好提示

**讲法说明：**
先手写一个最简单的参数解析（理解本质），再引入 CLI11 展示工程做法。重点是子命令的架构设计，如何让代码结构和命令结构对应。

**本章坑：**
- ❌ 参数解析不处理 `--` 分隔符
- ❌ 子命令未注册时无错误提示

**sysmon 衔接：** sysmon 加入完整 CLI 接口

---

### Ch17：测试体系 — gtest / mock / CTest 集成

**涉及领域：** 工程质量 / 测试设计 / 自动化

**核心知识点：**
- 单元测试理念：测什么，不测什么
- gtest 基础：`TEST` / `TEST_F` / `ASSERT` vs `EXPECT`
- 参数化测试：`INSTANTIATE_TEST_SUITE_P`
- Mock：用 gMock 隔离外部依赖（文件系统 / 网络）
- 测试覆盖率：gcov + lcov 生成报告
- CTest 集成与 CI 测试报告

**讲法说明：**
给 sysmon 的核心模块（日志 / 配置 / 线程池）逐个补测试，边写边讲"这个测什么，为什么这样写断言"。

**本章坑：**
- ❌ 测试互相依赖（执行顺序不稳定）
- ❌ Mock 接口未用虚函数，无法替换

**sysmon 衔接：** sysmon 建立完整测试套件，CI 自动跑并报告覆盖率

---

### Ch18：模块化与 API 设计

**涉及领域：** 软件设计 / 接口工程 / ABI 稳定性

**核心知识点：**
- Header-only 库 vs 编译库的取舍
- API 设计原则：最小化暴露，接口稳定性优先
- Pimpl 惯用法（深入）：如何用 unique_ptr 实现，性能代价
- 版本控制与 ABI 兼容：符号版本化，inline namespace
- C++ Modules（C++20）简介：为什么它重要，目前工程成熟度

**讲法说明：**
用一个实际的"API 改坏了"案例：给已发布的结构体加字段，导致使用者代码崩溃，然后演示如何用 Pimpl 避免这个问题。

**本章坑：**
- ❌ 在公开头文件中暴露 std::string 成员（ABI 问题）
- ❌ 头文件 include 了不必要的重量级头（编译速度影响）

**sysmon 衔接：** sysmon core 库的 API 重新审查并用 Pimpl 改造

---

## Part 3：系统层 — 真正懂系统

---

### Ch19：动态库与插件系统

**涉及领域：** 操作系统 / 动态链接 / 架构设计

**核心知识点：**
- 动态链接的工作原理：符号表 / PLT / GOT
- `dlopen` / `dlsym` / `dlclose`（Linux）
- `LoadLibrary` / `GetProcAddress`（Windows）
- 插件接口设计：纯虚基类 + 工厂函数（`extern "C"`）
- ABI 稳定性：为什么插件接口不能用 std::string
- 插件发现：扫描目录，按名称加载
- 符号可见性：`__attribute__((visibility("default")))`

**讲法说明：**
把 sysmon 的采集模块改造成插件：主程序不依赖具体采集实现，通过 dlopen 动态加载 cpu_plugin.so / mem_plugin.so。演示"不重新编译主程序，只换插件"的效果。

**本章坑：**
- ❌ 插件和主程序用不同编译器编译，C++ ABI 不兼容
- ❌ 插件的 new / delete 和主程序跨堆导致崩溃
- ❌ 插件未导出符号，dlsym 返回 null

**sysmon 衔接：** sysmon 改造为插件化架构，cpu/mem/net 各为独立 .so

---

### Ch20：文件系统接口 — 跨平台与 inotify

**涉及领域：** 操作系统 / 文件系统 / 跨平台

**核心知识点：**
- `std::filesystem` 深入：权限、符号链接、硬链接
- Linux 文件监听：`inotify` API（IN_MODIFY / IN_CREATE / IN_DELETE）
- Windows 文件监听：`ReadDirectoryChangesW`
- 跨平台抽象：封装 FileWatcher 类隔离平台差异
- 路径编码：Linux UTF-8 vs Windows UTF-16，转换函数
- 大文件处理：mmap 映射文件读取

**讲法说明：**
从 sysmon 的热更新需求出发，实现 Linux 版 FileWatcher，然后补充 Windows 版，抽象出统一接口。

**本章坑：**
- ❌ Windows 路径长度超过 MAX_PATH（260字符限制）
- ❌ inotify 监听的文件被 vim 替换（IN_DELETE + IN_CREATE 而非 IN_MODIFY）
- ❌ `std::filesystem::path` 在不同平台的字符类型不同（`char` vs `wchar_t`）

**sysmon 衔接：** sysmon 配置热更新功能基于 FileWatcher 实现

---

### Ch21：系统信息采集 — CPU / 内存

**涉及领域：** Linux 系统编程 / /proc 文件系统 / 性能分析

**核心知识点：**
- `/proc/stat`：CPU 使用率计算（两次采样差分）
- `/proc/meminfo`：内存、swap、缓存详细信息
- `/proc/self`：进程自身资源使用
- `/proc/[pid]`：任意进程信息
- Linux 系统调用：`getrusage`, `sysinfo`
- 数据平滑：滑动窗口平均，抖动抑制
- 单位转换与精度：kB vs KiB，时钟 tick 转秒

**讲法说明：**
实现 CpuSampler 和 MemSampler，逐行解析 /proc 文件，每个字段都解释含义。然后对比 `htop` 的显示，验证自己的采集是否正确。

**本章坑：**
- ❌ 单次采样 CPU 使用率无意义（必须两次差分）
- ❌ /proc/meminfo 的 Available 和 Free 的区别（许多人搞错）
- ❌ 不同 Linux 内核版本 /proc/stat 字段数量不同

**sysmon 衔接：** sysmon cpu/mem 插件实现完成

---

### Ch22：系统信息采集 — 网络 / 磁盘

**涉及领域：** Linux 系统编程 / 网络 / IO 监控

**核心知识点：**
- `/proc/net/dev`：网络接口流量采集
- `/proc/diskstats`：磁盘 IO 统计
- `statvfs`：磁盘剩余空间
- 网络接口信息：`getifaddrs`, `ioctl SIOCGIFADDR`
- 单位与速率计算：bps / MB/s，差分计算
- 数据结构设计：NetworkSample, DiskSample

**本章坑：**
- ❌ 虚拟接口（lo / docker0）影响统计，需过滤
- ❌ 磁盘 IO 等待时间单位是 jiffies，需转换

**sysmon 衔接：** sysmon net/disk 插件实现完成

---

### Ch23：IO 模型与事件循环

**涉及领域：** 网络编程 / 操作系统 / 事件驱动

**核心知识点：**
- 阻塞 IO vs 非阻塞 IO vs IO 多路复用
- `select`：跨平台，但有 fd 数量限制
- `poll`：改进版 select
- `epoll`：Linux 高性能 IO 多路复用（LT vs ET 模式）
- 事件循环模式：Reactor 模式
- `timerfd` / `signalfd`：统一事件源
- 为什么不讲 Windows IOCP（复杂度 vs 收益，给出参考）

**讲法说明：**
从"为什么不能为每个连接开一个线程"入手，引出 IO 多路复用的必要性。用 epoll 实现一个最简单的 echo server，然后解释 Reactor 模式。

**本章坑：**
- ❌ ET 模式下未读完数据，下次不再通知
- ❌ `epoll_wait` 被信号中断（EINTR 处理）
- ❌ 定时器精度问题：sleep 不适合精确定时

**sysmon 衔接：** sysmon 的定时采样改用 timerfd 驱动，替代 sleep 轮询

---

### Ch24：并发进阶 — 线程池调度 / 无锁 / 死锁分析

**涉及领域：** 并发 / 性能 / 调试

**核心知识点：**
- 工作窃取（Work Stealing）调度器原理
- 无锁数据结构：`std::atomic` + CAS 实现无锁队列
- 内存顺序（Memory Order）：`relaxed` / `acquire` / `release` / `seq_cst`
- 死锁分析：GDB `info threads` + `thread apply all bt`
- 数据竞争分析：ThreadSanitizer 报告解读
- `std::latch` / `std::barrier`（C++20）：线程同步原语

**讲法说明：**
故意写一个死锁场景，用 GDB attach 到正在运行的死锁进程，一步步分析线程状态和锁持有情况。让读者第一次体验"调试并发 bug"的完整流程。

**本章坑：**（本章重点就是分析坑）
- ❌ 锁的粒度太大（串行化太多）
- ❌ 锁的顺序不一致导致死锁
- ❌ 无锁代码的 ABA 问题

**sysmon 衔接：** 用 TSan 全扫 sysmon，修复潜在 race condition

---

## Part 4：整合 — 构建完整系统

---

### Ch25：大项目架构设计 — sysmon 完整设计

**涉及领域：** 软件架构 / 系统设计 / 接口定义

**核心知识点：**
- 从需求到架构：功能分解 → 模块划分 → 接口定义
- 架构图：组件图 / 数据流图
- 接口冻结：什么时候该稳定接口，什么时候可以改
- 扩展点设计：新增采集指标不修改主程序
- 错误处理策略：异常 vs 错误码 vs `std::expected`

**sysmon 衔接：** 输出 sysmon 完整架构文档，作为后续整合章节的蓝图

---

### Ch26：整合 — 核心引擎组装

**涉及领域：** 系统集成 / 启动流程 / 错误恢复

**核心知识点：**
- 启动顺序管理：日志先于一切，配置次之
- 插件加载器实现：扫描插件目录，动态加载，注册到调度器
- 错误恢复：插件加载失败的降级策略
- 信号处理：`SIGINT` / `SIGTERM` 优雅退出

**sysmon 衔接：** sysmon 主引擎组装完成，可运行

---

### Ch27：整合 — 输出层与展示

**涉及领域：** 终端 UI / 数据格式化 / 可观测性

**核心知识点：**
- 终端彩色输出：ANSI 转义码
- 表格格式化：对齐，动态宽度
- JSON 输出模式：供其他工具消费
- `ncurses` 简介（可选进阶）：动态刷新终端

**sysmon 衔接：** sysmon 支持 `--json` / `--watch` 等输出模式

---

### Ch28：整合 — CI/CD 与打包发布

**涉及领域：** DevOps / 自动化 / 发布流程

**核心知识点：**
- GitHub Actions 完整流水线：build → test → package → release
- CPack 生成 .deb（Linux）和 .zip（Windows）
- 语义化版本（Semantic Versioning）
- Release 自动发布到 GitHub Releases
- Docker 构建环境（可选）

**sysmon 衔接：** sysmon 打 tag 自动发布 release，附带二进制包

---

### Ch29：性能分析与优化入门

**涉及领域：** 性能工程 / 工具链 / 优化思维

**核心知识点：**
- 性能分析工具：`perf stat` / `perf record` / `perf report`
- 火焰图（Flame Graph）生成与阅读
- 常见性能陷阱：false sharing / 频繁内存分配 / 锁竞争
- 基准测试：Google Benchmark 使用
- "先测量，再优化"的工程原则

**sysmon 衔接：** 对 sysmon 做 profiling，找出采样热点并优化

---

### Ch30：回顾与进阶路线

**涉及领域：** 学习路径 / 生态导览

**核心知识点：**
- 回顾：你现在掌握了什么（对照 Ch00 的地图）
- sysmon 作为作品集的展示方式
- 进阶方向指引：
  - 网络编程：asio / libevent
  - 图形与 GUI：Qt / ImGui
  - 嵌入式：bare-metal C++ 规范
  - 高性能：SIMD / 内存池 / 零拷贝
  - 编译器与工具：Clang 插件 / 静态分析
- 推荐书单与资源（附链接）

**sysmon 衔接：** sysmon 完整收尾，README 完善，可作为 GitHub 展示项目
