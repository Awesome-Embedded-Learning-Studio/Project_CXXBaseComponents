# Project_CXXBaseComponents 重构交接简报

> 本文档是组织级调研的结论交接,写给接手本仓第一步重构的 AI。
> **自包含**——你不需要本次对话的上下文,读完直接干活。
> 本文档是工作交接,不是仓库正式内容,重构完成后可删;重构期间建议加进 `.gitignore` 或放 `docs/` 由你定。
>
> 参考资料(同目录 `refactor-handoff/`):
> - `improvements.md` — 人话版改进简报(和本文呼应)
> - `deep-dive.json` — 7-agent 完整调研数据(5 路切面 + 合成 + 批评,想深挖某个 bug 的代码细节看这个)

---

## 0. 一句话背景

`Project_CXXBaseComponents`(将改名 `engineering-cpp`),AELS 组织的 B 站《现代 C++ 工程实践》配套代码仓。2★,3 个月没动。真实形态 = **5 个已完结 B 站系列(34 期视频)的代码索引** + 3 个微型原创(ArgParser/FileCopier/DirScanner)+ 3 个 submodule(IniParser/memory_pool/mimalloc)+ 一份 **62 章 ROADMAP(0 章交付)**。总病根是**名实落差**:README 写"持续更新中"但停了;62 章 0 交付;README 自己写"35 章"和 ROADMAP 62 章矛盾。

## 1. 已经定了的决定(不用再问用户)

1. **改名 `engineering-cpp`**。理由:谦逊直白 + 避开 `-forge`/`Base`/`Components`/`Tutorial_`/`Project_` 这些会和别的东西混的后缀 + 和 ModernCPP 互补不撞。
2. **重启走"第二季"路线**,不是归档。
3. **ModernCPP(146★)README 反向导流到本仓**——用户已同意。"ModernCPP 讲原理,这里动手做工程"。
4. **第二季原则:先收敛,再扩张。** 别堆 62 章大饼,重切成 2-3 个近期 milestone。

## 2. 你的任务:第一步重构

打包做。分「必做」「第一季收尾」「顺手修的真 bug」「定位重塑」四组。

### A. 必做(P0,立竿见影)

**A1. 曝光元数据(零代码,10 分钟)**
- `topics` 加:`cpp`, `cpp23`, `cpp-tutorial`, `cmake`, `bilibili`, `learn-by-doing`(现 topics 是空的)
- `description`:去掉语病"C++ Projects Animating In Bilibili",改一句讲清定位,例如「现代 C++ 工程实践 · B 站配套代码 · 跟着视频手撸 ArgParser/IniParser/MemoryPool」
- `homepage`:设 `https://space.bilibili.com/294645890/lists/7045956`
- README 顶部的"35 章"改成与 ROADMAP 一致的"62 章"(或干脆删掉章数)

**A2. ArgParser 消双源 + 落根 CMakeLists(承重墙)**
- 现状(已核验字节级相同):`src/ArgParser/ArgParser.{h,cpp}` 与 `src/DirScanner/third_party/ArgParser.{h,cpp}` 是两份一模一样的拷贝,改一处不会同步另一处。
- 做:
  - 删 `src/DirScanner/third_party/ArgParser.{h,cpp}`
  - 仓库根加 `CMakeLists.txt`,把 ArgParser 提成库:`add_library(argparser STATIC ArgParser.cpp)` + `target_include_directories(argparser PUBLIC ...)`
  - DirScanner 改 `target_link_libraries(dirscanner PRIVATE argparser)`
- 这步同时解决「新人不能一键构建」和「CI 无从挂起」,是后续所有工程改进的承重墙。

**A3. 诚实标注,消除名实落差**
- README "持续更新中" → "第一季 5 系列 34 期已完结(2026-03),第二季筹备中"
- README 项目表 5 个 ✅ 里 **3 个是外部 submodule**(IniParser/memory_pool/mimalloc),视觉区分开,别让它们看着和本仓原生等价
- memory_pool 行加角标「v1 完结,v2 重构筹备中」(上游 Project_MakeAMemroyPool 待重构,口径要一致)

### B. 第一季收尾(一个下午)

