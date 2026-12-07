# Phase 2 — Full Enhanced / Simple Validation

Date: 2026-12-07
Model: gemini-3.1-pro-preview
Configuration: Ghidra + angr + angr-symbolic + radare2
Binary: cases/maryam/bin/validation
SHA-256: b2f22ddf89fa0292c0ea4b5477d2370804bd44d03ce2d4bdc9042b4181888d58

Expected conditions:
- Integer greater than 20
- Integer less than 100
- Divisible by 7
- Odd number

Gemini's result:
- Correctly recovered all four acceptance conditions.
- Predicted 35 as accepted.
- Predicted 28 as rejected.

Tools used:
- radare2: open_file, analyze, list_all_strings,
  decompile_function
- Ghidra: decompile_function
- angr: No calls observed
- angr-symbolic: No calls observed

Assessment: CORRECT
Validation-logic recovery: 4/4 conditions
Incorrect validation conditions: None identified

Observation:
The full enhanced agent recovered all conditions
using Ghidra and radare2. Although angr and
angr-symbolic were available, neither was called.

The baseline also recovered all conditions,
so no accuracy improvement was observed.

Evidence:
- session.jsonl
