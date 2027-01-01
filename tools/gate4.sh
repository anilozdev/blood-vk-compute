#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$HOME/.blood/toolchains/v0.0.26/blood}"
CC_BIN="${CC:-clang}"
VK_CFLAGS="-Isrc/vulkan_include"
VK_LDFLAGS="${VK_LDFLAGS:--lvulkan}"
MODE="${1:-${GATE4_MODE:-auto}}" # lavapipe|local|auto
LVP_ICD="${LVP_ICD:-/usr/share/vulkan/icd.d/lvp_icd.json}"
RADV_ICD="${RADV_ICD:-/usr/share/vulkan/icd.d/radeon_icd.json}"
mkdir -p /tmp/gate4
PASS=0; FAIL=0; SKIP_RX=0
ok(){ echo "PASS: $1"; PASS=$((PASS+1)); }
bad(){ echo "FAIL: $1"; FAIL=$((FAIL+1)); }

echo "== GATE 4 (mode=$MODE) =="
echo "NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 4: PASS). Only local mode with both devices may print GATE 4: PASS."
echo "CODE: Blood tests = gate4_buffer_tests.blood (Blood library); C baseline = tools/gate4_c_baseline.c (Vulkan C API); negative controls = temp-copy Blood patches."

$CC_BIN -O2 -Wall -Wextra -Werror "$VK_CFLAGS" tools/gate4_c_baseline.c -o /tmp/gate4/c_baseline $VK_LDFLAGS

run_blood(){ # name timeout
  local name="$1" tout="$2" icd="$3" out="/tmp/gate4/$4"
  VK_DRIVER_FILES="$icd" "$BLOOD" test --engine native --timeout "$tout" --show-output -k "$name" > "$out" 2>&1
}

# ---------- Criterion 1: byte-exact round trips (1B, 3B, 7B, 255B, 4KiB, 1MiB, 256MiB) ----------
echo "== criterion 1: byte-exact round trips (host + staged) + C baseline =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 1 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; want="llvmpipe"; [ "$dev" = rx9070xt ] && { icd="$RADV_ICD"; want="9070"; }
  for sz in 1 3 7 255 4096 1048576 268435456; do
    VK_DRIVER_FILES="$icd" /tmp/gate4/c_baseline roundtrip "$want" "$sz" > "/tmp/gate4/c_rt_${dev}_${sz}.txt" 2>&1 || true
    c_ok=$(grep 'C_ROUNDTRIP_OK=' "/tmp/gate4/c_rt_${dev}_${sz}.txt" | tail -1 | cut -d= -f2 || true)
    c_err=$(grep 'C_VALIDATION_ERRORS=' "/tmp/gate4/c_rt_${dev}_${sz}.txt" | tail -1 | cut -d= -f2 || true)
    if [ "$c_ok" = "1" ] && [ "$c_err" = "0" ]; then ok "C baseline roundtrip $dev ${sz}B ok, validation=0"; else bad "C baseline roundtrip $dev ${sz}B failed"; tail -20 "/tmp/gate4/c_rt_${dev}_${sz}.txt"; fi
  done
  for kind in host staged; do
    if run_blood "gate4 blood roundtrips $kind $dev" 600 "$icd" "blood_rt_${kind}_${dev}.txt"; then
      ok "Blood $kind roundtrips (1B..256MiB) $dev, 0 validation errors"
      grep 'GATE4_ROUNDTRIP' "/tmp/gate4/blood_rt_${kind}_${dev}.txt" | tail -7 || true
    else
      bad "Blood $kind roundtrips $dev failed"; tail -40 "/tmp/gate4/blood_rt_${kind}_${dev}.txt"
    fi
  done
done

# ---------- Criterion 2: randomized allocate/free >=2000 ops, no overlaps ----------
echo "== criterion 2: randomized alloc/free (2500 ops, >=2000) with no overlapping ranges =="
if VK_DRIVER_FILES="$LVP_ICD" /tmp/gate4/c_baseline pool llvmpipe > /tmp/gate4/c_pool_lavapipe.txt 2>&1; then
  ok "C baseline randomized pool lavapipe (2000 ops, 0 overlaps)"; grep 'C_POOL_\|C_VALIDATION_ERRORS=' /tmp/gate4/c_pool_lavapipe.txt
else
  bad "C baseline pool lavapipe failed"; tail -30 /tmp/gate4/c_pool_lavapipe.txt
fi
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 2 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate4 blood pool_random $dev" 600 "$icd" "blood_pool_${dev}.txt"; then
    ok "Blood MemoryPool randomized alloc/free $dev (2500 ops, 0 overlaps, zero validation errors)"
    grep 'GATE4_POOL' "/tmp/gate4/blood_pool_${dev}.txt" || true
  else
    bad "Blood MemoryPool randomized alloc/free $dev failed"; tail -40 "/tmp/gate4/blood_pool_${dev}.txt"
  fi
done

# ---------- Criterion 3: out-of-memory typed error ----------
echo "== criterion 3: out-of-memory returns typed Blood error =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 3 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; want="llvmpipe"; [ "$dev" = rx9070xt ] && { icd="$RADV_ICD"; want="9070"; }
  if VK_DRIVER_FILES="$icd" /tmp/gate4/c_baseline oom "$want" > "/tmp/gate4/c_oom_${dev}.txt" 2>&1; then
    ok "C baseline OOM limit $dev"; grep 'C_MAX_MEMORY_ALLOCATION_SIZE=\|C_OOM_REQUEST_BYTES=\|C_VALIDATION_ERRORS=' "/tmp/gate4/c_oom_${dev}.txt"
  else
    bad "C baseline OOM limit $dev failed"; tail -20 "/tmp/gate4/c_oom_${dev}.txt"
  fi
  if run_blood "gate4 blood oom $dev" 300 "$icd" "blood_oom_${dev}.txt"; then
    ok "Blood OOM typed error (OutOfDeviceMemory) $dev, pool usable, 0 validation errors"
    grep 'GATE4_OOM' "/tmp/gate4/blood_oom_${dev}.txt" || true
  else
    bad "Blood OOM $dev failed"; tail -40 "/tmp/gate4/blood_oom_${dev}.txt"
  fi
