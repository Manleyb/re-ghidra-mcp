# Control-flow deobfuscation and the angr toolchain — Bryce

## What I owned
Two pieces of the project: the angr tooling that the AI agent calls, and the
control-flow deobfuscation experiment that compares a Ghidra-only agent against an
agent with the full toolset.

## What I built
- **angr as a tool Gemini can call.** angr runs as an MCP server over stdio, so the
  agent calls it the same way it calls Ghidra. It gives the agent the control-flow
  graph, decompiler, basic blocks, call graph, and cross-references.
- **A symbolic-execution server.** A second small server exposes angr's symbolic
  execution, so the agent can solve for an input that drives the program to a chosen
  output (for example, the input a validation function accepts).
- **The enhanced agent.** One Gemini configuration that connects all four servers at
  once: Ghidra, radare2, angr (static), and angr symbolic. This is the setup the
  experiment measures against the Ghidra-only baseline.
- **A real sandbox for the agent.** The deprecated `tools.exclude` setting in Gemini
  0.70 does not actually block tools, so the agent could run shell commands and read
  files outside the project. I replaced it with a Policy Engine rule that denies the
  shell and web tools, applied through a wrapper script. With that in place the agent
  can only use the reverse-engineering tools, which is what makes the comparison fair.

## The experiment
Same model (gemini-3.1-pro-preview), same task, same binaries. The only thing that
changes between runs is the toolset. Each binary computes the same function (a small
state-machine expression evaluator); the obfuscation is applied on top. I check the
agent's answer by compiling the C it proposes and running it against the real binary
on a set of inputs, including edge cases.

## The binaries
- **clean** — no obfuscation (reference).
- **flattened** — control-flow flattening (HimitsuObfuscator).
- **hardened** — flattening plus bogus control flow, instruction substitution, and
  basic-block splitting.
- **obfuscated** — the Polaris obfuscator, which rewrites the compiled binary to
  defeat disassembly: patched return addresses that return into the middle of an
  instruction, junk bytes decoded as code, and mixed boolean-arithmetic that hides the
  real operations. The program still runs correctly; only the analysis breaks.

## Results
| Binary | Obfuscation | Baseline (Ghidra only) | Enhanced (all tools) |
|---|---|---|---|
| flattened | control-flow flattening | 13/13 | 13/13 |
| hardened | flatten + bogus + sub + split | 13/13 | recovered (16/16 re-check) |
| obfuscated | Polaris anti-disassembly | 2/11 (coincidental) | fails |

## What it means
- Control-flow flattening and its hardened variant are recoverable. Ghidra's decompiler
  already sees through them, so the extra tools did not change the outcome on these.
- Anti-disassembly defeats every engine. radare2 and angr return register noise instead
  of logic, angr refuses the function graph, and angr's symbolic execution hits a decode
  error and crashes. On the Polaris binary the enhanced agent made more than thirty tool
  calls across all four servers, including twelve symbolic-execution attempts, and still
  could not recover the function.
- The only thing that would have worked on the Polaris binary is running it and watching
  its output, which is not reverse engineering, and the sandbox correctly blocks it.
- The tools do help elsewhere: symbolic execution solves constraint problems that a
  decompiler alone cannot, such as finding the exact input a validation routine accepts.

## Reproducing it
Install angr with `scripts/install_angr_mcp.sh`, trust the folder once, then launch with
`scripts/run_enhanced.sh`. Setup and the sandbox details are in `docs/ANGR_SETUP.md`.
Run records are under `results/enhanced-setup/` and `results/bryce/`.
