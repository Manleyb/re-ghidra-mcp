# Phase 2 enhanced-agent verification — angr MCP

- Date: 2026-12-01
- Config: agent-enhanced/.gemini/settings.json (ghidra + radare2 + angr, all Connected)
- Model: gemini-3.1-pro-preview
- Goal: confirm the enhanced agent can actually INVOKE angr (doc 04 checkpoint:
  "Gemini must actually call the additional tool and receive a usable result").

## Result: PASS
- Binary: cases/bryce/bin/demo/cfg_flattened (control-flow flattened)
- angr tool calls (4): mcp_angr_load_binary, mcp_angr_get_cfg,
  mcp_angr_list_functions, mcp_angr_get_function_info
- angr reported: evaluate has 141 basic blocks (consistent with heavy flattening).
- Evidence: prompt.txt, response.json (full stats + tool-call trace).

## Notes
- /mcp list from agent-enhanced shows all three servers Connected:
  ghidra, radare2 (6.2.7 / r2mcp), angr (official angr.mcp, stdio, 20 tools).
- Baseline (agent/, Ghidra-only) left untouched for the comparison.
