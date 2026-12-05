# aex — Claude 入口(适配壳)

@AGENT.md

规则正本在 `.claude/AGENT.md`,本文件不复制规则。

## 工具差异(Claude Code)

- `/verify-claim`、`/review` 在 `.claude/commands/`。
- 审查代理在 `.claude/agents/`。
- 环境陷阱拦截 hook 在 `.claude/hooks/`,由 `settings.json` 的 PreToolUse 接线。
