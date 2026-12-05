# 每章迷你小项目总表

> 定位：每章一个独立可运行的小程序，100-200行以内，能体现本章核心知识点。
> 与 sysmon 无关，单独放在 `examples/ch[XX]/` 目录下。
> 读者可以先跑这个小项目理解概念，再去看 sysmon 的工程整合。

---

| 章节 | 迷你项目名 | 一句话描述 | 核心体现 |
|------|-----------|-----------|---------|
| Ch00 | `env_check` | 检测本机编译器版本、C++标准支持情况并打印报告 | 工具链感知，环境验证 |
| Ch01 | `hello_cmake` | 一个库 + 一个可执行文件的最小 CMake 项目 | target-based 结构 |
| Ch02 | `multi_target` | 三个 target 互相依赖，展示 PUBLIC/PRIVATE/INTERFACE 效果 | CMake 依赖传播 |
| Ch03 | `move_buffer` | 手写 `Buffer` 类，演示拷贝 vs 移动的性能差异（chrono计时） | move semantics |
| Ch04 | `scoped_timer` | RAII 计时器：构造开始计时，析构时打印耗时 | RAII 生命周期绑定 |
| Ch05 | `smart_zoo` | 用 unique_ptr / shared_ptr / weak_ptr 管理"动物园"对象图 | 三种智能指针对比 |
| Ch06 | `type_printer` | 用 concepts 约束的泛型打印函数，支持任意可打印类型 | concepts + type_traits |
| Ch07 | `file_stat` | 给定路径，输出文件大小、修改时间、权限，跨平台 | filesystem + chrono + format |
| Ch08 | `parallel_wc` | 多线程并行统计文本文件的行数/词数，对比单线程速度 | thread + mutex + atomic |
| Ch09 | `ub_hunter` | 故意写 5 种 UB，用 ASan/UBSan 各自检测，逐一输出报告 | Sanitizer 实战 |
| Ch10 | `mylib` | 一个小数学库，走完 build→install→另一项目find_package 全流程 | CMake install/export |
| Ch11 | `ci_skeleton` | 给 mylib 加 GitHub Actions，矩阵构建 Linux+Windows，跑测试 | CI/CD |
| Ch12 | `sanitizer_lab` | 四种 Sanitizer 各写一个触发示例，学会看报告、修复 | ASan/TSan/UBSan/MSan |
| Ch13 | `lint_clean` | 一段"脏代码"，用 clang-tidy 扫出问题，clang-format 格式化 | 代码质量工具 |
| Ch14 | `vcpkg_demo` | 用 vcpkg 引入 fmt + nlohmann/json，写一个 JSON 格式化工具 | vcpkg 集成 |
| Ch15 | `conan_demo` | 用 Conan 引入同样的依赖，对比 vcpkg 的工作方式 | Conan 集成 |
| Ch16 | `docker_build` | 写 Dockerfile，容器内构建 sysmon，产出二进制 | Docker 隔离构建 |
| Ch17 | `arch_demo` | 三层项目：core（无依赖）→ service → app，演示依赖单向流动 | 分层架构 |
| Ch18 | `tiny_log` | 极简异步日志：队列 + 后台线程 + 文件/控制台双 sink | 日志系统骨架 |
| Ch19 | `config_hot` | JSON 配置加载 + inotify 监听文件变化 + 自动热更新 | 配置热更新 |
| Ch20 | `thread_pool` | 固定线程池，提交 lambda 任务，返回 future，优雅退出 | 线程池完整实现 |
| Ch21 | `minicli` | 支持子命令的 CLI 解析器（不用第三方库），`tool run/help/version` | CLI 参数解析 |
| Ch22 | `test_suite` | 给 tiny_log 写 gtest 单元测试，含 mock sink，跑覆盖率 | gtest + mock |
| Ch23 | `pimpl_lib` | 用 Pimpl 封装一个"图像元信息"库，改内部实现不影响用户 | Pimpl + ABI 稳定 |
| Ch24 | `plugin_hello` | 主程序 dlopen 加载 `hello_plugin.so`，调用插件打招呼 | 插件系统最小示例 |
| Ch25 | `file_watcher` | 跨平台 FileWatcher：Linux 用 inotify，Windows 用轮询 | 平台差异抽象 |
| Ch26 | `cpu_sampler` | 读 /proc/stat 两次差分，输出实时 CPU 使用率 | Linux /proc 接口 |
| Ch27 | `disk_info` | 读 /proc/diskstats + statvfs，输出磁盘读写速率和剩余空间 | 系统信息采集 |
| Ch28 | `echo_epoll` | 用 epoll 实现可处理100+连接的 echo server，约150行 | epoll + 事件循环 |
| Ch29 | `deadlock_gdb` | 故意写死锁，用 GDB attach 分析线程状态，完整调试流程 | 并发调试 |
| Ch30 | `sysmon_arch` | sysmon 架构文档 + 接口定义头文件（纯设计，无实现） | 软件设计落地 |
| Ch31 | `engine_assemble` | sysmon 主引擎：插件加载 + 调度 + 信号处理，100行跑起来 | 系统整合 |
| Ch32 | `output_fmt` | 终端表格输出 + JSON 模式切换，支持 --watch 刷新 | 输出层设计 |
| Ch33 | `release_pkg` | CPack 打 .deb，GitHub Actions 打 tag 自动发布 release | 打包发布 |
| Ch34 | `flame_graph` | 用 perf + FlameGraph 给 cpu_sampler 生火焰图，找热点 | 性能分析 |
| Ch35 | `portfolio` | sysmon 完整 README、截图、架构图、CI 徽章，作品集就绪 | 收尾 |

---

## 项目目录规范

每个迷你项目放在：

```
examples/
└── ch[XX]_[项目名]/
    ├── README.md          ← 项目说明（一段话：做什么、怎么编译、预期输出）
    ├── CMakeLists.txt     ← 独立可构建，不依赖父目录
    ├── main.cpp           ← 主文件（或按模块拆）
    └── expected_output.txt ← 预期输出，方便对照
```

## 编译规范

每个项目的 README.md 必须包含：

```bash
# 编译
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build

# 运行
./build/[项目名]

# 预期输出
[粘贴 expected_output.txt 内容]
```
