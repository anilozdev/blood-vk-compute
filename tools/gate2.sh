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
"$BLOOD" test --engine native >/tmp/gate2_test.txt 2>&1 && tail -1 /tmp/gate2_test.txt && ok "blood test --engine native" || { tail -5 /tmp/gate2_test.txt; bad "blood test --engine native"; }
"$BLOOD" build >/tmp/gate2_build.txt 2>&1 && tail -1 /tmp/gate2_build.txt && ok "blood build" || { tail -10 /tmp/gate2_build.txt; bad "blood build"; }

echo "== item 2+3: auto-discover + sentinel+stride for every struct =="
bash tools/run_layout_sentinel.sh && ok "sentinel+stride all structs" || bad "sentinel+stride"
python3 tools/check_vk_layout.py && ok "discovery enforcement (all checked)" || bad "discovery enforcement"

echo "== item 4: negative controls (run on temporary copy) =="
bash tools/run_negative_controls.sh && ok "negative controls (all failed then reverted)" || bad "negative controls"

echo "== item 5: dlopen/dlsym loader (not linked at build time) =="
if grep -q 'libs: \["vulkan"\]' package.blood || grep -q 'libs: \["vulkan-1"\]' package.blood; then
  bad "package.blood still links vulkan at build time"
else
  ok "package.blood does not link vulkan"
fi
if grep -R "dlopen\|dlsym" src/vk_loader.c src/vk_helpers.c >/tmp/gate2_dlopen.txt 2>&1; then
  ok "dlopen/dlsym present in loader C source"
else
  bad "no dlopen/dlsym in loader C source"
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

echo "== SUMMARY =="
echo "PASS=$PASS FAIL=$FAIL"
if [ "$FAIL" -ne 0 ]; then exit 1; fi
echo "GATE 2: PASS"
