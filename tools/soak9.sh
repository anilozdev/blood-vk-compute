#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$HOME/.blood/toolchains/v0.0.26/blood}"
RADV_ICD="${RADV_ICD:-/usr/share/vulkan/icd.d/radeon_icd.json}"
mkdir -p /tmp/gate9
echo "== SOAK 9 (RX 9070 XT, 3600 s) =="
VK_DRIVER_FILES="$RADV_ICD" timeout 3650 "$BLOOD" test --engine native --timeout 3700 --show-output -k "gate9 soak rx9070xt" > /tmp/gate9/soak_rx9070xt.txt 2>&1
rc=$?
echo "soak rc=$rc"
tail -5 /tmp/gate9/soak_rx9070xt.txt
if [ "$rc" -ne 0 ]; then
  echo "SOAK 9: FAIL"; exit 1
fi
echo "SOAK 9: PASS" | tee -a /tmp/gate9/soak_rx9070xt.txt
