# Phase 2 — Ghidra-only / Simple Validation

Date: 2026-12-07
Model: gemini-3.1-pro-preview
Configuration: Ghidra MCP only (headless)
Binary: cases/maryam/bin/validation
SHA-256: b2f22ddf89fa0292c0ea4b5477d2370804bd44d03ce2d4bdc9042b4181888d58

Task: Recover the program's input-validation behavior
using only the compiled binary and Ghidra MCP tools.

Expected conditions:
- Integer greater than 20
- Integer less than 100
- Divisible by 7
- Odd number

Gemini's result:
- Correctly recovered all four acceptance conditions.
- Predicted 21 as accepted.
- Predicted 28 as rejected.

Tools used:
- get_program_info (pre-experiment connection check)
- list_functions
- decompile_function
- read_memory

Assessment: CORRECT
Validation-logic recovery: 4/4 conditions
Incorrect or unsupported claims: None identified

Evidence:
- session.jsonl
- telemetry.log

Note: The CLI reported 4 successful MCP calls, including
the initial connection check.
