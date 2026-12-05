# 完整章节速览表（v2，共35章）

> 包含新增工程章节 + 每章迷你项目

| 章节 | 标题 | 迷你项目 | sysmon 里程碑 |
|------|------|---------|--------------|
| **Part 0：启程** | | | |
| Ch00 | 为什么你的 C++ 需要重新学 | `env_check` 检测本机工具链版本 | 介绍 sysmon 最终形态 |
| Ch01 | 开发环境搭建 | `hello_cmake` 最小 CMake 项目 | 建仓库推第一个 commit |
| Ch02 | CMake 基础 | `multi_target` 三目标依赖演示 | sysmon CMake 骨架 |
| **Part 1：语言层** | | | |
| Ch03 | 值类型与所有权（move semantics） | `move_buffer` 拷贝 vs 移动性能对比 | 数据包 move 传递 |
| Ch04 | RAII | `scoped_timer` RAII 计时器 | /proc 读取封 RAII |
| Ch05 | 智能指针 | `smart_zoo` 三种智能指针对象图 | 模块用 unique_ptr 持有 |
| Ch06 | 泛型编程（template/concepts） | `type_printer` concepts 约束泛型打印 | 格式化模块泛型化 |
| Ch07 | 标准库精讲 | `file_stat` 文件信息跨平台工具 | 路径/时间戳标准化 |
| Ch08 | 并发基础 | `parallel_wc` 多线程并行词频统计 | 采样线程通信 |
| Ch09 | 语言级地雷（UB/生命周期） | `ub_hunter` 5种UB + Sanitizer检测 | 全库 ASan 扫描 |
| Ch10 | CMake 进阶（install/export） | `mylib` 小数学库完整 install 流程 | core 库拆分 install |
| **Part 2：工程层** | | | |
| Ch11 | CMake 全套工程（CI/CTest/CPack） | `ci_skeleton` GitHub Actions 矩阵构建 | 接入 CI |
| Ch12 ⭐新 | Sanitizer 全家桶 | `sanitizer_lab` 四种触发示例+报告 | 全库 Sanitizer 检查 |
| Ch13 ⭐新 | 代码质量工具（clang-tidy/format） | `lint_clean` 脏代码三工具清洗 | sysmon 加 lint CI |
| Ch14 ⭐新 | C++ 包管理 — vcpkg | `vcpkg_demo` JSON 格式化工具 | sysmon 用 vcpkg 管依赖 |
| Ch15 ⭐新 | C++ 包管理 — Conan | `conan_demo` 同功能 Conan 实现 + 对比 | — |
| Ch16 ⭐新 | Docker 构建环境 | `docker_build` 多阶段构建产出二进制 | CI 加 Docker 构建 |
| Ch17 | 项目结构设计（分层架构） | `arch_demo` 三层依赖单向演示 | 重构为四层结构 |
| Ch18 | 手写日志系统 | `tiny_log` 极简异步日志 | 替换所有 printf |
| Ch19 | 手写配置系统 | `config_hot` JSON配置+热更新 | 配置驱动采样 |
| Ch20 | 手写线程池 | `thread_pool` 完整线程池实现 | 多路采集并行 |
| Ch21 | CLI 框架设计 | `minicli` 纯手写子命令解析器 | sysmon CLI 接口 |
| Ch22 | 测试体系（gtest/mock） | `test_suite` 日志模块完整测试 | 全模块测试套件 |
| Ch23 | 模块化与 API 设计 | `pimpl_lib` Pimpl 图像元信息库 | core 库 API 审查 |
| **Part 3：系统层** | | | |
| Ch24 | 动态库与插件系统 | `plugin_hello` 最小 dlopen 插件示例 | 改造为插件化架构 |
| Ch25 | 文件系统接口与跨平台 | `file_watcher` 跨平台文件监听 | 配置热更新完成 |
| Ch26 | 系统采集 — CPU/内存 | `cpu_sampler` /proc/stat 差分采样 | cpu/mem 插件 |
| Ch27 | 系统采集 — 网络/磁盘 | `disk_info` diskstats + statvfs | net/disk 插件 |
| Ch28 | IO 模型与事件循环 | `echo_epoll` epoll echo server | 定时器改 timerfd |
| Ch29 | 并发进阶（无锁/死锁分析） | `deadlock_gdb` 死锁示例 + GDB 分析 | 全库并发审查 |
| **Part 4：整合** | | | |
| Ch30 | 大项目架构设计 | `sysmon_arch` 架构文档+接口定义 | sysmon 架构蓝图 |
| Ch31 | 整合 — 核心引擎 | `engine_assemble` 主引擎100行可运行 | sysmon 可运行 |
| Ch32 | 整合 — 输出层 | `output_fmt` 表格+JSON+watch模式 | --json/--watch |
| Ch33 | 整合 — CI/CD 与打包发布 | `release_pkg` CPack + 自动 release | 自动发布 |
| Ch34 | 性能分析入门 | `flame_graph` perf + 火焰图实战 | sysmon 热点优化 |
| Ch35 | 回顾与进阶路线 | `portfolio` sysmon README完整收尾 | 作品集就绪 |
