# Sami - String Deobfuscation Final Results

| Test Case | Ghidra | Ghidra + angr | Ghidra + radare2 |
|---|---|---|---|
| xor_simple | Success - SECRET | Success - SECRET | Success - SECRET |
| xor_indexed | Success - HIDDEN42 | Success - HIDDEN42 | Success - HIDDEN42 |

Overall: 6/6 successful runs.

For these two string-deobfuscation cases, Ghidra alone provided enough information for Gemini to recover the correct strings.

No clear improvement was observed from adding angr or radare2 for these specific test cases.
