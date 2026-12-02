# Phase 2 enhanced-agent test — control-flow flattened binary (Bryce)

- Date: 2026-12-01
- Agent: enhanced (agent-enhanced), model gemini-3.1-pro-preview
- Tools available: ghidra + radare2 + angr (static) + angr-symbolic. Ghidra GUI was not
  running, so this run used radare2 + angr static + angr symbolic (all path-based).
- Binary: cases/bryce/bin/demo/cfg_flattened (control-flow FLATTENED, HimitsuObfuscator -fla)

## Result: SUCCESS (near-exact recovery)
- 37 tool calls, incl. mcp_angr_decompile_function x3, mcp_angr_get_cfg x2,
  mcp_angr-symbolic_find_argv_for_output x5, mcp_radare2_decompile_function x2, radare2 analyze.
- Proposed C matches the real function on 10/13 inputs exactly.
- The other 3 are the ERROR case: agent returns 0xffffffff, which is bit-identical to the
  real int -1 (it typed evaluate as unsigned, so it prints 4294967295). As signed int: 13/13.
- It recovered the full semantics the baseline missed: growing streak weight
  (weight+1)*(digit), '*' doubles, '-' subtracts next digit, '#...#' comment, abs, % 1000.

## Comparison to Phase 1 baseline (Bryce)
- Baseline (Ghidra MCP only, on the Polaris instruction-level binary): PARTIAL, 2/11, both
  coincidental, proposed a plain calculator (wrong logic).
- Enhanced (angr + radare2 + symbolic, on the flattened binary): correct state machine,
  13/13 (3 differ only by unsigned-vs-signed display of -1).
- Caveat: the two runs used different obfuscated binaries (Polaris vs flattened), so this is
  a strong demonstration, not a perfectly controlled A/B. For a rigorous comparison, run the
  baseline (Ghidra-only) agent on this same flattened binary too.

## Files
- prompt.txt, response.json/.md, agent_proposed_evaluate.c, verification.txt
