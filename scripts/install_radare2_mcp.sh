#!/usr/bin/env bash
set -euo pipefail

export PATH="$HOME/.local/bin:$PATH"
SOURCE="$HOME/tools/radare2"

if ! command -v r2 >/dev/null 2>&1; then
    echo "Installing radare2..."
    mkdir -p "$HOME/tools"
    git clone --depth 1 https://github.com/radareorg/radare2.git "$SOURCE"
    cd "$SOURCE"
    ./sys/user.sh
fi

export PATH="$HOME/.local/bin:$PATH"

echo "Installing/rebuilding r2mcp..."
r2pm -Uci r2mcp

echo "Checking installation..."
r2 -v | head -n 1
r2pm -l | grep '^r2mcp$'
test -x "$HOME/.local/share/radare2/prefix/bin/r2mcp"

echo "radare2 MCP installation complete!"
