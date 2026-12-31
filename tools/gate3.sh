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
# - RSS measured as VmRSS (kB) from /proc/self/status by the C baseline process and by the Blood test process (bv_vmrss_kb).
# - Run 1000 create/destroy cycles, record RSS1. Run 10000 cycles, record RSS2.
# - C baseline (tools/gate3_mem_baseline.c, Vulkan C API) does the same loop.
# - PASS threshold: (Blood_delta - C_delta) <= 4096 kB. Threshold fixed before run.
MEM_GROWTH_KB_THRESHOLD=4096
echo "MEMORY_GROWTH_THRESHOLD_KB=$MEM_GROWTH_KB_THRESHOLD (Blood_delta - C_delta <= 4096 kB, fixed before run)"

CC_BIN="${CC:-clang}"
VK_CFLAGS="${VK_CFLAGS:-}"
VK_LDFLAGS="${VK_LDFLAGS:--lvulkan}"
if [ -z "$VK_CFLAGS" ]; then
  if [ -f /usr/include/vulkan/vulkan.h ]; then VK_CFLAGS=""; elif [ -f src/vulkan_include/vulkan/vulkan.h ]; then VK_CFLAGS="-Isrc/vulkan_include"; elif [ -f tools/layout_check/vk_hdr/include/vulkan/vulkan.h ]; then VK_CFLAGS="-Itools/layout_check/vk_hdr/include"; fi
fi
mkdir -p /tmp/gate3

# ---------- 1. devices listed and explicitly selectable ----------
echo "== item 1: devices listed and explicitly selectable =="
echo "CODE: tools/gate3_device_select.c (C helper for enumeration/selection only)"
$CC_BIN -O2 -Wall -Wextra -Werror tools/gate3_device_select.c -o /tmp/gate3/device_select $VK_CFLAGS $VK_LDFLAGS
if /tmp/gate3/device_select "llvmpipe" > /tmp/gate3/lavapipe.txt 2>&1; then
  ok "lavapipe listed and explicitly selectable"
  grep -E "DEVICE|SELECTED" /tmp/gate3/lavapipe.txt | tail -20 || true
else
  bad "lavapipe not selectable"; tail -60 /tmp/gate3/lavapipe.txt || true
fi

SKIP_RX=0
if [ "$MODE" = "local" ]; then
  if /tmp/gate3/device_select "9070" > /tmp/gate3/rx.txt 2>&1; then
    ok "RX 9070 XT listed and explicitly selectable"
    grep -E "DEVICE|SELECTED" /tmp/gate3/rx.txt | tail -20 || true
  else
    bad "RX 9070 XT not selectable"; tail -60 /tmp/gate3/rx.txt || true
  fi
else
  echo "SKIP: RX 9070 XT local check not run (mode=$MODE; SKIP is never a pass)"
  SKIP_RX=1
fi

# ---------- 2. 1000 create/destroy cycles, zero validation errors (Blood) ----------
echo "== item 2: 1000 create/destroy cycles, zero validation errors =="
LVP_ICD="${LVP_ICD:-/usr/share/vulkan/icd.d/lvp_icd.json}"
RADV_ICD="${RADV_ICD:-/usr/share/vulkan/icd.d/radeon_icd.json}"
echo "CODE: gate3_blood_tests.blood :: gate3 blood create_destroy_1000 lavapipe (Blood library; each cycle creates+destroys context AND device)"
if VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 -k "gate3 blood create_destroy_1000 lavapipe" > /tmp/gate3/blood_1000_lavapipe.txt 2>&1; then
  ok "Blood 1000 cycles lavapipe zero validation errors"
  tail -10 /tmp/gate3/blood_1000_lavapipe.txt || true
else
  bad "Blood 1000 cycles lavapipe failed"; tail -60 /tmp/gate3/blood_1000_lavapipe.txt || true
fi
if [ "$MODE" = "local" ]; then
  echo "CODE: gate3_blood_tests.blood :: gate3 blood create_destroy_1000 rx9070xt (Blood library; each cycle creates+destroys context AND device)"
  if VK_DRIVER_FILES="$RADV_ICD" "$BLOOD" test --engine native --timeout 300 -k "gate3 blood create_destroy_1000 rx9070xt" > /tmp/gate3/blood_1000_rx.txt 2>&1; then
    ok "Blood 1000 cycles RX 9070 XT zero validation errors"
    tail -10 /tmp/gate3/blood_1000_rx.txt || true
  else
    bad "Blood 1000 cycles RX 9070 XT failed"; tail -60 /tmp/gate3/blood_1000_rx.txt || true
  fi
