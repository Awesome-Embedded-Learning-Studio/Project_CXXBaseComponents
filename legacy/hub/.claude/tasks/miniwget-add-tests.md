# 给 miniwget 补测试实战

我们先说清楚为什么要折腾这个。miniwget 这个小项目,主仓停在 URL 解析阶段,代码跑是跑起来了,但一直没写测试 —— 说实话,没测试的代码我自己过两周都不敢动,改一处不知道会不会把别的地方搞崩。所以收尾之前,我们给它补上单元测试,顺便聊聊一个 C++ 项目怎么从零加测试 —— 这玩意刷语法的教程不讲,但真做工程的都得会。

框架我选 Catch2,理由很实在:和你之前讲的包管理那期能接上,正好演示怎么用 vcpkg 引一个库,一举两得。

接口大家应该熟了,`parse_url` 吃一个 string_view,吐一个 `expected<URLMetaInfo, URLParseError>`,错误码五个枚举值。我们今天的目标就是把这条函数彻底测一遍 —— 正常路径、错误路径、边界,一个不漏。

## 第一步:先把 vcpkg 装上,再引 Catch2

Catch2 我们打算用 vcpkg 拉,但 vcpkg 不是系统自带的,得先自己装。装一次一劳永逸,后面所有项目都能复用。找个固定地方 clone 下来(我用 `~/vcpkg`),跑它自带的 bootstrap:

```bash
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh
```

bootstrap 完它可能问你要不要装系统集成(免得每次手敲路径),装不装随你,我们这里用不到。但有个环境变量必须设 —— `VCPKG_ROOT`,指向你刚 clone 的目录,写进 `~/.zshrc` 或 `~/.bashrc`,source 一下让它生效:

```bash
export VCPKG_ROOT="$HOME/vcpkg"
```

这一步千万别偷懒跳过,后面 cmake 配置全靠这个变量找 toolchain;忘了设,报的错还特别有迷惑性 —— 一脸像你代码写错了,其实是环境变量的事,笔者在这里血压拉满过。

vcpkg 准备好了,接下来在仓库根目录建一个 `vcpkg.json`,把 catch2 塞进依赖。manifest 模式的好处在于,依赖跟着仓库走,clone 下来 cmake 一配就自动拉,不用每个人手动装一遍。大概长这样:

```json
{ "dependencies": ["catch2"] }
```

然后配 cmake 的时候挂上 vcpkg 的 toolchain:

```bash
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
```

## 第二步:搭测试的骨架

先在仓库里开个 `test/` 目录,专门放测试。为什么单独一个目录?因为测试代码不该和生产代码混在一起,后面 cmake 也能整个关掉测试快速编译,干净。

`test/CMakeLists.txt` 里我们要做三件事:打开 testing、加一个测试可执行文件、把它和 Catch2 还有我们的 `miniwget_url_parse` 库链上:

```cmake
enable_testing()
add_executable(test_url_parse test_url_parse.cpp)
target_link_libraries(test_url_parse PRIVATE Catch2::catch2_with_main miniwget_url_parse)
```

注意 `Catch2::catch2_with_main` 这个带 main 的目标,这样我们自己就不用手写 main 了,省事。根 CMakeLists 里再 `add_subdirectory(test)` 一下,先写个 `REQUIRE(true)` 的空壳跑通,确认框架真的接上了。先别急着写真测试 —— 先确认链路通,不然后面错了都不知道是测试错还是链接错。

## 第三步:正常路径先测

我们回头看一下接口,正常解析一个 `http://example.com`,应该拿到 http 协议、host 是 example.com、端口走默认 80、path 是根。expected 怎么断言?`has_value()` 先确认成功,然后用 `->` 或 `*` 把里面的 URLMetaInfo 取出来挨个查:

```cpp
using namespace miniwget::url;
auto r = parse_url("http://example.com");
REQUIRE(r.has_value());
REQUIRE(r->host_ == "example.com");
REQUIRE(r->port() == 80);   // http 默认 80,https 默认 443
```

你会发现 `port()` 这个成员函数帮我们处理了「没写端口就给默认值」的逻辑,测试的时候直接拿它比就行,不用去碰 `port_` 那个 optional。

正当我们觉得正常路径稳了,顺手又测了一条带路径的:`https://example.com/path`。按理说 host 还是 example.com,path 是 /path,结果 ctest 一跑 —— `host_` 是空的,断言直接红。没看错,URL 一带路径,host 就没了。

这不是测试写错,是 `parse_url` 自己的 bug。翻到 `parse_host_port` 就明白了:它只在没有 `/` 的分支里给 `host_` 赋值,一旦 URL 带路径,代码直接跳到末尾 return 了,`host_` 留在默认构造的空串。平时光跑 main 你压根发现不了 —— main 只打印它愿意打印的字段,host 空了它也不吭声;可测试一上断言,这种角落立马红给你看。这恰恰是补测试最值钱的地方:它替你盯着那些你看不到的死角。

修法不复杂:host 段切出来统一处理,不管有没有路径,先切到第一个 `/` 或者串尾,把 `host_`(可能还有 `port_`)填上,再让后面的逻辑去接 path。改完再跑刚才那条红过的用例 —— 绿了。一个潜伏的 bug 就这么被一条断言摁住,以后谁动 `parse_host_port` 敢再漏赋 `host_`,这条测试分分钟教他做人。

## 第四步:错误路径,一个都不漏

事情到这里还没完 —— 正常能跑不算完,真正的坑在后面:你哪天改了 parse_url 的实现,空串还能正确报错吗?非法端口呢?所以我们把五个错误码挨个测过去:没 schema 的、`ftp://` 这种不支持的、端口写成 `abc` 的、查询串非法的、还有空串,每条都该返回对应的 error:

```cpp
REQUIRE(parse_url("ftp://x").error() == URLParseError::UnsupportedSchema);
REQUIRE(parse_url("no-schema").error() == URLParseError::MissingSchema);
```

这种错误路径的测试,价值就在于回归保护 —— 以后重构 parse_url 的时候,这些测试是兜底的,改崩了立刻红给你看,不用等用户骂街才发现。

## 第五步:边界补一刀

剩下就是边界:带查询 `?x=1&y=2` 的,`query_kv_` 里应该正好两个键值对;空查询、自定义端口比如 `:8080` 也都得对。边界这种东西看着不起眼,但端口解析的 off-by-one、查询参数空值的处理,全藏在这种地方:

```cpp
auto r = parse_url("http://x/y?a=1&b=2");
REQUIRE(r->query_kv_.size() == 2);
REQUIRE(r->query_kv_["a"] == "1");
```

## 第六步:跑起来,看全绿

好了,代码写完,我们来试跑一下。cmake 配、build、然后 ctest:

```bash
cmake --build build
ctest --test-dir build --output-on-failure
```

全绿的感觉是很爽的 —— 你的项目现在有测试兜底了,这个 miniwget 才算真正体面收尾。最后 commit 一下,`test: 补 URL 解析单元测试`,收工。

---

最后说一句,这篇文章里写的断言都是骨架 —— 实际 parse_url 怎么实现的、空串到底返回哪个错误,你得照自己代码的真实行为来调,测试嘛,得测真东西才有意义。

完结撒花。
