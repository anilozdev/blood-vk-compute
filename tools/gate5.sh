#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$HOME/.blood/toolchains/v0.0.26/blood}"
CC_BIN="${CC:-clang}"
VK_CFLAGS="-Isrc/vulkan_include"
VK_LDFLAGS="${VK_LDFLAGS:--lvulkan}"
MODE="${1:-${GATE5_MODE:-auto}}" # lavapipe|local|auto
LVP_ICD="${LVP_ICD:-/usr/share/vulkan/icd.d/lvp_icd.json}"
RADV_ICD="${RADV_ICD:-/usr/share/vulkan/icd.d/radeon_icd.json}"
mkdir -p /tmp/gate5
PASS=0; FAIL=0; SKIP_RX=0
ok(){ echo "PASS: $1"; PASS=$((PASS+1)); }
bad(){ echo "FAIL: $1"; FAIL=$((FAIL+1)); }

echo "== GATE 5 (mode=$MODE) =="
echo "NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 5: PASS). Only local mode with both devices may print GATE 5: PASS."
echo "CODE: Blood tests = gate5_pipeline_tests.blood + gate5_vector_add_tests.blood + gate5_sync2_tests.blood; C baseline = tools/gate5_c_baseline.c"

$CC_BIN -O2 -Wall -Wextra -Werror "$VK_CFLAGS" tools/gate5_c_baseline.c -o /tmp/gate5/c_baseline $VK_LDFLAGS

run_blood(){ # name timeout icd out
  local name="$1" tout="$2" icd="$3" out="/tmp/gate5/$4"
  VK_DRIVER_FILES="$icd" "$BLOOD" test --engine native --timeout "$tout" --show-output -k "$name" > "$out" 2>&1
}

# ---------- Criterion 1: SPIR-V validation ----------
echo "== criterion 1: SPIR-V validation (size%4, magic 0x07230203) =="
if VK_DRIVER_FILES="$LVP_ICD" /tmp/gate5/c_baseline shaders/add.spv > /tmp/gate5/c_spiv.txt 2>&1; then
  ok "C baseline SPIR-V header valid (magic ok, size multiple of 4)"; grep 'C_SPIRV_OK=\|C_SPIRV_SIZE=' /tmp/gate5/c_spiv.txt
else
  bad "C baseline SPIR-V validation failed"; tail -10 /tmp/gate5/c_spiv.txt
fi
if "$BLOOD" test --engine vm --timeout 60 -k "gate5 blood spirv_validation" > /tmp/gate5/blood_spiv.txt 2>&1; then
  ok "Blood validate_spirv: empty/misaligned/bad-magic rejected; valid add.spv accepted"
else
  bad "Blood SPIR-V validation failed"; tail -30 /tmp/gate5/blood_spiv.txt
fi

# ---------- Criterion 2: descriptors + push constants ----------
echo "== criterion 2: descriptor set layouts/pools/sets, push constants =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 2 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate5 blood descriptors $dev" 300 "$icd" "blood_desc_${dev}.txt"; then
    ok "Blood descriptors + push constants $dev (binding count 3, push constants 16 bytes, OOB binding typed BindingOutOfRange, 0 validation errors)"
  else
    bad "Blood descriptors $dev failed"; tail -30 "/tmp/gate5/blood_desc_${dev}.txt"
  fi
done

# ---------- Criterion 3: pipeline layout / compute pipeline / pipeline cache ----------
echo "== criterion 3: pipeline layout, compute pipeline, pipeline cache =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 3 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate5 blood pipeline_cache $dev" 300 "$icd" "blood_pc_${dev}.txt"; then
    ok "Blood pipeline cache + compute pipeline + corrupted-SPIR-V typed InvalidSpirv $dev (0 validation errors)"
  else
    bad "Blood pipeline cache $dev failed"; tail -30 "/tmp/gate5/blood_pc_${dev}.txt"
  fi
done

