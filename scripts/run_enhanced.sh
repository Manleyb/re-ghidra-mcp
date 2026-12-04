#!/usr/bin/env bash
# Launch the Phase 2 enhanced agent (all MCP tools) with the sandbox policy applied.
#
#   Interactive:  ./scripts/run_enhanced.sh
#   Headless:     ./scripts/run_enhanced.sh -p "analyze /path/to/binary ..."
#   (any extra args are forwarded to gemini)
#
# The sandbox policy (agent-enhanced/policies/enhanced-sandbox.toml) denies shell + web
# so the agent can only use the MCP RE servers. See that file for why tools.exclude
# is not enough on Gemini CLI 0.70+.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"

# Vertex AI env (your own credits). .env is git-ignored; copy .env.example and fill it in.
if [ -f "$ROOT/.env" ]; then set -a; . "$ROOT/.env"; set +a; fi

# r2mcp lives in ~/.local/bin
export PATH="$HOME/.local/bin:$PATH"

cd "$ROOT/agent-enhanced"
exec gemini \
  --admin-policy "policies/enhanced-sandbox.toml" \
  --approval-mode yolo \
  --skip-trust \
  "$@"
