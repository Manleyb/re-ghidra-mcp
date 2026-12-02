#!/usr/bin/env bash
# Install the angr MCP server in an isolated venv for the Phase 2 enhanced agent.
# No sudo. angr is large (z3/claripy/pyvex); allow several minutes.
set -euo pipefail

VENV="$HOME/tools/angr-venv"

# virtualenv bundles its own pip (this box has no ensurepip)
if [ ! -x "$HOME/.local/bin/virtualenv" ]; then
  pip3 install --user virtualenv
fi

if [ ! -x "$VENV/bin/python" ]; then
  "$HOME/.local/bin/virtualenv" "$VENV"
fi

echo "Installing angr + fastmcp (this takes a few minutes)..."
"$VENV/bin/pip" install -q angr fastmcp

echo "Verifying angr.mcp server..."
"$VENV/bin/python" -c "import angr, angr.mcp; print('angr', angr.__version__, '+ angr.mcp OK')" 2>&1 | grep -v -i unicorn
echo "angr MCP command for settings.json:"
echo "  $VENV/bin/python -m angr.mcp   (stdio transport by default)"
echo "angr MCP installation complete."
