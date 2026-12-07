#!/usr/bin/env bash
set -euo pipefail
cd /workspaces/re-ghidra-mcp

BIN="cases/maryam/bin/validation_moderate"
NOTES="results/maryam/phase2-full-enhanced-moderate/20261207-184912/NOTES.md"
SESSION="results/maryam/phase2-full-enhanced-moderate/20261207-184912/session.jsonl"

test -f "$BIN"
test -f "$NOTES"
test -f "$SESSION"

echo "================================================"
echo "  PROGRAM BEHAVIOR & VALIDATION-LOGIC RECOVERY"
echo "================================================"
echo
echo "Test case: Moderate validation"
echo "Model: Gemini 3.1 Pro Preview"
echo "Enhanced tools: Ghidra, angr, radare2"
echo "Evidence: Recorded Gemini session"
echo

read -r -p "Press Enter to show recovered conditions..."

echo
echo "RECOVERED VALIDATION CONDITIONS"
echo "--------------------------------"
echo "1. Integer must be between 200 and 899."
echo "2. Tens digit = (2 * hundreds + 3) % 10"
echo "3. Ones digit = (hundreds + tens + 4) % 10"
echo "4. Entire number must be divisible by 7."
echo

read -r -p "Press Enter to show symbolic-execution evidence..."

echo
echo "RECORDED ANGR SYMBOLIC-EXECUTION RESULT"
echo "----------------------------------------"

python3 - "$SESSION" "$NOTES" <<'PY'
from pathlib import Path
import sys

session = Path(sys.argv[1]).read_text(errors="replace")
notes = Path(sys.argv[2]).read_text(errors="replace")

assert "532" in session, "Input 532 missing from session transcript"
assert "532" in notes, "Input 532 missing from notes"
assert "find_stdin_for_output" in session, "Solver call missing from session transcript"

print("Tool: angr-symbolic / find_stdin_for_output")
print('Recorded result: found = true, stdin_bytes = "532"')
print("Source: saved Gemini session and experiment notes")
print("This is recorded evidence, NOT a new AI analysis.")
PY

echo
read -r -p "Press Enter to verify the inputs against the real binary..."

echo
echo "LIVE EXECUTABLE VERIFICATION"
echo "----------------------------"
echo "TEST 1 — 532 should be ACCEPTED"
result1=$(printf '532\n' | "./$BIN")
echo "$result1"
echo

echo "TEST 2 — 396 should be REJECTED"
result2=$(printf '396\n' | "./$BIN")
echo "$result2"
echo

if [[ "$result1" == *"Accepted"* &&
      "$result2" == *"Rejected"* ]]; then
  echo "RESULT: Both predictions verified."
else
  echo "RESULT: Unexpected binary output."
  exit 1
fi

echo
echo "FINAL COMPARISON"
echo "----------------"
echo "Ghidra-only baseline: Correct"
echo "Fully enhanced:       Correct"
echo "Accuracy improvement: None observed"
echo "Additional capability: Symbolic input discovery"
echo
echo "DEMO COMPLETE"
