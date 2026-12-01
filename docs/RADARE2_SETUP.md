# Phase 2 — radare2 MCP Setup

Prepared by Maryam Ashraf.

## Purpose
Add radare2 MCP to Gemini alongside Ghidra MCP for Phase 2.

## 1. Install

On Ubuntu or GitHub Codespaces, from the repository root:

    ./scripts/install_radare2_mcp.sh

The installation script places radare2 under ~/tools/radare2
so it survives Codespace restarts.

## 2. Configure Gemini

Add the following entry inside the mcpServers object
of the enhanced Gemini settings.json:

    "radare2": {
      "command": "r2pm",
      "args": ["-r", "r2mcp"]
    }

Do not replace the existing Ghidra MCP configuration.

Before launching Gemini:

    export PATH="$HOME/.local/bin:$PATH"

Launch Gemini from the enhanced-agent directory and run:

    /mcp list

Confirm radare2 shows Ready.

Note: The copied Phase 1 telemetry configuration caused
Gemini to exit on our setup. Removing that telemetry
section from the enhanced settings resolved the issue.

## 3. Verification

Use the existing test binary:

    cases/maryam/bin/validation

Ask Gemini to use only radare2 MCP to open the binary,
analyze it, list its functions, and identify main.

## Verified Results — November 30, 2026

Environment: GitHub Codespaces, Linux x86_64
radare2: 6.2.7
r2mcp: 1.9.0
Gemini CLI: 0.71.1
Model: gemini-3.1-pro-preview

Ghidra MCP: Ready, 28 tools
radare2 MCP: Ready, 32 tools and 4 prompts

Functional test:
- Opened validation binary successfully
- Completed radare2 analysis
- Identified 13 functions
- Located main at 0x000011a9
- Completed 4 successful radare2 MCP calls

## Team Usage

Each teammate runs the installation script in their
own Ubuntu environment and adds the MCP configuration.

Bryce can integrate this setup with angr for Phase 2.

Keep the original Phase 1 baseline configuration separate.
Do not commit personal credentials or local settings.
