# Enhanced-agent wrapper test — cfg_hardened (fla + bogus CF + sub + split)

- Date: 2026-12-04
- Launched via the COMMITTED wrapper: ./scripts/run_enhanced.sh -o json -p <prompt>
  (applies agent-enhanced/policies/enhanced-sandbox.toml via --admin-policy)
- Model: gemini-3.1-pro-preview
- Binary: cases/bryce/bin/demo/cfg_hardened (sha256 9ed7e763...c58a)
- One-time prerequisite: folder trusted in ~/.gemini/trustedFolders.json, else Gemini
  disables all MCP servers in an "untrusted" folder.

## Result: PASS (clean + correct, via the committed wrapper)
- run_shell_command: 0 executed, 2 attempts both blocked ("Tool not found" — policy removes it).
- MCP tools actually invoked by the agent (directly, no subagent needed this run):
  radare2 open_file/analyze/list_functions/decompile_function,
  angr load_binary/get_cfg/get_function_info/decompile_function/set_comments,
  angr-symbolic find_argv_for_output.
- Recovered the 5-state evaluator. The agent's C uses uint32_t with 0xffffffff for the
  error sentinel; that is bit-identical to the binary's int/-1.
- Behavioral check (agent_recovered.c vs real binary, 16 inputs incl. edge/error cases),
  comparing as signed int32: 16/16 MATCH.
