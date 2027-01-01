#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$(command -v blood 2>/dev/null || echo "$HOME/.blood/toolchains/v0.0.26/blood")}"
PASS=0; FAIL=0
ok(){ echo "PASS: $1"; PASS=$((PASS+1)); }
bad(){ echo "FAIL: $1"; FAIL=$((FAIL+1)); }

echo "== GATE 2 =="
bash tools/ensure_vulkan_headers.sh

echo "== item 1: no root ffi.blood; build/check/test =="
if [ -f ffi.blood ]; then bad "root ffi.blood still exists"; else ok "no root ffi.blood"; fi
if grep -q '"ffi.blood"' package.blood; then bad "package.blood excludes ffi.blood"; else ok "no ffi.blood exclude in package.blood"; fi
"$BLOOD" check && ok "blood check" || bad "blood check"
bash tools/test_native_lavapipe.sh >/tmp/gate2_test.txt 2>&1 && tail -1 /tmp/gate2_test.txt && ok "blood test --engine native" || { cat /tmp/gate2_test.txt; bad "blood test --engine native"; }
"$BLOOD" build >/tmp/gate2_build.txt 2>&1 && tail -1 /tmp/gate2_build.txt && ok "blood build" || { tail -10 /tmp/gate2_build.txt; bad "blood build"; }

echo "== item 2+3: auto-discover + sentinel+stride for every struct =="
bash tools/run_layout_sentinel.sh && ok "sentinel+stride all structs" || bad "sentinel+stride"
python3 tools/check_vk_layout.py && ok "discovery enforcement (all checked)" || bad "discovery enforcement"

echo "== item 4: negative controls (run on temporary copy) =="
bash tools/run_negative_controls.sh && ok "negative controls script ran" || bad "negative controls script"
for name in unchecked_struct swapped_fields shifted_type extra_trailing_field; do
  if [ -f "docs/evidence/neg_${name}.txt" ] && grep -q "NEGATIVE_CONTROL_FAIL_DETECTED" "docs/evidence/neg_${name}.txt"; then
    ok "negative control $name"
  else
    bad "negative control $name"
  fi
done

echo "== item 5: dlopen/dlsym loader (not linked at build time) =="
if grep -q 'libs: \["vulkan"\]' package.blood || grep -q 'libs: \["vulkan-1"\]' package.blood; then
  bad "package.blood still links vulkan at build time"
else
  ok "package.blood does not link vulkan"
fi
if grep -R "dlopen\|dlsym" src/vk/loader.blood src/vk_helpers.c >/tmp/gate2_dlopen.txt 2>&1; then
  ok "dlopen/dlsym present in loader source"
else
  bad "no dlopen/dlsym in loader source"
fi

echo "== item 6: missing loader/symbol typed Blood errors =="
if [ -f docs/evidence/missing_loader.txt ] && grep -q "TYPED_ERROR_MISSING_LOADER" docs/evidence/missing_loader.txt; then
  ok "missing loader typed error evidence"
else
  bad "missing loader typed error evidence missing"
fi
if [ -f docs/evidence/missing_symbol.txt ] && grep -q "TYPED_ERROR_MISSING_SYMBOL" docs/evidence/missing_symbol.txt; then
  ok "missing symbol typed error evidence"
else
  bad "missing symbol typed error evidence missing"
fi

echo "== item 7: layout check in main script and CI =="
if grep -q "gate2\|run_layout_sentinel\|check_vk_layout" scripts/ci.sh; then ok "scripts/ci.sh includes layout check"; else bad "scripts/ci.sh missing layout check"; fi
if grep -q "gate2\|run_layout_sentinel\|check_vk_layout" .github/workflows/ci.yml 2>/dev/null; then ok "CI includes layout check"; else bad "CI missing layout check"; fi

echo "== item 8: evidence file =="
if [ -f docs/evidence/phase-2.md ] && grep -q "SENTINEL_OK checked=" docs/evidence/phase-2.md; then ok "docs/evidence/phase-2.md contains sentinel evidence"; else bad "docs/evidence/phase-2.md missing sentinel evidence"; fi

echo "== item 9 (NEW): no C shim / Blood dispatch only =="
if [ -f src/vk_loader.c ]; then bad "src/vk_loader.c still exists"; else ok "src/vk_loader.c deleted"; fi
if grep -q "vk_loader.c" package.blood; then bad "package.blood still references vk_loader.c"; else ok "package.blood has no vk_loader.c"; fi
# no other C shim providing vk symbols in library build
if grep -R "#define vk" src/*.c 2>/dev/null | grep -v vk_helpers.c; then bad "C shim defines vk symbols"; else ok "no C shim defining vk symbols"; fi
# no extern declaration linking vk* symbol names
vk_ext=$( (grep -E 'fn\s+vk[A-Za-z0-9_]+.*=\s*"vk' src/vk/ffi.blood || true) | wc -l | tr -d ' ')
if [ "$vk_ext" -ne 0 ]; then
  bad "extern vk* declarations still linked (non-indirect) ($vk_ext)"
  grep -E 'fn\s+vk[A-Za-z0-9_]+.*=\s*"vk' src/vk/ffi.blood | head -10 || true
else
  ok "no extern linked vk* declarations"
fi
# built binary: no undefined vk* and no libvulkan NEEDED
if [ -f blood_vk_compute ]; then
  undef_vk=$(nm -u blood_vk_compute 2>/dev/null | grep " vk" | wc -l | tr -d ' ' || true)
  undef_vk=${undef_vk:-0}
  if [ "$undef_vk" -ne 0 ]; then bad "binary has undefined vk* symbols ($undef_vk)"; nm -u blood_vk_compute | grep " vk" | head -10; else ok "binary has no undefined vk* symbols"; fi
  if readelf -d blood_vk_compute 2>/dev/null | grep NEEDED | grep -q libvulkan; then bad "binary NEEDED links libvulkan"; readelf -d blood_vk_compute | grep NEEDED; else ok "binary has no libvulkan in NEEDED"; fi
else
  bad "blood_vk_compute binary missing for symbol check"
  bad "blood_vk_compute binary missing for NEEDED check"
fi

# null-dispatch negative control: zeroed dispatch => -1001 (main package test)
if "$BLOOD" test --engine native -k "null dispatch returns SymbolNotFound" >/tmp/gate2_null_dispatch.txt 2>&1 && grep -q "passed=1 failed=0" /tmp/gate2_null_dispatch.txt; then
  ok "null dispatch entry returns SymbolNotFound (no crash)"
  cp /tmp/gate2_null_dispatch.txt docs/evidence/null_dispatch.txt
else
  bad "null dispatch entry negative control failed (SymbolNotFound, no crash)"
  tail -20 /tmp/gate2_null_dispatch.txt || true
fi

echo "== SUMMARY =="
echo "PASS=$PASS FAIL=$FAIL"
if [ "$FAIL" -ne 0 ]; then exit 1; fi
echo "GATE 2: PASS"
