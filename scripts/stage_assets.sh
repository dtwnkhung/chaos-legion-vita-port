#!/usr/bin/env bash
set -euo pipefail

# Host-side asset staging wrapper for Chaos Legion Vita (ux0:data/chaos_legion/).
# Usage: ./scripts/stage_assets.sh <path_to_pc_chaos_legion> [output_dir]

SRC_DIR="${1:-../Chaos_Legion}"
OUT_DIR="${2:-./vita_data_staging}"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

python3 "$SCRIPT_DIR/../tools/prepare_data.py" --src "$SRC_DIR" --out "$OUT_DIR"
