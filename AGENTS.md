# aex — Agent 通用入口

Project conventions live in `.claude/AGENT.md` — the single source of truth.
This entry point only adapts them to the tool at hand; do not duplicate
conventions here.

## 本仓档案

- 语言/标准：C++23
- 方言：core 在 `-fno-exceptions -fno-rtti` 下编译并测试；host 不向调用方抛异常，错误走 `aex::Result`
- 最小测试集：`cmake -S . -B build -DAEX_BUILD_TESTS=ON`，再 `cmake --build build -j`，再 `ctest --test-dir build --output-on-failure`；构建与测试分次执行，不串成一条
- freestanding 头逐个编译：`-ffreestanding -fno-exceptions -fno-rtti -fno-threadsafe-statics`，GCC 与 Clang 各一遍
- 验证层级：单测；freestanding 头逐个编译；TSan（`spsc_queue`）
- 高风险目录与风险域：见 `.claude/GATES.md` 第 2 节附表
- 分层约束：core 不依赖 host；core 头不 include 系统头；freestanding 归属以 `document/TODO.md` 第 16 节清单为准

## 文字规范

如果你的确被指派来编写文档，请至少遵守如下要求：

- 公开文档照 `.claude/word-tidy/doc-standard.md` 写。本仓是库仓，只写参考、操作指南与说明三类文档，教程正文不归这里。

## 工具差异

- 开工先读 `.claude/AGENT.md` 全文；它按节号被派单书引用（"AGENT.md §5"这类）。
- 审查类任务另读 `.claude/GATES.md` 对应节。
- 验证纪律（AGENT.md §3）的最小复现、分次执行约束同样适用于本工具的 shell。
- 环境陷阱拦截脚本在 `.claude/hooks/`，按需接进本工具的 hook 配置，fail-open。