else
  echo "SKIP: RX 9070 XT 1000-cycle (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1
fi

# ---------- 3. memory growth (Blood RSS vs C baseline, both devices) ----------
echo "== item 3: no steady memory growth (Blood vs C baseline) =="
echo "CODE: gate3_blood_tests.blood (Blood library) + tools/gate3_mem_baseline.c (C baseline). Each cycle creates+destroys context(instance) AND device."
$CC_BIN -O2 -Wall -Wextra -Werror tools/gate3_mem_baseline.c -o /tmp/gate3/mem_baseline $VK_CFLAGS $VK_LDFLAGS

# C baseline (lavapipe)
if VK_DRIVER_FILES="$LVP_ICD" /tmp/gate3/mem_baseline 1000 10000 "llvmpipe" > /tmp/gate3/mem_c_lavapipe.txt 2>&1; then
  c_delta_lvp=$(grep "C_BASELINE_DELTA_KB=" /tmp/gate3/mem_c_lavapipe.txt | tail -1 | cut -d= -f2)
  echo "C_BASELINE_LAVAPIPE: $(grep C_BASELINE_ /tmp/gate3/mem_c_lavapipe.txt | tr '\n' ' ')"
else
  c_delta_lvp=""; bad "C baseline lavapipe failed"; tail -40 /tmp/gate3/mem_c_lavapipe.txt || true
fi
# Blood lavapipe
if VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 1200 --show-output -k "gate3 blood mem_growth_1000_10000 lavapipe" > /tmp/gate3/mem_blood_lavapipe.txt 2>&1; then
  b_rss1=$(grep "BLOOD_RSS1_KB=" /tmp/gate3/mem_blood_lavapipe.txt | tail -1 | cut -d= -f2 || true)
  b_rss2=$(grep "BLOOD_RSS2_KB=" /tmp/gate3/mem_blood_lavapipe.txt | tail -1 | cut -d= -f2 || true)
  b_delta=$(grep "BLOOD_DELTA_KB=" /tmp/gate3/mem_blood_lavapipe.txt | tail -1 | cut -d= -f2 || true)
  echo "BLOOD_LAVAPIPE: RSS1=${b_rss1} RSS2=${b_rss2} DELTA=${b_delta} (C_DELTA=${c_delta_lvp})"
  if [ -n "$b_delta" ] && [ -n "$c_delta_lvp" ]; then
    diff=$((b_delta - c_delta_lvp))
    echo "BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=${diff} (threshold ${MEM_GROWTH_KB_THRESHOLD})"
    if [ "$diff" -le "$MEM_GROWTH_KB_THRESHOLD" ]; then ok "lavapipe Blood growth minus C growth <= ${MEM_GROWTH_KB_THRESHOLD}kB (${diff}kB)"; else bad "lavapipe Blood growth minus C growth ${diff}kB > ${MEM_GROWTH_KB_THRESHOLD}kB"; fi
  else
    bad "could not parse lavapipe memory deltas"
  fi
else
  bad "Blood mem growth lavapipe failed"; tail -40 /tmp/gate3/mem_blood_lavapipe.txt || true
fi

# C baseline + Blood RX 9070 XT (local only)
if [ "$MODE" = "local" ]; then
  if VK_DRIVER_FILES="$RADV_ICD" /tmp/gate3/mem_baseline 1000 10000 "9070" > /tmp/gate3/mem_c_rx.txt 2>&1; then
    c_delta_rx=$(grep "C_BASELINE_DELTA_KB=" /tmp/gate3/mem_c_rx.txt | tail -1 | cut -d= -f2)
    echo "C_BASELINE_RX9070XT: $(grep C_BASELINE_ /tmp/gate3/mem_c_rx.txt | tr '\n' ' ')"
  else
    c_delta_rx=""; bad "C baseline RX 9070 XT failed"; tail -40 /tmp/gate3/mem_c_rx.txt || true
  fi
  if VK_DRIVER_FILES="$RADV_ICD" "$BLOOD" test --engine native --timeout 1200 --show-output -k "gate3 blood mem_growth_1000_10000 rx9070xt" > /tmp/gate3/mem_blood_rx.txt 2>&1; then
    b_rss1=$(grep "BLOOD_RSS1_KB=" /tmp/gate3/mem_blood_rx.txt | tail -1 | cut -d= -f2)
    b_rss2=$(grep "BLOOD_RSS2_KB=" /tmp/gate3/mem_blood_rx.txt | tail -1 | cut -d= -f2)
    b_delta=$(grep "BLOOD_DELTA_KB=" /tmp/gate3/mem_blood_rx.txt | tail -1 | cut -d= -f2)
    echo "BLOOD_RX9070XT: RSS1=${b_rss1} RSS2=${b_rss2} DELTA=${b_delta} (C_DELTA=${c_delta_rx})"
    if [ -n "$b_delta" ] && [ -n "$c_delta_rx" ]; then
      diff=$((b_delta - c_delta_rx))
      echo "BLOOD_MINUS_C_DELTA_KB_RX9070XT=${diff} (threshold ${MEM_GROWTH_KB_THRESHOLD})"
      if [ "$diff" -le "$MEM_GROWTH_KB_THRESHOLD" ]; then ok "RX 9070 XT Blood growth minus C growth <= ${MEM_GROWTH_KB_THRESHOLD}kB (${diff}kB)"; else bad "RX 9070 XT Blood growth minus C growth ${diff}kB > ${MEM_GROWTH_KB_THRESHOLD}kB"; fi
    else
      bad "could not parse RX 9070 XT memory deltas"
    fi
  else
    bad "Blood mem growth RX 9070 XT failed"; tail -40 /tmp/gate3/mem_blood_rx.txt || true
  fi
