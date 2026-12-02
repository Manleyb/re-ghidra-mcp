# Controlled A/B — control-flow flattened binary (Bryce)

Same binary (cases/bryce/bin/demo/cfg_flattened), same task, same model
(gemini-3.1-pro-preview). Only the toolset differs.

## Baseline — Ghidra MCP ONLY (this run)
- Ghidra run headless on the flattened binary (same decompiler as the GUI baseline).
- 10 tool calls: get_program_info, search_functions_by_name x2, decompile_function_by_address x3.
- Recovered the full state machine (streak/multiplier, '*', '-', '#', abs, %1000).
- Verification: 13/13 exact (returned signed long, so error case = -1 correctly).

## Enhanced — angr + radare2 + symbolic (results/enhanced-setup/*-cfg-flattened)
- 37 tool calls across angr static, angr-symbolic, radare2.
- Also recovered the full logic: 13/13 (3 differ only by unsigned display of -1).

## Finding (honest)
On the FLATTENED binary the added tools gave NO measurable benefit: Ghidra's decompiler
already restructures control-flow flattening into a readable while/switch, so the baseline
recovers the logic on its own.

Where the baseline actually FAILED was the Polaris instruction-level binary
(cases/bryce/bin/cfg_case): junk code, patched return addresses, and an unliftable
instruction broke Ghidra's decompiler -> baseline scored 2/11 (see
results/bryce/cfg-case/20261123-164047-pro-preview/). The enhanced agent has NOT yet been
run on that Polaris binary; that is the comparison most likely to show a tool benefit.

Takeaway: tool benefit depends on the obfuscation type. Control-flow flattening is handled
by the decompiler; instruction-level/anti-disassembly obfuscation is where tools may matter.
