# Phase 2 — Function Identification and Semantic Recovery: Scoring Review

## Method
Three Gemini 3.1 Pro Preview configurations (A: Ghidra MCP only; B: Ghidra MCP + angr; C: Ghidra MCP + radare2) analyzed each of two stripped ELF binaries with the same prompt. Each response was compared with source-level ground truth using five criteria. Correct = 2, partially correct = 1, incorrect or absent = 0 (maximum 10). This rubric is an analyst-assigned ordinal score, not a validated accuracy percentage.

## Ground truth
**Case 1** `assess_login_risk(failed_attempts, minutes_since_failure, trusted_device)`: -1 for negative first/second argument or nonboolean third; 2 for attempts >=5 or 3–4 attempts with minutes <=10; 1 for remaining cases with attempts >=2 and untrusted device; 0 otherwise.

**Case 2** `evaluate_account_recovery(failed_checks, elapsed, known_device, alert_flag)`: -1 for negative first/second argument or nonboolean flags; score +4 for failed_checks >=4, else +2 for >=2; +2 for elapsed <10, else +1 for <30; +2 for unknown device, +3 for alert flag. Immediate return 2 for alert_flag=1 and failed_checks>=2; otherwise 2 if score>=7, 1 if >=3, 0 otherwise.

## Scores

| Run | Function | Parameters | Decision logic | Returns | Semantic purpose | Total |
|---|---:|---:|---:|---:|---:|---:|
| case01 A-ghidra | 2 | 2 | 2 | 2 | 1 | **9/10** |
| case01 B-angr | 2 | 2 | 2 | 2 | 1 | **9/10** |
| case01 C-radare2 | 2 | 2 | 2 | 2 | 1 | **9/10** |
| case02 A-ghidra | 2 | 2 | 2 | 2 | 1 | **9/10** |
| case02 B-angr | 2 | 2 | 2 | 2 | 1 | **9/10** |
| case02 C-radare2 | 2 | 2 | 2 | 2 | 1 | **9/10** |

## Interpretation and deductions
- **Case 1 A/B/C:** All locate `FUN_001011c9`, correctly characterize three parameters, validation, both decision thresholds, and four return categories. Semantic meaning remains generic (decision-tree, state classification, or business rules); none identifies login-risk evaluation or the original input roles. Each earns 1/2 for semantic purpose.
- **Case 2 A/B/C:** All locate `FUN_001011c9`, correctly characterize four parameters, complete additive risk-scoring thresholds, the alert/failed-check override, and return categories. Each correctly infers a *risk assessment* but not the exact *account recovery* purpose or all domain-specific input roles. Each earns 1/2 for semantic purpose. **This is more specific than Case 1**, despite identical rubric scores.
- The scores do not prove that the three configurations are equivalent. Six runs and two binaries are insufficient for statistical generalization. No variation between score totals means a comparative accuracy improvement was not observed under this rubric.

## Verified MCP invocations (unique IDs, successful calls only)

| Run | Ghidra MCP | angr | radare2 |
|---|---:|---:|---:|
| case01 A-ghidra | 7 | 0 | 0 |
| case01 B-angr | 6 | 0 | 0 |
| case01 C-radare2 | 8 | 0 | 0 |
| case02 A-ghidra | 6 | 0 | 0 |
| case02 B-angr | 6 | 0 | 0 |
| case02 C-radare2 | 5 | 0 | 0 |

**Totals:** 38 successful Ghidra MCP calls; 0 angr; 0 radare2. Case 1 A also recorded one failed, unprefixed `decompile_function_by_address` attempt and three successful non-analysis `update_topic` calls; those are not counted as successful Ghidra MCP calls. Gemini's enhanced configurations offered extra tools but did not actually invoke them, so no performance benefit can be attributed to angr or radare2.

## Practical notes
- A 9/10 score is 90% of the **rubric points**, not 90% behavioral correctness or model accuracy.
- The proposed names and comments are often useful but generic; exact original names cannot be inferred from stripped code alone without context.
- Evidence consists of six saved Gemini session records, `scoring_review.txt` containing final responses, and source-level ground truth. Preserve original logs and hashes.
- Duration and token/cost comparisons are not included because they have not been independently verified.
