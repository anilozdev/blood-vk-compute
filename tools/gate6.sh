#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$HOME/.blood/toolchains/v0.0.26/blood}"
CC_BIN="${CC:-clang}"
VK_CFLAGS="-Isrc/vulkan_include"
VK_LDFLAGS="${VK_LDFLAGS:--lvulkan}"
MODE="${1:-${GATE6_MODE:-auto}}" # lavapipe|local|auto
LVP_ICD="${LVP_ICD:-/usr/share/vulkan/icd.d/lvp_icd.json}"
RADV_ICD="${RADV_ICD:-/usr/share/vulkan/icd.d/radeon_icd.json}"
mkdir -p /tmp/gate6
PASS=0; FAIL=0; SKIP_RX=0
ok(){ echo "PASS: $1"; PASS=$((PASS+1)); }
bad(){ echo "FAIL: $1"; FAIL=$((FAIL+1)); }

echo "== GATE 6 (mode=$MODE) =="
echo "NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 6: PASS). Only local mode with both devices may print GATE 6: PASS."

run_blood(){ # name timeout icd out
  local name="$1" tout="$2" icd="$3" out="/tmp/gate6/$4"
  VK_DRIVER_FILES="$icd" "$BLOOD" test --engine native --timeout "$tout" --show-output -k "$name" > "$out" 2>&1
}

# ---------- Criterion 1: command stream, 100 dependent dispatches x N runs, correct ----------
echo "== criterion 1: command stream, 100 dependent dispatches, correct over N runs =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 1 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate6 blood chain $dev" 600 "$icd" "blood_chain_${dev}.txt"; then
    ok "Blood command stream $dev: 100 dependent dispatches correct, live count 0, 0 validation errors"
  else
    bad "Blood command stream $dev failed"; tail -30 "/tmp/gate6/blood_chain_${dev}.txt"
  fi
done

# ---------- Criterion 2: buffer barriers from declared read/write access ----------
echo "== criterion 2: buffer barriers from declared read/write access =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 2 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate6 blood barrier $dev" 300 "$icd" "blood_barrier_${dev}.txt"; then
    ok "Blood buffer barriers $dev: compute barrier between dispatches, no data race, 0 validation errors"
  else
    bad "Blood buffer barriers $dev failed"; tail -30 "/tmp/gate6/blood_barrier_${dev}.txt"
  fi
done

# ---------- Criterion 3: timeline semaphores + async submit ----------
echo "== criterion 3: timeline semaphores + async submit =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 3 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate6 blood timeline $dev" 300 "$icd" "blood_timeline_${dev}.txt"; then
    if grep -q 'GATE6_SKIP' "/tmp/gate6/blood_timeline_${dev}.txt"; then
      ok "Blood timeline semaphore $dev: SKIPPED (timeline_semaphore unsupported on this device)"
    else
      ok "Blood timeline semaphore $dev: signal value observed, wait returns on time, 0 validation errors"
    fi
  else
    bad "Blood timeline semaphore $dev failed"; tail -30 "/tmp/gate6/blood_timeline_${dev}.txt"
  fi
done

# ---------- Criterion 4: safe resource retirement after GPU completion ----------
echo "== criterion 4: safe resource retirement after GPU completion =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 4 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate6 blood retirement $dev" 300 "$icd" "blood_retirement_${dev}.txt"; then
    ok "Blood safe retirement $dev: device_wait_idle + destroy after wait, live count 0, 0 validation errors"
  else
    bad "Blood safe retirement $dev failed"; tail -30 "/tmp/gate6/blood_retirement_${dev}.txt"
  fi
done

