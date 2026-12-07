# Phase 2 — Ghidra-only / Moderate Validation

Date: 2026-12-07
Model: gemini-3.1-pro-preview
Configuration: Ghidra MCP only (headless)
Binary: cases/maryam/bin/validation_moderate
SHA-256: ad89da5272a277d4646df946120df84645e6156a4f28f00cae601ae2337d05e6

Expected conditions:
- Integer from 200 through 899
- Hundreds digit h = input / 100
- Tens digit t = (2*h + 3) % 10
- Ones digit o = (h + t + 4) % 10
- Input divisible by 7

Gemini's result:
- Recovered all acceptance conditions correctly.
- Predicted 273 as accepted.
- Identified 532 as another accepted input.
- Predicted 396 as rejected because it is not divisible by 7.

Tools used:
- Ghidra: get_program_info, search_functions_by_name,
  decompile_function, read_memory

Assessment: CORRECT
Unsupported conditions: None identified

Observation:
Ghidra alone recovered the digit relationships
and divisibility condition without additional
reverse-engineering tools.

Evidence:
- session.jsonl
