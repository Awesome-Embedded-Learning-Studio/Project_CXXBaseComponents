# 大纲速览表

| 章节 | 标题 | 核心领域 | 关键知识点（速记） | sysmon 里程碑 |
|------|------|----------|-------------------|---------------|
| Ch00 | 为什么你的 C++ 需要重新学 | 认知 / 学习方法 | C++进化史 / 工程思维 / 课程地图 | 介绍最终目标 |
| Ch01 | 开发环境搭建 | 工具链 | GCC/Clang/CMake/GDB/ASan/WSL2 | 建仓库，推第一个 commit |
| Ch02 | CMake 基础 | 构建系统 | target-based / PUBLIC-PRIVATE-INTERFACE / 多目录 | sysmon CMake 骨架 |
| Ch03 | 值类型与所有权 | 语言核心 | move / rvalue / 完美转发 / Rule of Five | 数据包用 move 传递 |
| Ch04 | RAII | 资源管理 | 析构绑定资源 / lock_guard / 异常安全 | /proc 读取封 RAII |
| Ch05 | 智能指针 | 内存管理 | unique/shared/weak / 循环引用 / make_shared | 模块用 unique_ptr 持有 |
| Ch06 | 泛型编程 | 元编程 | template / concepts / type_traits / if constexpr | 格式化模块泛型化 |
| Ch07 | 标准库精讲 | 标准库 | filesystem / chrono / format / optional / variant | 路径 / 时间戳标准化 |
| Ch08 | 并发基础 | 多线程 | thread/jthread / mutex / atomic / future / TSan | 采样线程与主线程通信 |
| Ch09 | 语言级地雷 | 调试 / 安全 | UB / 悬垂引用 / 静态初始化 / ASan / UBSan | 全库 Sanitizer 扫描 |
| Ch10 | CMake 进阶 | 构建系统 | 动态库 / install / export / find_package / FetchContent | core 库拆分并 install |
| Ch11 | CMake 全套工程 | CI/CD | CTest / CPack / GitHub Actions / Presets | 接入 CI 自动构建测试 |
| Ch12 | 项目结构设计 | 架构 | 分层 / 依赖控制 / Pimpl / DIP | 重构为 core/platform/module/app |
| Ch13 | 手写日志系统 | 系统编程 | 同步→异步 / sink / 线程安全 / 退出刷新 | 替换所有 printf |
| Ch14 | 手写配置系统 | 文件IO / 并发 | JSON解析 / 热更新 / shared_mutex / inotify | 配置驱动采样间隔 |
| Ch15 | 手写线程池 | 并发 | 任务队列 / packaged_task / 优雅退出 | 多路采集并行化 |
| Ch16 | CLI 框架设计 | 工具开发 | 参数解析 / 子命令 / 帮助生成 | sysmon cpu/mem 子命令 |
| Ch17 | 测试体系 | 工程质量 | gtest / mock / 覆盖率 / CTest | 全模块测试套件 |
| Ch18 | 模块化与 API 设计 | 接口工程 | header-only / Pimpl / ABI / 版本 | core 库 API 审查 |
| Ch19 | 动态库与插件系统 | OS / 架构 | dlopen / 纯虚接口 / ABI陷阱 / 符号可见性 | 改造为插件化架构 |
| Ch20 | 文件系统接口 | 系统编程 | inotify / FileWatcher / 路径编码 / mmap | 配置热更新完成 |
| Ch21 | 系统采集 — CPU/内存 | Linux系统 | /proc/stat / /proc/meminfo / 差分采样 | cpu/mem 插件完成 |
| Ch22 | 系统采集 — 网络/磁盘 | Linux系统 | /proc/net/dev / diskstats / statvfs | net/disk 插件完成 |
| Ch23 | IO 模型与事件循环 | 网络 / OS | select/poll/epoll / Reactor / timerfd | 定时器改为 timerfd |
| Ch24 | 并发进阶 | 并发 / 调试 | 无锁 / memory order / 死锁分析 / TSan | 全库并发审查 |
| Ch25 | 大项目架构设计 | 软件架构 | 需求→模块→接口 / 扩展点 / std::expected | sysmon 架构文档 |
| Ch26 | 整合 — 核心引擎 | 系统集成 | 启动顺序 / 插件加载 / 信号处理 | sysmon 可运行 |
| Ch27 | 整合 — 输出层 | 终端 / UI | ANSI / 表格格式化 / JSON输出 | --json / --watch 支持 |
| Ch28 | 整合 — CI/CD 与打包 | DevOps | CPack / GitHub Releases / 语义化版本 | 自动发布 release |
| Ch29 | 性能分析入门 | 性能工程 | perf / 火焰图 / false sharing / Benchmark | sysmon 热点优化 |
| Ch30 | 回顾与进阶路线 | 学习路径 | 作品集 / 进阶方向 / 书单 | sysmon 完整收尾 |