# ---------- Criterion 4: command pool/buffer/submit/fence wait with timeout ----------
echo "== criterion 4: command pool, buffer, submit, fence wait with timeout =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 4 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate5 blood command_timeout $dev" 300 "$icd" "blood_ct_${dev}.txt"; then
    ok "Blood command buffer: submit-without-end -> InvalidState, 1 ns wait -> Timeout, full wait succeeds, 0 validation errors $dev"
  else
    bad "Blood command timeout $dev failed"; tail -30 "/tmp/gate5/blood_ct_${dev}.txt"
  fi
done

# ---------- Criterion 5: add.comp + 1,000,000-element vector add vs CPU reference ----------
echo "== criterion 5: add.comp vector add of 1,000,000 elements matches CPU reference =="
if VK_DRIVER_FILES="$LVP_ICD" /tmp/gate5/c_baseline shaders/add.spv > /tmp/gate5/c_vecadd.txt 2>&1; then
  ok "C baseline vector add 256 elements (sanity)"; grep 'C_VECADD_OK=\|C_VALIDATION_ERRORS=' /tmp/gate5/c_vecadd.txt
else
  bad "C baseline vector add failed"; tail -20 /tmp/gate5/c_vecadd.txt
fi
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 5 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate5 blood vector_add $dev" 600 "$icd" "blood_vecadd_${dev}.txt"; then
    ok "Blood vector add 1,000,000 elements $dev matches CPU reference, 0 validation errors"
    grep 'GATE5_VECADD' "/tmp/gate5/blood_vecadd_${dev}.txt" || true
  else
    bad "Blood vector add $dev failed"; tail -30 "/tmp/gate5/blood_vecadd_${dev}.txt"
  fi
done

# ---------- Criterion 6: sync2 constant fixed, all-features device zero validation errors ----------
echo "== criterion 6: sync2 constant fix (1000314004 -> 1000314007), all-features device creation =="
if VK_DRIVER_FILES="$LVP_ICD" /tmp/gate5/c_baseline shaders/add.spv > /tmp/gate5/c_sync2.txt 2>&1; then
  ok "C baseline sanity (sync2 run piggybacks lavapipe device creation)"
fi
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 6 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate5 blood sync2 $dev" 300 "$icd" "blood_sync2_${dev}.txt"; then
    ok "Blood all-features (synchronization2) device creation $dev, 0 validation errors"
  else
    bad "Blood sync2 $dev failed"; tail -30 "/tmp/gate5/blood_sync2_${dev}.txt"
  fi
done

# ---------- Negative controls (temp copy in Blood; must fail for right reason) ----------
echo "== negative controls (Blood, temp copy) =="
TMP="/tmp/gate5_neg_$$"
rm -rf "$TMP"

# NC1: remove magic check in validate_spirv -> bad magic must be accepted (assert fails)
cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/lib.blood'
s=open(p).read()
old='''    if spirv[0] != 3 || spirv[1] != 2 || spirv[2] != 35 || spirv[3] != 7 {
        fail make_error(VkErrorKind.InvalidSpirv)
    }'''
assert old in s
open(p,'w').write(s.replace(old,'    // NC1: magic check removed',1))
PY
set +e
(cd "$TMP" && "$BLOOD" test --engine vm --timeout 60 -k "gate5 blood spirv_validation") > /tmp/gate5/nc1.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate5/nc1.txt; then
  ok "negative control 1: removing SPIR-V magic check makes criterion 1 fail (right reason: invalid SPIR-V accepted)"
else
  bad "negative control 1 broken (rc=$rc)"; tail -20 /tmp/gate5/nc1.txt
fi

# NC2: remove BindingOutOfRange check in bind_group_set_buffer -> OOB binding no longer typed
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/lib.blood'
s=open(p).read()
old='''    if binding >= group.binding_count {
        fail make_error(VkErrorKind.BindingOutOfRange)
    }'''
if old not in s:
    # find the binding check
    import re
    print('BIND CHECK NOT FOUND'); raise SystemExit(1)
open(p,'w').write(s.replace(old,'    // NC2: binding check removed',1))
PY
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate5 blood descriptors lavapipe") > /tmp/gate5/nc2.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate5/nc2.txt; then
  ok "negative control 2: removing binding check makes criterion 2 fail (right reason: no BindingOutOfRange)"