else
  echo "SKIP: RX 9070 XT memory growth (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1
fi

# ---------- 4. failure at each instance/device creation step cleans up (Blood) ----------
echo "== item 4: failure at each creation step cleans up correctly =="
echo "CODE: gate3_blood_tests.blood :: gate3 blood cleanup_creation_failure (Blood library)"
if "$BLOOD" test --engine native --timeout 120 -k "gate3 blood cleanup_creation_failure" > /tmp/gate3/blood_cleanup.txt 2>&1; then
  ok "Blood cleanup on creation failure (bad index) + clean cycle zero validation errors"
  tail -10 /tmp/gate3/blood_cleanup.txt || true
else
  bad "Blood cleanup on creation failure failed"; tail -60 /tmp/gate3/blood_cleanup.txt || true
fi

# ---------- 5. negative controls (Blood, temp copy) ----------
echo "== item 5: negative controls (Blood, temp copy) =="
echo "CODE: tools/gate3_blood_negative_destroy.sh (Blood: skip destroy_device -> must fail with validation/leak)"
if [ -x tools/gate3_blood_negative_destroy.sh ]; then
  if bash tools/gate3_blood_negative_destroy.sh > /tmp/gate3/neg_destroy.txt 2>&1; then
    ok "negative control (Blood): skip-destroy fails for right reason (validation/leak)"
    tail -10 /tmp/gate3/neg_destroy.txt || true
  else
    bad "negative control (Blood skip-destroy) missing/broken/ wrong reason"; tail -60 /tmp/gate3/neg_destroy.txt || true
  fi
else
  bad "missing tools/gate3_blood_negative_destroy.sh"
fi

echo "CODE: tools/gate3_blood_negative_leak.sh (Blood: per-cycle host memory leak -> must make item 3 fail / exceed threshold)"
if [ -x tools/gate3_blood_negative_leak.sh ]; then
  if bash tools/gate3_blood_negative_leak.sh > /tmp/gate3/neg_leak.txt 2>&1; then
    ok "negative control (Blood): per-cycle host memory leak makes item 3 fail (right reason: memory growth > threshold)"
    tail -10 /tmp/gate3/neg_leak.txt || true
  else
    bad "negative control (Blood mem leak) missing/broken/wrong reason"; tail -60 /tmp/gate3/neg_leak.txt || true
  fi
else
  bad "missing tools/gate3_blood_negative_leak.sh"
fi

echo "== SUMMARY =="
echo "PASS=$PASS FAIL=$FAIL SKIP_RX=${SKIP_RX}"
if [ "$FAIL" -ne 0 ]; then
  if [ "$MODE" = "lavapipe" ]; then echo "LAVAPIPE PARTIAL (FAIL)"; fi
  if [ "$MODE" = "local" ]; then echo "GATE 3: FAIL"; fi
  if [ "$MODE" != "lavapipe" ] && [ "$MODE" != "local" ]; then echo "GATE 3: FAIL"; fi
  exit 1
fi
if [ "$MODE" = "lavapipe" ]; then echo "LAVAPIPE PARTIAL"; exit 0; fi
if [ "$MODE" = "local" ]; then echo "GATE 3: PASS"; exit 0; fi
echo "GATE 3: FAIL (auto mode is never PASS; use lavapipe or local mode)"; exit 1
