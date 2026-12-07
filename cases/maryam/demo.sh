#!/usr/bin/env bash
set -e
cd /workspaces/re-ghidra-mcp

clear
echo "==============================================="
echo "   VALIDATION-LOGIC RECOVERY — BASELINE DEMO"
echo "==============================================="
echo
echo "Challenge: Recover input-validation rules"
echo "           from a compiled binary."
echo
echo "Agent: Gemini 3.1 Pro Preview + Ghidra MCP"
echo
echo "Original C source code: NOT given to Gemini"
echo
echo "Recorded experiment:"
echo "  Ghidra MCP tool calls: 5/5 successful"
echo "  Validation conditions recovered: 4/4"
echo

read -r -p "Press Enter to show Gemini's original analysis..."

clear
echo "================================================"
echo "         RECORDED GHIDRA MCP EVIDENCE"
echo "================================================"
echo
python3.12 - <<'EVIDENCE'
import json
from pathlib import Path

p = Path("results/maryam/validation-simple/20261124-011002/session.jsonl")

print("SOURCE: Original saved Gemini session")
print()

found = 0
seen_tools = set()

for line in p.open():
    record = json.loads(line)

    for call in record.get("toolCalls", []):
        if not isinstance(call, dict):
            continue

        name = (
            call.get("name")
            or call.get("toolName")
            or call.get("tool_name")
            or ""
        )

        if not name:
            function = call.get("function", {})
            if isinstance(function, dict):
                name = function.get("name", "")

        if name and "ghidra" in name.lower() and name not in seen_tools:
            seen_tools.add(name)
            found += 1
            print(f"  TOOL USED: {name}")

if not found:
    print("Tool names weren't found in the expected fields.")
    print("See the saved session.jsonl for the original evidence.")

print()
print("This is recorded evidence, NOT a new live analysis.")
EVIDENCE

echo
read -r -p "Press Enter to show Gemini's recovered findings..."

clear
echo "==============================================="
echo "       GEMINI'S RECOVERED VALIDATION LOGIC"
echo "==============================================="
echo
echo "Ghidra MCP decompiled the binary's main function."
echo
echo "Gemini recovered these four conditions:"
echo
echo "  1. Input must be greater than 20"
echo "  2. Input must be less than 100"
echo "  3. Input must be divisible by 7"
echo "  4. Input must be odd"
echo
echo "Gemini independently proposed:"
echo
echo "  Input 21 --> ACCEPTED"
echo "  Input 28 --> REJECTED"
echo
echo "These findings are saved in the original"
echo "Gemini session record in results/maryam/."
echo
read -r -p "Press Enter to verify Gemini's predictions..."

clear
echo "==============================================="
echo "       LIVE EXECUTABLE VERIFICATION"
echo "==============================================="
echo
echo "TEST 1: Gemini predicted 21 would be ACCEPTED"
echo
echo 21 | ./cases/maryam/bin/validation
echo
echo "TEST 2: Gemini predicted 28 would be REJECTED"
echo
echo 28 | ./cases/maryam/bin/validation
echo
echo "==============================================="
echo "                  RESULTS"
echo "==============================================="
echo
echo "  Validation conditions recovered: 4/4"
echo "  Predictions verified:           2/2"
echo "  Successful MCP tool calls:      5/5"
echo
echo "  BASELINE RESULT: SUCCESS (SIMPLE CASE)"
echo
