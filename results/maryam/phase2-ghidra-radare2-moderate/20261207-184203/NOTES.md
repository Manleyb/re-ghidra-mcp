# Phase 2 — Ghidra + radare2 / Moderate Validation

Date: 2026-12-07
Model: gemini-3.1-pro-preview
Configuration: Ghidra MCP + radare2 MCP
Binary: cases/maryam/bin/validation_moderate
SHA-256: ad89da5272a277d4646df946120df84645e6156a4f28f00cae601ae2337d05e6

Expected conditions:
- Integer from 200 through 899
- Tens digit t = (2*h + 3) % 10
- Ones digit o = (h + t + 4) % 10
- Input divisible by 7

Gemini's result:
- Correctly recovered all validation conditions.
- Predicted 273 as accepted.
- Identified 532 as another accepted input.
- Predicted 274 as rejected because it fails
  the ones-digit condition.

Tools used:
- radare2: open_file, analyze, list_functions,
  decompile_function, show_function_graph
- Ghidra: No calls observed

Assessment: CORRECT
Validation-logic recovery: All conditions recovered
Incorrect or unsupported claims: None identified

Observation:
Both Ghidra and radare2 were available, but
Gemini used only radare2 during the analysis.
It recovered the digit relationships and
divisibility check from the binary.

Evidence:
- session.jsonl
