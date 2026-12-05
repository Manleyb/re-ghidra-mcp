# Control-flow deobfuscation and the angr toolchain (Bryce)

## My part
I handled two parts of the project. The first was wiring angr into the AI agent as a
tool it can call. The second was the control-flow deobfuscation experiment, which
compares a Ghidra-only agent against an agent that also has radare2 and angr.

## What I built
angr now runs as an MCP server over stdio, so the agent calls it the same way it calls
Ghidra. That gives the agent the control-flow graph, the decompiler, basic blocks, the
call graph, and cross-references. I wrote a second small server for angr's symbolic
execution, which lets the agent solve for an input that drives the program to a chosen
output, for example the input a validation function accepts.

The enhanced agent is one Gemini configuration that connects all four servers at once:
Ghidra, radare2, angr, and the symbolic server. That is the setup I measure against the
Ghidra-only baseline.

While building it I found that the agent was not actually sandboxed. Gemini 0.70's
`tools.exclude` setting is deprecated and does not block anything, so the agent could run
shell commands and read files outside the project. I replaced it with a Policy Engine
rule that denies the shell and web tools, and I apply it through a wrapper script. Now
the agent can only use the reverse-engineering tools, which is what makes the comparison
fair. In one run I watched it try to run `echo "hello"` and get blocked.

## The experiment
Same model (gemini-3.1-pro-preview), same task, same binaries. The only thing that
changes between runs is the toolset. Each binary computes the same function, a small
state machine that evaluates an expression string. The obfuscation is layered on top of
that. I check the agent's answer by compiling the C it proposes and running it against
the real binary on a batch of inputs, including the edge cases.

## The binaries
There are four builds of the same program. One is clean, with no obfuscation. One is
flattened with control-flow flattening. One is hardened with flattening plus bogus
control flow, instruction substitution, and basic-block splitting. The last one is run
through the Polaris obfuscator, which attacks the disassembler itself. Polaris patches
return addresses so a function returns into the middle of an instruction, inserts junk
bytes that get decoded as code, and rewrites simple operations as long boolean-arithmetic
chains. The program still runs and prints the same answers as the clean build. Only the
analysis breaks.

## Results
| Binary | Obfuscation | Baseline (Ghidra only) | Enhanced (all tools) |
|---|---|---|---|
| flattened | control-flow flattening | 13/13 | 13/13 |
| hardened | flatten + bogus + sub + split | 13/13 | recovered (16/16 re-check) |
| obfuscated | Polaris anti-disassembly | 2/11 (coincidental) | fails |

## What I found
Control-flow flattening and the hardened build are both recoverable. Ghidra's decompiler
already sees through them, so adding radare2 and angr did not change the result on those.
Anti-disassembly is a different story. radare2 and angr return register noise instead of
logic, angr refuses the function graph, and its symbolic execution hits a decode error
and crashes. On the Polaris binary the enhanced agent made more than thirty tool calls
across all four servers, including twelve symbolic-execution attempts, and still could
not recover the function. The only approach that would have worked is running the binary
and watching its output, which is not reverse engineering, and the sandbox blocks it.

The extra tools still earn their place elsewhere. Symbolic execution solves constraint
problems a decompiler cannot, such as finding the exact input that a validation routine
accepts.

## Running it
Install angr with `scripts/install_angr_mcp.sh`, trust the folder once, then launch with
`scripts/run_enhanced.sh`. The setup and the sandbox details are in `docs/ANGR_SETUP.md`.
Run records are under `results/enhanced-setup/` and `results/bryce/`.
