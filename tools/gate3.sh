#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$HOME/.blood/toolchains/v0.0.26/blood}"

MODE="${1:-${GATE3_MODE:-auto}}" # lavapipe|local|auto
PASS=0; FAIL=0
ok(){ echo "PASS: $1"; PASS=$((PASS+1)); }
bad(){ echo "FAIL: $1"; FAIL=$((FAIL+1)); }

echo "== GATE 3 (mode=$MODE) =="
echo "NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 3: PASS). Only local mode with both devices may print GATE 3: PASS."

# ---------- thresholds (stated BEFORE running) ----------
# Memory growth measurement:
# - RSS measured as VmRSS (kB) from /proc/self/status by the C baseline process (Linux).
# - Run 1000 create/destroy cycles, record RSS1. Run 10000 cycles, record RSS2.
# - C baseline (tools/gate3_mem_baseline.c, Vulkan C API) does the same loop.
# - PASS threshold: (RSS2 - RSS1) <= 65536 kB. Threshold is fixed here (64 MiB) and MUST NOT be tuned after seeing results.
MEM_GROWTH_KB_THRESHOLD=65536
echo "MEMORY_GROWTH_THRESHOLD_KB=$MEM_GROWTH_KB_THRESHOLD (VmRSS kB, /proc/self/status, fixed before run)"

# ---------- 1. devices listed and explicitly selectable ----------
echo "== item 1: devices listed and explicitly selectable =="
CC_BIN="${CC:-clang}"
VK_CFLAGS="${VK_CFLAGS:-}"
VK_LDFLAGS="${VK_LDFLAGS:--lvulkan}"
# prefer system headers; fall back to repo-bundled Vulkan-Headers
if [ -z "$VK_CFLAGS" ]; then
  if [ -f /usr/include/vulkan/vulkan.h ]; then
    VK_CFLAGS=""
  elif [ -f src/vulkan_include/vulkan/vulkan.h ]; then
    VK_CFLAGS="-Isrc/vulkan_include"
  elif [ -f tools/layout_check/vk_hdr/include/vulkan/vulkan.h ]; then
    VK_CFLAGS="-Itools/layout_check/vk_hdr/include"
  fi
fi

mkdir -p /tmp/gate3
$CC_BIN -O2 -Wall -Wextra -Werror tools/gate3_device_select.c -o /tmp/gate3/device_select $VK_CFLAGS $VK_LDFLAGS
if /tmp/gate3/device_select "llvmpipe" > /tmp/gate3/lavapipe.txt 2>&1; then
  ok "lavapipe listed and explicitly selectable"
  grep -E "DEVICE|SELECTED" /tmp/gate3/lavapipe.txt | tail -20 || true
else
  bad "lavapipe not selectable"
  tail -60 /tmp/gate3/lavapipe.txt || true
fi

if [ "$MODE" = "local" ]; then
  if /tmp/gate3/device_select "9070" > /tmp/gate3/rx.txt 2>&1; then
    ok "RX 9070 XT listed and explicitly selectable"
    grep -E "DEVICE|SELECTED" /tmp/gate3/rx.txt | tail -20 || true
  else
    bad "RX 9070 XT not selectable"
    tail -60 /tmp/gate3/rx.txt || true
  fi
else
  echo "SKIP: RX 9070 XT local check not run (mode=$MODE; SKIP is never a pass)"
  SKIP_RX=1
fi

# ---------- 2. 1000 create/destroy cycles, zero validation errors ----------
echo "== item 2: 1000 create/destroy cycles, zero validation errors =="
$CC_BIN -O2 -Wall -Wextra -Werror tools/gate3_cycles.c -o /tmp/gate3/cycles $VK_CFLAGS $VK_LDFLAGS
if /tmp/gate3/cycles 1000 "" > /tmp/gate3/cycles.txt 2>&1; then
  ok "1000 create/destroy cycles zero validation errors"
  tail -20 /tmp/gate3/cycles.txt || true
else
  bad "1000 create/destroy cycles failed or validation errors"
  tail -60 /tmp/gate3/cycles.txt || true
fi

# ---------- 3. no steady memory growth (1000 vs 10000, C baseline) ----------
echo "== item 3: no steady memory growth (1000 vs 10000, C baseline) =="
$CC_BIN -O2 -Wall -Wextra -Werror tools/gate3_mem_baseline.c -o /tmp/gate3/mem_baseline $VK_CFLAGS $VK_LDFLAGS
if /tmp/gate3/mem_baseline 1000 10000 > /tmp/gate3/mem.txt 2>&1; then
  tail -20 /tmp/gate3/mem.txt || true
  delta=$(grep "C_BASELINE_DELTA_KB=" /tmp/gate3/mem.txt | tail -1 | cut -d= -f2)
  if [ -z "$delta" ]; then
    bad "could not parse C baseline delta"
  elif [ "$delta" -le "$MEM_GROWTH_KB_THRESHOLD" ]; then
    ok "no steady memory growth (C baseline delta=${delta}kB <= ${MEM_GROWTH_KB_THRESHOLD}kB)"
  else
    bad "memory growth exceeded threshold (delta=${delta}kB > ${MEM_GROWTH_KB_THRESHOLD}kB)"
  fi
else
  bad "C baseline memory growth run failed"
  tail -60 /tmp/gate3/mem.txt || true
fi

# ---------- 4. failure at each instance/device creation step cleans up ----------
echo "== item 4: failure at each creation step cleans up correctly =="
if [ -x tools/gate3_cleanup.sh ]; then
  if bash tools/gate3_cleanup.sh > /tmp/gate3/cleanup.txt 2>&1; then
    ok "failure at each creation step cleans up correctly"
    tail -20 /tmp/gate3/cleanup.txt || true
  else
    bad "cleanup on creation failure failed"
    tail -60 /tmp/gate3/cleanup.txt || true
  fi
else
  bad "missing tools/gate3_cleanup.sh"
fi

# ---------- 5. negative control: skipping one destroy call makes gate fail ----------
echo "== item 5: negative control (skip one destroy => gate fails) =="
if [ -x tools/gate3_negative_destroy.sh ]; then
  if bash tools/gate3_negative_destroy.sh > /tmp/gate3/neg.txt 2>&1; then
    ok "negative control: skipping one destroy makes gate fail (right reason)"
    tail -20 /tmp/gate3/neg.txt || true
  else
    bad "negative control missing/broken (skip-one-destroy must make gate fail for right reason)"
    tail -60 /tmp/gate3/neg.txt || true
  fi
else
  bad "missing tools/gate3_negative_destroy.sh"
fi

echo "== SUMMARY =="
echo "PASS=$PASS FAIL=$FAIL SKIP_RX=${SKIP_RX:-0}"
if [ "$FAIL" -ne 0 ]; then
  if [ "$MODE" = "lavapipe" ]; then echo "LAVAPIPE PARTIAL (FAIL)"; fi
  if [ "$MODE" = "local" ]; then echo "GATE 3: FAIL"; fi
  if [ "$MODE" != "lavapipe" ] && [ "$MODE" != "local" ]; then echo "GATE 3: FAIL"; fi
  exit 1
fi
if [ "$MODE" = "lavapipe" ]; then
  echo "LAVAPIPE PARTIAL"
  exit 0
fi
if [ "$MODE" = "local" ]; then
  echo "GATE 3: PASS"
  exit 0
fi
echo "GATE 3: FAIL (auto mode is never PASS; use lavapipe or local mode)"
exit 1
