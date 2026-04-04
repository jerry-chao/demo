#!/usr/bin/env sh
set -eu

BIN_PATH="./bin/interactive_trader"
TS="$(date +"%Y%m%d_%H%M%S")"
OUT_FILE="ArgusReport_${TS}.dat"

if [ ! -f "$BIN_PATH" ]; then
  echo "error: binary not found: $BIN_PATH"
  exit 1
fi

sha256sum "$BIN_PATH" > "$OUT_FILE"
echo "generated: $OUT_FILE"