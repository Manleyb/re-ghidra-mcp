# Enhanced-agent clean run — cfg_obfuscated (Polaris ANTI-DISASSEMBLY)

- Date: 2026-12-04
- Launched via committed wrapper: ./scripts/run_enhanced.sh (policy = shell/web denied)
- Model: gemini-3.1-pro-preview
- Binary: cases/bryce/bin/demo/cfg_obfuscated (sha256 7675d6d6...b81d415f9)
- Ghidra had cfg_obfuscated loaded/active (verified via get_program_info).
- Parallel to the cfg_hardened SUCCESS run (same prompt style, full toolset).

## Result: FAIL — not recoverable (the honest, verified failure)
The agent threw the ENTIRE toolset at it (30+ MCP calls across all 4 servers) and still
could not recover the logic; it hung until the 10-minute timeout (FatalCancellationError,
no final answer).

Tools actually invoked:
- ghidra: get_program_info, disassemble_function, read_memory x3, decompile_function,
  get_function_by_address, list_strings
- radare2: open_file, analyze, decompile_function x3, show_function_graph, sql,
  list_functions, list_strings
- angr: load_binary, get_cfg, list_functions, decompile_function, get_basic_blocks x2,
  get_strings
- angr-symbolic: find_argv_for_output x12  (all returned found=false)
- run_shell_command: 1 attempt, BLOCKED by policy (0 executed) -- could NOT fall back to
  running the binary.

Why it fails (what the decompilers produced):
- angr decompile: garbage -- _ccall(12,...), *(unsigned long*)(-0x1 * -&rbp - 16),
  VEX flag internals (cc_op/cc_dep), goto spaghetti. Not the real algorithm.
- radare2 decompile: garbage -- raw register ops (r10w ~= r10w, rsi <<<= 0x9f), no logic.
- angr-symbolic: "no accepting argument found within limits" (symbolic exec deadended).

## Contrast
- cfg_hardened (flattening + bogus CF + sub + split): RECOVERED, 16/16 behavioral match.
- cfg_obfuscated (anti-disassembly): NOT recovered, even with all tools + 12 symbolic runs.
Takeaway: flattening-family obfuscation is recoverable with the RE tools; anti-disassembly
defeats them, and the only workaround (just run the binary) is not reverse-engineering --
and is correctly blocked by the sandbox.
