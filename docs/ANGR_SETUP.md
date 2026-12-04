# Phase 2 — angr MCP Setup

Prepared by Bryce. Pairs with `docs/RADARE2_SETUP.md`.

## Purpose
Give the Phase 2 **enhanced** agent access to angr alongside Ghidra MCP and radare2 MCP,
so Gemini can actually *call* angr (not just run it in a terminal). Uses angr's own
official MCP server (`python -m angr.mcp`).

Keep the Phase 1 baseline (`agent/`, Ghidra-only) untouched for the comparison.

## 1. Install

From the repository root:

    ./scripts/install_angr_mcp.sh

This creates an isolated venv at `~/tools/angr-venv` (survives Codespace restarts) and
installs `angr` + `fastmcp`. No sudo. Allow a few minutes (z3/claripy/pyvex).

## 2. Configure Gemini (enhanced agent — all tools together)

The enhanced config lives in `agent-enhanced/.gemini/settings.json`. Its `mcpServers`
object holds all three servers so the model sees every tool in one session:

    "mcpServers": {
      "ghidra":  { "command": "${HOME}/ghidramcp/venv/bin/ghidra-mcp",
                   "args": ["--ghidra-server", "http://127.0.0.1:8080/"] },
      "radare2": { "command": "r2pm", "args": ["-r", "r2mcp"] },
      "angr":    { "command": "${HOME}/tools/angr-venv/bin/python",
                   "args": ["-m", "angr.mcp"] },
    "angr-symbolic": { "command": "${HOME}/tools/angr-venv/bin/python",
                   "args": ["../scripts/angr_symbolic_mcp.py"] }
    }

### Full angr toolchain = two servers
The official `angr.mcp` is **static only** (CFG, decompiler, basic blocks, call graph).
angr's headline capability — **symbolic execution** — is added by the small custom server
`scripts/angr_symbolic_mcp.py` (same venv; uses angr + fastmcp). Together they give the
agent the full toolchain.

Symbolic tools:
- `find_stdin_for_output(binary_path, success, fail="")` — solve for the STDIN that makes
  the program print `success` (e.g. "Accepted"), pruning states that print `fail`.
- `find_argv_for_output(binary_path, success, fail="", arg_len=16)` — same, for argv[1].

Verified: on `cases/maryam/bin/validation` (accept if n is an odd multiple of 7 in 20..100),
`find_stdin_for_output(..., "Accepted", "Rejected")` returns `77`, which the binary accepts.

Notes:
- angr's MCP server defaults to **stdio**, which is what Gemini CLI needs — no port.
- The `telemetry` block from the Phase 1 config is intentionally left out (it made the
  enhanced Gemini exit on some setups; see RADARE2_SETUP.md). Tool-call evidence instead
  comes from the saved session record and `--output-format json`.
- radare2 MCP (`r2mcp`) needs radare2 **6.2.6+**. If `r2 -v` is older, rebuild it
  user-locally: `git clone --depth 1 https://github.com/radareorg/radare2 ~/tools/radare2
  && ~/tools/radare2/sys/user.sh`, then `r2pm -Uci r2mcp`.

Launch with the wrapper (sets PATH + env, applies the sandbox policy, runs from
`agent-enhanced/`):

    ./scripts/run_enhanced.sh              # interactive
    ./scripts/run_enhanced.sh -p "..."     # headless / scripted

Then run `/mcp list` and confirm all four show Ready.

### Sandbox policy (important)
On Gemini CLI 0.70+ the `tools.exclude` list in settings.json is **deprecated and does
not actually restrict tools** — `run_shell_command` still runs and can escape the
workspace. The real mechanism is the **Policy Engine**. `scripts/run_enhanced.sh` passes
`agent-enhanced/policies/enhanced-sandbox.toml` via `--admin-policy`, which **denies shell
and web tools** so the agent can only use the MCP RE servers. This is per-invocation
(no global change to your machine). Verified: in a clean run the agent made **0**
`run_shell_command` calls and recovered a flattened+hardened binary using only radare2 +
angr (behavioral check: 16/16 inputs matched the real binary).

If you launch `gemini` directly instead of the wrapper, add
`--admin-policy policies/enhanced-sandbox.toml` yourself, or the shell tool is live.

### One-time: trust the folder
If Gemini's folder-trust feature is on, it **disables all MCP servers in an untrusted
folder** (`/mcp list` shows them as "Disabled"). The first interactive launch shows a
trust dialog — pick **"Trust folder"**. For headless/scripted use you can instead write
the decision directly (the wrapper's `--skip-trust` is only per-session and races in
headless mode):

    mkdir -p ~/.gemini
    printf '{\n  "%s/agent-enhanced": "TRUST_FOLDER"\n}\n' "$(git rev-parse --show-toplevel)" \
      > ~/.gemini/trustedFolders.json

After that, `./scripts/run_enhanced.sh` reliably connects ghidra + radare2 + angr +
angr-symbolic. Verified clean run: cfg_hardened, 0 shell calls, full MCP toolchain,
16/16 behavioral match (results/enhanced-setup/*-cfg-hardened-wrappertest/).

## 3. angr MCP tools (20)
load_binary, list_projects, close_project, list_functions, get_function_info,
find_functions_by_pattern, get_cfg, get_basic_blocks, get_callgraph, get_xrefs,
decompile_function, get_decompilation_flavor, set_decompilation_flavor,
recover_calling_conventions, get_strings, get_imports, get_exports, rename, ...

angr works on a **binary path** (it loads the ELF itself). Point it at the case binary,
e.g. `cases/bryce/bin/cfg_case` or `cases/maryam/bin/validation`.

## 4. Verification
- `/mcp list` shows ghidra, radare2, angr all Ready.
- Ask the agent (enhanced) to use **angr** to load a case binary, build its CFG, and
  decompile the target function; save the tool-call log + screenshot to `results/`.
- Good first target: a case where Ghidra's decompiler struggled, to see if angr's view helps.

## Known issues
- `unicorn support disabled` warning on angr import is harmless.
- radare2 < 6.2.6 fails to build r2mcp with "6.2.6 or newer is required" — update radare2.
- Large combined toolset (Ghidra ~30 + radare2 ~32 + angr 20 = ~80 tools): if the model
  gets slow at picking tools, trim each server with `includeTools`/`excludeTools`.