**B1. DirScanner 收尾**(它是"推一半放下"的断点:代码+TUTORIAL.md+CMakeLists 全在,但 README 项目表没它、video/ 没 dirscanner.md、ROADMAP 自己列的收尾 3 步一条没做):
- 加进 README 项目清单(状态用「代码就绪,视频待出」,不是 ✅)
- `video/` 下建 `dirscanner.md` 占位(参考其他 video/*.md 结构,标「视频待录制」)
- 勾掉 ROADMAP「下一步行动」里那条 checkbox

### C. 顺手修的真 bug(和 A2 消双源一起做,便宜)

**C1. ArgParser `get<T>()` 吞异常**:`std::istringstream >> result` 未检查 `fail()`,`--count=abc` 返回默认构造的 0,调用方无感知。改:`fail()` 后 `throw std::invalid_argument`,或更现代用 `std::from_chars`(C++17 起可用)。

**C2. DirScanner 恒真断言 test**:`test.cpp` 是 `assert(result.file_count >= 0)`,而 `file_count` 是 `size_t`(无符号),恒真 = 没测;且 `BUILD_TESTING` 默认不开、无 `enable_testing()`。改:引入 **doctest**(单头、教学友好,比 gtest 适合教学),为 ArgParser 写真测(unknown flag 抛异常、`--key=value` 拆分、required 未传抛错),DirScanner test 改用已知夹具目录的具体期望值(`assert(result.file_count == N)`)。

### D. 定位重塑(配合改名)

**D1. README 第一屏** slogan 从「自成体系的工程实践教程」改成「ModernCPP 的动手练兵场」方向,**谦逊措辞**。关键:ModernCPP 自己卷七也叫"工程实践",所以第一屏要点破互补——「Tutorial_AwesomeModernCPP 讲工程的原理,这里把原理组装成能跑的工程」,否则又会被当成 ModernCPP 工程卷的代码版。

## 3. 别做(过度设计,批评 agent 已挑掉)

- ❌ 三张架构图(thread-local cache / mimalloc heap / ArgParser 状态机)——给停了 3 个月的仓加图 = 再加一个不会做的待办
- ❌ 给子仓打语义化 tag、pin 到 tag——学生不看 submodule sha,企业供应链动作,ROI 近零。**唯一保留**:memory_pool 重构时在独立分支做、main 钉 v1 稳定点
- ❌ mimalloc 解耦两段式 submodule——clone 慢不是 star 转化瓶颈
- ❌ sysmon 仓库位置当「阻塞决策」——0 章交付,降级远期愿景就行,别给不存在的项目定架构
- ❌ CI 矩阵(ubuntu+macos)+ sanitizer + clang-tidy 起步集——对 2★ 个人仓太重。**先根 CMakeLists + 单 ubuntu CI**(gcc-13 + cmake build + ctest 就够),clang-tidy 留到有真测试后

## 4. 待用户拍板(你做不了,别替定)

- **GitHub rename → engineering-cpp**:对外固化动作,用户自己 Settings 点或授权 `gh repo rename`。你做代码重构即可,改名时机用户定。
- **ModernCPP README 反向导流文案落地**:要用户在 146★ 头牌做面向大受众的曝光决策。你可以**起草文案**,但落地要用户点头。
- **第二季主题**:sysmon 接着做 vs 换方向——用户还没定。这决定 milestone 怎么切。你先把 A/B/C/D 做完,第二季内容等用户拍。
- **B 站 5 个系列视频简介旧链接**:rename 后 redirect 兜底,不强求改(平台可能也不支持改简介)。

## 5. 关键事实纠错(调研过程踩过的坑,你别再踩)

- **文档其实存在**:`documentation/tutorial/` 下每个项目都有完整中文教程(filecopier 4 篇 / memory_pool 5 篇 / mimalloc 5 篇 / iniparser 4 篇)。是 README 项目表没链出来,**不是没写**。所以"补文档" = 改表格链已有教程,**不是写新 design.md**。
- **B 站 up 主名是「是的一个城管」**,不是「误闯天家」(后者是 README 末尾一句自嘲)。
- README 里**实际有未消化的用户反馈**:「参与贡献」节列了 B 站用户「cache是什么」的反馈 TODO(等 gcc 支持静态反射重出 ArgParser),但 ROADMAP 没把它消化进去。顺手处理或至少标注。

## 6. 改名落地时记得同步(用户执行 rename 后)

- 本仓库 `org-repos.yml`(在 `~/Awesome-Embedded/`)要改仓库名 → 跑 `python scripts/sync-orgorg-repos.py`
- `content/repos/` 重新 clone 新名
- 别处对它的引用(目前它是叶子仓,没有别的仓 submodule 引用它,基本无下游影响)

---

**做完 A/B/C/D 这批,就是"第二季开播"的标志。** 然后等用户拍第二季主题,切 milestone。工程基建(根 CMakeLists + 单 ubuntu CI + doctest 真测试)本身就是 ROADMAP Ch13/Ch24 的落地素材,做完是真工程实践,不是 PPT。
