# Prompt C — 生成迷你项目代码

> 用途：为每章的迷你小项目生成完整可运行的代码。
> 输出：main.cpp + CMakeLists.txt + README.md + expected_output.txt
> 推荐模型：deepseek-coder-v2 / qwen2.5-coder-32b / claude-3.5-sonnet

---

## Prompt 文本（直接复制使用）

```
你是一位 C++ 工程师，需要为教程章节实现一个迷你演示项目。

## 项目规范

- 代码量：main.cpp 控制在 100-200 行以内
- 标准：C++17，使用 CMake 构建
- 风格：生产级代码习惯（有错误处理，注释解释"为什么"）
- 独立性：项目不依赖 sysmon，可单独编译运行
- 平台：Linux 优先，若涉及系统调用则说明 Windows 差异

## 本章信息（填写后使用）

章节编号：[Ch0X]
章节标题：[标题]
核心知识点（本项目需要体现的）：
[从 outline_full.md 粘贴该章核心知识点中最关键的 2-3 条]

迷你项目：
项目名：[项目名]
描述：[从 mini_projects.md 粘贴该项目的一句话描述]
核心体现：[从 mini_projects.md 粘贴"核心体现"列]

## 输出要求

请输出以下四个文件的完整内容：

### 1. README.md
格式：
```
# [项目名]

**本章：** Ch[XX] — [章节标题]
**演示：** [一句话说明这个项目演示了什么]

## 编译

​```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
​```

## 运行

​```bash
./build/[项目名] [参数示例]
​```

## 预期输出

​```
[完整预期输出]
​```

## 代码关键点

[3-5 行说明代码中最重要的设计决策，每点一句话]
```

### 2. CMakeLists.txt
- cmake_minimum_required(VERSION 3.20)
- 项目名与可执行文件名匹配
- 设置 C++17 标准
- 如有第三方依赖，用 FetchContent 获取（不依赖本机已安装）

### 3. main.cpp（或多个 .cpp/.h 文件）
- 文件顶部注释：本章章节号 + 演示目标
- 函数级注释解释关键逻辑
- main() 的输出要清晰，体现本章知识点
- 不要在一个函数里塞太多逻辑

### 4. expected_output.txt
- 粘贴程序运行后应该看到的完整输出
- 如果输出有随机性（时间/地址），用 [varies] 标注

## 代码质量要求

- 不能有内存泄漏（用 RAII，或说明为什么没用）
- 编译时零 warning（-Wall -Wextra）
- 错误路径要处理（不能直接 assert 或 exit(-1) 了事）

请输出完整的四个文件内容。
```
