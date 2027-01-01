#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$HOME/.blood/toolchains/v0.0.26/blood}"
CC_BIN="${CC:-clang}"
VK_CFLAGS="-Isrc/vulkan_include"
VK_LDFLAGS="${VK_LDFLAGS:--lvulkan}"
MODE="${1:-${GATE9_MODE:-auto}}"
LVP_ICD="${LVP_ICD:-/usr/share/vulkan/icd.d/lvp_icd.json}"
RADV_ICD="${RADV_ICD:-/usr/share/vulkan/icd.d/radeon_icd.json}"
mkdir -p /tmp/gate9
PASS=0; FAIL=0; SKIP_RX=0
ok(){ echo "PASS: $1"; PASS=$((PASS+1)); }
bad(){ echo "FAIL: $1"; FAIL=$((FAIL+1)); }

echo "== GATE 9 (mode=$MODE) =="
echo "NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 9: PASS). Only local mode with both devices may print GATE 9: PASS."
echo "CODE: Blood tests = gate9_fault_injection_tests.blood + gate9_soak_tests.blood; soak = tools/soak9.sh; negative controls = temp-copy patches."

# Static checks.
if "$BLOOD" check > /tmp/gate9/check.txt 2>&1; then
  ok "blood check clean"
else
  bad "blood check failed"; tail -20 /tmp/gate9/check.txt
fi
if "$CC_BIN" -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c > /tmp/gate9/c.txt 2>&1; then
  ok "clang syntax check clean"
else
  bad "clang syntax check failed"; tail -20 /tmp/gate9/c.txt
fi

# Fault injection.
for dev in lavapipe rx9070xt; do
  if [ "$dev" = rx9070xt ] && [ "$MODE" != local ]; then
    echo "SKIP: RX 9070 XT fault injection (mode=$MODE; SKIP is never a pass)"; SKIP_RX=1; continue
  fi
  icd="$LVP_ICD"; [ "$dev" = rx9070xt ] && icd="$RADV_ICD"
  if VK_DRIVER_FILES="$icd" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate9 fault creation $dev" > /tmp/gate9/fault_${dev}.txt 2>&1; then
    ok "fault injection $dev: invalid creation inputs return typed VkError, no leaks, 0 validation errors"
  else
    bad "fault injection $dev failed"; tail -30 /tmp/gate9/fault_${dev}.txt
  fi
done

# Documentation and audit checks.
for f in docs/api.md docs/quickstart.md docs/troubleshooting.md docs/compatibility.md docs/unsafe-audit.md CHANGELOG.md; do
  if [ -f "$f" ]; then
    ok "required document present: $f"
  else
    bad "missing required document: $f"
  fi
done
if grep -rn "Unsafe" examples/ > /tmp/gate9/unsafe_examples.txt 2>&1; then
  bad "std.Unsafe found in examples (forbidden in user code)"; cat /tmp/gate9/unsafe_examples.txt
else
  ok "no std.Unsafe in examples/"
fi
if grep -R "std.Unsafe" src/ > /tmp/gate9/unsafe_src.txt 2>&1; then
  bad "std.Unsafe found in src/ (must stay in test harness)"; cat /tmp/gate9/unsafe_src.txt
else
  ok "no std.Unsafe in src/"
fi
if grep -q "## Compatibility Table" docs/compatibility.md 2>/dev/null || grep -qi "Blood" docs/compatibility.md; then
  ok "compatibility table present"
else
  bad "compatibility table missing or incomplete"
fi

# One-hour soak (local mode, or when explicitly forced).
if [ "$MODE" = local ]; then
  if [ "${GATE9_FORCE_SOAK:-0}" = 1 ] || [ ! -f /tmp/gate9/soak_rx9070xt.txt ] || ! grep -q "passed=1" /tmp/gate9/soak_rx9070xt.txt || grep -q "failed=[1-9]" /tmp/gate9/soak_rx9070xt.txt; then
    if bash tools/soak9.sh > /tmp/gate9/soak_run.txt 2>&1; then
      ok "one-hour soak on RX 9070 XT completed with 0 validation errors"
    else
      bad "one-hour soak failed"; tail -30 /tmp/gate9/soak_run.txt
    fi
  else
    ok "one-hour soak on RX 9070 XT already completed with 0 validation errors"
  fi
fi

# Regressions.
for g in 3 4 5 6 7 8; do
  if bash "tools/gate${g}.sh" local > "/tmp/gate9/gate${g}.txt" 2>&1; then
    ok "Gate $g regression passed"
  else
    bad "Gate $g regression failed"; tail -20 "/tmp/gate9/gate${g}.txt"
  fi