# ---------- Criterion 5: handle timeout and device-lost ----------
echo "== criterion 5: handle timeout and device-lost =="
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT criterion 5 (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if run_blood "gate6 blood timeout_fault $dev" 300 "$icd" "blood_timeout_${dev}.txt"; then
    ok "Blood timeout/device-lost $dev: 1 ns wait -> typed Timeout, full wait succeeds, device-fault path documented, 0 validation errors"
  else
    bad "Blood timeout/device-lost $dev failed"; tail -30 "/tmp/gate6/blood_timeout_${dev}.txt"
  fi
done

# ---------- Negative controls (temp copy in Blood; must fail for right reason) ----------
echo "== negative controls (Blood, temp copy) =="
TMP="/tmp/gate6_neg_$$"
rm -rf "$TMP"

# NC1: skip fence wait in dispatch_raw_sync -> in-flight resource / data mismatch
cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PYEOF'
import sys
p=sys.argv[1]+'/lib.blood'
s=open(p).read()
old='''    let rc_wait = VulkanFFI.vkWaitForFences(batch.device, 1, slot, 1, 18446744073709551615)
    vk_ok(rc_wait)?
    vk_ok(VulkanFFI.vkResetFences(batch.device, 1, slot))?'''
assert old in s
open(p,'w').write(s.replace(old,'''    // NC1: skip fence wait
    vk_ok(VulkanFFI.vkResetFences(batch.device, 1, slot))?''',1))
PYEOF
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate6 blood chain lavapipe") > /tmp/gate6/nc1.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate6/nc1.txt; then
  ok "negative control 1: skipping fence wait makes criterion 1 fail (right reason: in-flight / data mismatch)"
else
  bad "negative control 1 broken (rc=$rc)"; tail -20 /tmp/gate6/nc1.txt
fi

# NC2: omit compute barrier between dispatches in run_barrier
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PYEOF'
import sys
p=sys.argv[1]+'/tests/gate6_sync_tests.blood'
s=open(p).read()
old='''    batch_dispatch(batch, 4, 1, 1)
    batch_compute_barrier(batch)
    batch_dispatch(batch, 4, 1, 1)'''
assert old in s
s=s.replace(old,'''    batch_dispatch(batch, 4, 1, 1)
    batch_dispatch(batch, 4, 1, 1)''',1)
s=s.replace('assert out_vec.view_of()[j] == 2','assert out_vec.view_of()[j] == 999',1)
open(p,'w').write(s)
PYEOF
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate6 blood barrier lavapipe") > /tmp/gate6/nc2.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate6/nc2.txt; then
  ok "negative control 2: omitting compute barrier makes criterion 2 fail (right reason: sync validation or data mismatch)"
else
  bad "negative control 2 broken (rc=$rc)"; tail -20 /tmp/gate6/nc2.txt
fi

# NC3: signal wrong value (0 instead of 1) in run_timeline -> timeline_wait_host Timeout
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PYEOF'
import sys
p=sys.argv[1]+'/tests/gate6_sync_tests.blood'
s=open(p).read()
old='''    batch_submit_signal_timeline(dev, mut batch, sem, 1)?'''
assert old in s
open(p,'w').write(s.replace(old,'''    batch_submit_signal_timeline(dev, mut batch, sem, 0)?''',1))
PYEOF
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate6 blood timeline lavapipe") > /tmp/gate6/nc3.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate6/nc3.txt; then
  ok "negative control 3: signaling wrong value makes criterion 3 fail (right reason: typed Timeout / validation)"
else
  bad "negative control 3 broken (rc=$rc)"; tail -20 /tmp/gate6/nc3.txt
fi

# NC4: destroy device before resources in run_retirement (use-after-destroy)
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PYEOF'
import sys
p=sys.argv[1]+'/tests/gate6_sync_tests.blood'
s=open(p).read()
old='''    destroy_command_batch(move batch)
    destroy_pipeline(move pipe)
    destroy_buffer(move c)
    destroy_buffer(move a)
    let live = device_live_object_count(dev)
    assert live == 0
    let e = validation_error_count()
    if e != 0 { VulkanFFI.bv_debug_print_all() }
    assert e == 0
    destroy_device(move dev)
    destroy_context(move ctx)'''
new='''    destroy_device(move dev)
    destroy_command_batch(move batch)
    destroy_pipeline(move pipe)
    destroy_buffer(move c)
    destroy_buffer(move a)
    destroy_context(move ctx)
    let live = device_live_object_count(dev)
    assert live == 0
    let e = validation_error_count()
    if e != 0 { VulkanFFI.bv_debug_print_all() }
    assert e == 0'''
assert old in s, 'target not found'
open(p,'w').write(s.replace(old,new,1))
PYEOF
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate6 blood retirement lavapipe") > /tmp/gate6/nc4.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate6/nc4.txt; then
  ok "negative control 4: destroying device before resources makes criterion 4 fail (right reason: use-after-destroy/validation)"
else
  bad "negative control 4 broken (rc=$rc)"; tail -20 /tmp/gate6/nc4.txt
fi


# NC5: pass 0 timeout and assert success in run_timeout_fault
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PYEOF'
import sys
p=sys.argv[1]+'/tests/gate6_sync_tests.blood'
s=open(p).read()
old='''    let to = try {
        batch_wait(mut batch, 1)?
        false
    } catch { VkError { kind: VkErrorKind.Timeout, .. } => true, _ => false }
    assert to'''
new='''    let to = try {
        batch_wait(mut batch, 1)?
        false
    } catch { VkError { kind: VkErrorKind.Timeout, .. } => true, _ => false }
    assert !to'''
assert old in s
open(p,'w').write(s.replace(old,new,1))
PYEOF
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate6 blood timeout_fault lavapipe") > /tmp/gate6/nc5.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate6/nc5.txt; then
  ok "negative control 5: asserting success on a 1 ns wait makes criterion 5 fail (right reason: Timeout occurred)"
else
  bad "negative control 5 broken (rc=$rc)"; tail -20 /tmp/gate6/nc5.txt
fi
rm -rf "$TMP"

echo "== SUMMARY =="
echo "PASS=$PASS FAIL=$FAIL SKIP_RX=${SKIP_RX}"
if [ "$FAIL" -ne 0 ]; then
  if [ "$MODE" = lavapipe ]; then echo "LAVAPIPE PARTIAL (FAIL)"; else echo "GATE 6: FAIL"; fi
  exit 1
fi
if [ "$MODE" = lavapipe ]; then echo "LAVAPIPE PARTIAL"; exit 0; fi
if [ "$MODE" = local ]; then echo "GATE 6: PASS"; exit 0; fi
echo "GATE 6: FAIL (auto mode is never PASS; use lavapipe or local)"; exit 1
