#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CC_BIN="${CC:-clang}"
VK_CFLAGS="${VK_CFLAGS:-}"
VK_LDFLAGS="${VK_LDFLAGS:--lvulkan}"
if [ -z "$VK_CFLAGS" ]; then
  if [ -f "$ROOT/src/vulkan_include/vulkan/vulkan.h" ]; then
    VK_CFLAGS="-I$ROOT/src/vulkan_include"
  elif [ -f "$ROOT/tools/layout_check/vk_hdr/include/vulkan/vulkan.h" ]; then
    VK_CFLAGS="-I$ROOT/tools/layout_check/vk_hdr/include"
  elif [ -f /usr/include/vulkan/vulkan.h ]; then
    VK_CFLAGS=""
  fi
fi

tmp="$(mktemp -d)"
cleanup() { rm -rf "$tmp"; }
trap cleanup EXIT

cp "$ROOT/tools/gate3_negative_destroy.c" "$tmp/gate3_negative_destroy.c"
cd "$tmp"

$CC_BIN -O2 -Wall -Wextra -Werror gate3_negative_destroy.c -o ./neg $VK_CFLAGS $VK_LDFLAGS

echo "== negative control: clean run (must pass) =="
if ./neg > clean.txt 2>&1; then
  echo "CLEAN_RUN=PASS"
  tail -10 clean.txt
else
  echo "CLEAN_RUN_FAILED (unexpected)"
  tail -40 clean.txt
  exit 2
fi

echo "== negative control: skip one destroy (must fail for right reason) =="
set +e
./neg --skip-destroy > skip.txt 2>&1
rc=$?
set -e
echo "SKIP_RUN_EXIT=$rc"
tail -20 skip.txt || true

# Must fail for right reason: validation error / leak detected (exit 10), NOT build error or crash
if [ "$rc" -eq 0 ]; then
  echo "BAD: skip-destroy run unexpectedly passed"
  exit 1
fi
if [ "$rc" -ne 10 ]; then
  echo "BAD: skip-destroy failed but not due to validation/leak detection (exit $rc)"
  exit 1
fi
if ! grep -q "VALIDATION_ERRORS=" skip.txt; then
  echo "BAD: no VALIDATION_ERRORS marker"
  exit 1
fi
errs=$(grep "VALIDATION_ERRORS=" skip.txt | tail -1 | cut -d= -f2)
if [ -z "$errs" ] || [ "$errs" -eq 0 ]; then
  echo "BAD: validation errors not reported"
  exit 1
fi
echo "NEGATIVE_CONTROL_OK validation_errors=$errs (skip-destroy detected)"