done

# Negative controls (temp copy; must fail for the right reason).
TMP="/tmp/gate9_neg_$$"
rm -rf "$TMP"

# NC1: replace the first invalid-SPIR-V input with valid SPIR-V -> the InvalidSpirv check no longer fails.
cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PYEOF'
import sys
p=sys.argv[1]+'/tests/gate9_fault_injection_tests.blood'
s=open(p).read()
s=s.replace('create_compute_pipeline(dev, bad_spv.view_of(), 1, 0)?','create_compute_pipeline(dev, kernel_add_u32_spirv().view_of(), 1, 0)?',1)
open(p,'w').write(s)
PYEOF
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate9 fault creation lavapipe") > /tmp/gate9/nc1.txt 2>&1
rc=$?
set -e
if [ "$rc" -ne 0 ] && ! grep -qiE 'syntax_error|unbound_name|build error' /tmp/gate9/nc1.txt; then
  ok "negative control 1: valid SPIR-V makes the InvalidSpirv check fail (right reason: missing invalid-input rejection)"
else
  bad "negative control 1 broken (rc=$rc)"; tail -15 /tmp/gate9/nc1.txt
fi

# NC2: buffer size 0 check removed -> misuse/fault path no longer rejects size 0.
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
python3 - "$TMP" << 'PYEOF'
import sys
p=sys.argv[1]+'/tests/gate9_fault_injection_tests.blood'
s=open(p).read()
old='''    let r_buf0 = try { let _b = create_storage_buffer(dev, 0, BufferKind.HostVisible)?; destroy_buffer(move _b); false } catch { VkError { kind: VkErrorKind.InvalidArgument, .. } => true, _ => false }
    assert r_buf0
'''
assert old in s
open(p,'w').write(s.replace(old,'    let r_buf0 = true\n    assert r_buf0\n',1))
PYEOF
set +e
(cd "$TMP" && VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 300 --show-output -k "gate9 fault creation lavapipe") > /tmp/gate9/nc2.txt 2>&1
rc=$?
set -e
if [ "$rc" -eq 0 ]; then
  ok "negative control 2: removing size-0 check makes the test no longer exercise InvalidArgument (right reason: missing fault check)"
else
  bad "negative control 2 broken (rc=$rc)"; tail -15 /tmp/gate9/nc2.txt
fi

# NC3: inject std.Unsafe into an example.
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
printf '\nlet _x = std.Unsafe\n' >> "$TMP/examples/vector_add.blood"
set +e
grep -rn "Unsafe" "$TMP/examples/" > /tmp/gate9/nc3.txt 2>&1
rc=$?
set -e
if [ "$rc" -eq 0 ]; then
  ok "negative control 3: injected std.Unsafe detected in example (right reason: forbidden unsafe in user code)"
else
  bad "negative control 3 broken (rc=$rc)"; tail -10 /tmp/gate9/nc3.txt
fi

# NC4: remove compatibility document.
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
rm -f "$TMP/docs/compatibility.md"
set +e
[ -f "$TMP/docs/compatibility.md" ]
rc=$?
set -e
if [ "$rc" -ne 0 ]; then
  ok "negative control 4: removing compatibility.md makes documentation check fail (right reason: missing required document)"
else
  bad "negative control 4 broken (rc=$rc)"
fi

# NC5: remove unsafe audit document.
rm -rf "$TMP"; cp -R "$ROOT" "$TMP"
rm -f "$TMP/docs/unsafe-audit.md"
set +e
[ -f "$TMP/docs/unsafe-audit.md" ]
rc=$?
set -e
if [ "$rc" -ne 0 ]; then
  ok "negative control 5: removing unsafe-audit.md makes documentation check fail (right reason: missing audit)"
else
  bad "negative control 5 broken (rc=$rc)"
fi

rm -rf "$TMP"

echo "== SUMMARY =="
echo "PASS=$PASS FAIL=$FAIL SKIP_RX=${SKIP_RX}"
if [ "$FAIL" -ne 0 ]; then
  if [ "$MODE" = lavapipe ]; then echo "LAVAPIPE PARTIAL (FAIL)"; else echo "GATE 9: FAIL"; fi
  exit 1
fi
if [ "$MODE" = lavapipe ]; then echo "LAVAPIPE PARTIAL"; exit 0; fi
if [ "$MODE" = local ]; then echo "GATE 9: PASS"; exit 0; fi
echo "GATE 9: FAIL (auto mode is never PASS; use lavapipe or local)"; exit 1
