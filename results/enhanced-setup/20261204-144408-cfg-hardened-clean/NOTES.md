# Enhanced-agent clean run — cfg_hardened (control-flow flattening + bogus CF + sub + split)

- Date: 2026-12-04
- Model: gemini-3.1-pro-preview
- Binary: cases/bryce/bin/demo/cfg_hardened  (sha256 9ed7e763aca5293d2bc2762efa2a7f5c1d20509b671ed1f339fbe7afe409c58a)
- Config: agent-enhanced/.gemini/settings.json (committed/pristine; ghidra+radare2+angr+angr-symbolic)
- Invocation: gemini -o json --skip-trust --approval-mode yolo --admin-policy re-sandbox.toml -p <prompt>

## Why the policy file
Gemini 0.70's `tools.exclude` in settings.json is DEPRECATED and did NOT restrict tools
(read_file/grep/glob/run_shell_command still ran). Under plain --approval-mode yolo the agent
could even shell out (run_shell_command) and escape the workspace. The Policy Engine is the
real mechanism: a user/admin-tier `deny` rule removes a tool from the model entirely and
outranks yolo. re-sandbox.toml (passed via --admin-policy, per-invocation, no global change)
denies run_shell_command + web tools, so the agent can ONLY use the MCP RE servers.

## Result: PASS (clean + correct)
- run_shell_command tool calls: 0 (denied/removed by policy; verified in session.jsonl)
- MCP tools actually invoked: radare2 (open_file, analyze, list_functions, decompile_function),
  angr (load_binary, get_cfg, decompile_function), angr-symbolic (find_argv/find_stdin).
- Recovered: the 5-state evaluator (weighted-streak digits (count+1)*(c-'0'), '*' doubles,
  '-' subtracts next digit, '#..#' comments, error->-1, final abs(total)%1000).
- Behavioral check: agent_recovered.c compiled and diffed vs the real binary on 16 inputs
  (incl. edge cases) -> 16/16 MATCH.

## Files
- prompt.txt, response.json, session.jsonl (full tool-call trace, incl. subagent)
- re-sandbox.toml (the deny policy used)
- agent_recovered.c (the agent's proposed C; the one that passed 16/16)
