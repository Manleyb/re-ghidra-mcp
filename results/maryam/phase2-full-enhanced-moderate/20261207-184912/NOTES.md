# Phase 2 — Full Enhanced / Moderate Validation

Date: 2026-12-07
Model: gemini-3.1-pro-preview
Configuration: Ghidra + angr + angr-symbolic + radare2
Binary: cases/maryam/bin/validation_moderate
SHA-256: ad89da5272a277d4646df946120df84645e6156a4f28f00cae601ae2337d05e6

Expected conditions:
- Integer from 200 through 899
- Tens digit t = (2*h + 3) % 10
- Ones digit o = (h + t + 4) % 10
- Input divisible by 7

Gemini's result:
- Recovered all validation conditions correctly.
- Found accepted input 532 using symbolic execution.
- Identified 273 as another accepted input.
- Predicted 396 as rejected.

Tools used:
- angr: load_binary, get_cfg, list_functions,
  decompile_function
- radare2: open_file, analyze, list_all_strings,
  decompile_function
- angr-symbolic: find_stdin_for_output
- Ghidra: No calls observed

Assessment: CORRECT
Validation-logic recovery: All conditions recovered
Incorrect or unsupported claims: None identified

Observation:
The full enhanced configuration successfully used
both static analysis and symbolic execution.
The angr-symbolic solver returned stdin_bytes "532",
which satisfies all validation conditions.

Ghidra was available but was not called.
The baseline had already recovered all conditions,
so no accuracy improvement was observed.

Evidence:
- session.jsonl
