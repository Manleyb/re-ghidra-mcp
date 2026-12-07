# Phase 2 — Ghidra + angr / Simple Validation

Date: 2026-12-07
Model: gemini-3.1-pro-preview
Configuration: Ghidra MCP + angr MCP + angr-symbolic MCP
Binary: cases/maryam/bin/validation

Expected conditions:
- Integer greater than 20
- Integer less than 100
- Divisible by 7
- Odd number

Gemini's result:
- Recovered all four conditions correctly.
- Found accepted input 35 using angr symbolic execution.
- Predicted 28 as rejected.

Tools used:
- angr: load_binary, get_cfg, get_strings,
  list_functions, decompile_function
- angr-symbolic: find_stdin_for_output
- Ghidra: No calls observed in the experiment

Assessment: CORRECT
Validation-logic recovery: 4/4 conditions
Incorrect or unsupported claims: None identified

Observation:
Ghidra and angr were available, but Gemini used
only angr-related tools. Symbolic execution found
the accepted input 35.
