# 工作流指南 — 如何用这套模板生产一章内容

> 一章内容 = 教程正文 + 迷你项目代码 + 视频讲稿
> 按此流程走，每章产出稳定，不会遗漏。

---

## 单章生产流程

```
Step 1  确定本章信息
        ↓
        打开 outline_full.md（或 new_engineering_chapters.md）
        找到对应章节，复制：核心知识点 / sysmon衔接 / 本章坑
        打开 mini_projects.md，找到对应行，复制迷你项目信息

Step 2  生成教程正文
        ↓
        打开 prompt_A_tutorial.md
        填入 Step 1 收集的信息
        粘贴给 AI → 保存为 ch[XX]_tutorial.md

Step 3  技术审校
        ↓
        打开 prompt_D_review.md
        粘贴 ch[XX]_tutorial.md 内容
        粘贴给 AI → 按反馈修改 ch[XX]_tutorial.md

Step 4  生成迷你项目代码
        ↓
        打开 prompt_C_miniproject.md
        填入章节信息和迷你项目信息
        粘贴给 AI → 保存到 examples/ch[XX]_[项目名]/
        手动编译验证能跑

Step 5  生成视频讲稿
        ↓
        打开 prompt_B_script.md
        填入章节信息，粘贴已审校的教程正文
        粘贴给 AI → 保存为 ch[XX]_script.md

Step 6  录制视频
        ↓
        按讲稿录制，实操时可以偏离讲稿
        注意：先把迷你项目代码跑通再录制

Step 7  入库发布
        ↓
        推送：教程正文 + 迷你项目代码 + 讲稿
        B 站发布视频，描述中附 GitHub 链接
        在章节 README 中添加视频链接
```

---

## Prompt 文件速查

> Prompt 文件已迁移至 `.claude/prompts/` 目录。

| 文件名 | 用途 | 输入 | 输出 |
|-------|------|------|------|
| `.claude/prompts/prompt_A_tutorial.md` | 生成教程正文 | 章节信息 | Markdown 正文 |
| `.claude/prompts/prompt_B_script.md` | 生成视频讲稿 | 章节信息 + 正文 | 口语化讲稿 |
| `.claude/prompts/prompt_C_miniproject.md` | 生成迷你项目代码 | 章节信息 + 项目信息 | 4个文件 |
| `.claude/prompts/prompt_D_review.md` | 技术审校 | 正文或代码 | 问题清单 |
| `.claude/prompts/prompt_E_skeleton.md` | 批量生成骨架 | 章节列表 | 多章骨架 |