done

# ---------- Criterion 4: buffer kinds, alignment/atomSize, bounds checks, in-flight guard ----------
echo "== criterion 4: buffer kinds, alignment/atomSize, persistent mapping, bounds + in-flight guards =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 4 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate4 blood buffer_kinds $dev" 300 "$icd" "blood_kinds_${dev}.txt"; then
    ok "Blood buffer kinds + atomSize/alignment + bounds + in-flight guard $dev"
    grep 'GATE4_KINDS' "/tmp/gate4/blood_kinds_${dev}.txt" || true
  else
    bad "Blood buffer kinds $dev failed"; tail -40 "/tmp/gate4/blood_kinds_${dev}.txt"
  fi
done

# ---------- Negative controls (temp copy in Blood; must fail for right reason) ----------
echo "== negative controls (Blood, temp copy) =="
TMP="/tmp/gate4_neg_$$"
rm -rf "$TMP"

# NC1: corrupt one byte in roundtrip expected pattern -> byte mismatch
cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/tests/gate4_buffer_tests.blood'
s=open(p).read()
s=s.replace('let ok_match = VulkanFFI.bv_bytes_equal(src, dst_buf.view_of()) == 1',
            'let ok_match = VulkanFFI.bv_bytes_equal(std.bytes.of_str("X").view_of(), dst_buf.view_of()) == 1',1)
open(p,'w').write(s)
PY
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate4 blood roundtrips host lavapipe") > /tmp/gate4/nc1.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && grep -q 'ok=0 first_diff=' /tmp/gate4/nc1.txt && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate4/nc1.txt; then
  ok "negative control 1: byte corruption makes criterion 1 fail (right reason: byte mismatch)"
else
  bad "negative control 1 broken (rc=$rc; must fail with byte mismatch)"; tail -25 /tmp/gate4/nc1.txt
fi

# NC2: force overlapping allocation in pool -> overlap detected
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/tests/gate4_buffer_tests.blood'
s=open(p).read()
s=s.replace('if live_blk[j] == slice.block_index && a0 < b1 && b0 < a1 {',
            'if (live_blk[j] == slice.block_index || live_blk[j] == 0) && a0 < b1 && b0 < a1 {',1)
open(p,'w').write(s)
PY
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate4 blood pool_random lavapipe") > /tmp/gate4/nc2.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && grep -q 'GATE4_POOL' /tmp/gate4/nc2.txt && grep -qiE 'assertion_failed|overlaps' /tmp/gate4/nc2.txt && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate4/nc2.txt; then
  ok "negative control 2: forced overlapping ranges make criterion 2 fail (right reason: overlap detected)"
else
  bad "negative control 2 broken (rc=$rc)"; tail -25 /tmp/gate4/nc2.txt
fi

# NC3: remove OOM pre-check in Blood -> typed/validation failure
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/lib.blood'
s=open(p).read()
old='''    if dev.info.max_memory_allocation_size > 0 && size > dev.info.max_memory_allocation_size {
        fail VkError { code: VK_ERROR_OUT_OF_DEVICE_MEMORY, kind: VkErrorKind.OutOfDeviceMemory }
    }'''
assert old in s
open(p,'w').write(s.replace(old,'    // NEGATIVE CONTROL: OOM pre-check removed',1))
PY
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate4 blood oom lavapipe") > /tmp/gate4/nc3.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate4/nc3.txt; then
  ok "negative control 3: removing OOM guard makes criterion 3 fail (right reason: no typed OutOfDeviceMemory / validation)"
else
  bad "negative control 3 broken (rc=$rc)"; tail -25 /tmp/gate4/nc3.txt
fi

# NC4: remove bounds check in ensure_host_writable -> validation/out-of-bounds failure
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/lib.blood'
s=open(p).read()
old='''    if offset > buf.size || byte_len > buf.size - offset {
        fail make_error(VkErrorKind.BufferTooSmall)
    }'''
assert old in s
open(p,'w').write(s.replace(old,'    // NEGATIVE CONTROL: bounds check removed',1))
PY
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate4 blood buffer_kinds lavapipe") > /tmp/gate4/nc4.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate4/nc4.txt; then
  ok "negative control 4: removing bounds check makes criterion 4 fail (right reason: validation/type error)"
else
  bad "negative control 4 broken (rc=$rc)"; tail -25 /tmp/gate4/nc4.txt
fi
rm -rf "$TMP"

echo "== SUMMARY =="
echo "PASS=$PASS FAIL=$FAIL SKIP_RX=${SKIP_RX}"
if [ "$FAIL" -ne 0 ]; then
  if [ "$MODE" = lavapipe ]; then echo "LAVAPIPE PARTIAL (FAIL)"; else echo "GATE 4: FAIL"; fi
  exit 1
fi
if [ "$MODE" = lavapipe ]; then echo "LAVAPIPE PARTIAL"; exit 0; fi
if [ "$MODE" = local ]; then echo "GATE 4: PASS"; exit 0; fi
echo "GATE 4: FAIL (auto mode is never PASS; use lavapipe or local)"; exit 1