else
  bad "negative control 2 broken (rc=$rc)"; tail -20 /tmp/gate5/nc2.txt
fi

# NC3: remove validate_spirv call in create_compute_pipeline_ex -> corrupted SPIR-V accepted
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/lib.blood'
s=open(p).read()
old='''    validate_spirv(spirv)?
'''
assert old in s
open(p,'w').write(s.replace(old,'    // NC3: validate_spirv removed\n',1))
PY
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate5 blood pipeline_cache lavapipe") > /tmp/gate5/nc3.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate5/nc3.txt; then
  ok "negative control 3: removing SPIR-V validation makes criterion 3 fail (right reason: invalid SPIR-V accepted / validation error)"
else
  bad "negative control 3 broken (rc=$rc)"; tail -20 /tmp/gate5/nc3.txt
fi

# NC4: remove in_flight check in batch_submit -> submit-without-end succeeds
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/lib.blood'
s=open(p).read()
old='''    if batch.recording || !batch.has_recorded || batch.in_flight || VulkanFFI.bv_cmd_is_in_flight(batch.cmd) != 0 {
        fail make_error(VkErrorKind.InvalidState)
    }'''
assert old in s
open(p,'w').write(s.replace(old,'    // NC4: in_flight guard removed',1))
PY
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate5 blood command_timeout lavapipe") > /tmp/gate5/nc4.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate5/nc4.txt; then
  ok "negative control 4: removing in-flight guard makes criterion 4 fail (right reason: no InvalidState)"
else
  bad "negative control 4 broken (rc=$rc)"; tail -20 /tmp/gate5/nc4.txt
fi

# NC5: broken shader (a[i]+a[i] instead of a[i]+b[i]) -> vector add element mismatch
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/shaders/add.comp'
s=open(p).read()
s=s.replace('c[i] = a[i] + b[i];','c[i] = a[i] + a[i];')
open(p,'w').write(s)
PY
set +e
(cd "$TMP" && python3 tools/compile_shaders.py > /tmp/gate5/nc5_compile.txt 2>&1 && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 600 --show-output -k "gate5 blood vector_add lavapipe") > /tmp/gate5/nc5.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && grep -qiE 'mismatch|GATE5_VECADD' /tmp/gate5/nc5.txt && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate5/nc5.txt; then
  ok "negative control 5: broken shader makes vector add fail (right reason: element mismatch)"
else
  bad "negative control 5 broken (rc=$rc)"; tail -20 /tmp/gate5/nc5.txt
fi

# NC6: restore sync2 constant 1000314004 -> VUID validation error
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PY'
import sys
p=sys.argv[1]+'/src/vk/ffi.blood'
s=open(p).read()
s=s.replace('pub const VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES: i32 = 1000314007',
            'pub const VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES: i32 = 1000314004')
open(p,'w').write(s)
PY
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate5 blood sync2 lavapipe") > /tmp/gate5/nc6.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && grep -qiE 'VUID|validation|Vulkan spec states' /tmp/gate5/nc6.txt && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate5/nc6.txt; then
  ok "negative control 6: restoring wrong sync2 constant makes criterion 6 fail (right reason: VUID validation error)"
else
  bad "negative control 6 broken (rc=$rc)"; tail -20 /tmp/gate5/nc6.txt
fi
rm -rf "$TMP"

echo "== SUMMARY =="
echo "PASS=$PASS FAIL=$FAIL SKIP_RX=${SKIP_RX}"
if [ "$FAIL" -ne 0 ]; then
  if [ "$MODE" = lavapipe ]; then echo "LAVAPIPE PARTIAL (FAIL)"; else echo "GATE 5: FAIL"; fi
  exit 1
fi
if [ "$MODE" = lavapipe ]; then echo "LAVAPIPE PARTIAL"; exit 0; fi
if [ "$MODE" = local ]; then echo "GATE 5: PASS"; exit 0; fi
echo "GATE 5: FAIL (auto mode is never PASS; use lavapipe or local)"; exit 1
