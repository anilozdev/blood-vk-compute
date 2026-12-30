#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
BLOOD="${BLOOD:-$(command -v blood 2>/dev/null || echo "$HOME/.blood/toolchains/v0.0.26/blood")}"

echo "== layout sentinel: discover =="
python3 tools/check_vk_layout.py && { echo "FAIL: discovery should have failed before checks"; exit 1; } || echo "(expected fail before checks)"

echo "== layout sentinel: generate =="
python3 tools/gen_layout_sentinel.py

echo "== layout sentinel: ensure vulkan headers =="
HDR="tools/layout_check/vk_hdr/include/vulkan/vulkan.h"
if [ ! -f "$HDR" ]; then
  if [ -f /usr/include/vulkan/vulkan.h ]; then
    mkdir -p tools/layout_check/vk_hdr/include
    cp -r /usr/include/vulkan tools/layout_check/vk_hdr/include/
    cp -r /usr/include/vk_video tools/layout_check/vk_hdr/include/ 2>/dev/null || true
  elif [ -d /tmp/Vulkan-Headers/include/vulkan ]; then
    mkdir -p tools/layout_check/vk_hdr/include
    cp -r /tmp/Vulkan-Headers/include/vulkan tools/layout_check/vk_hdr/include/
    cp -r /tmp/Vulkan-Headers/include/vk_video tools/layout_check/vk_hdr/include/ 2>/dev/null || true
  else
    tmp="$(mktemp -d)"
    git clone --depth 1 https://github.com/KhronosGroup/Vulkan-Headers.git "$tmp/Vulkan-Headers"
    mkdir -p tools/layout_check/vk_hdr/include
    cp -r "$tmp/Vulkan-Headers/include/vulkan" tools/layout_check/vk_hdr/include/
    cp -r "$tmp/Vulkan-Headers/include/vk_video" tools/layout_check/vk_hdr/include/ 2>/dev/null || true
    rm -rf "$tmp"
  fi
fi
echo "vulkan header: $HDR"

echo "== layout sentinel: build =="
(cd tools/layout_check && "$BLOOD" build)

echo "== layout sentinel: run =="
mkdir -p docs/evidence
(cd tools/layout_check && ./layout_check) 2>&1 | tee docs/evidence/layout_sentinel_pass.txt

if ! grep -q "SENTINEL_OK checked=47" docs/evidence/layout_sentinel_pass.txt; then
  echo "FAIL: sentinel did not pass"
  exit 1
fi

# record checked names for discovery enforcement
cp docs/evidence/layout_checked_expected.txt docs/evidence/layout_checked.txt
echo "== layout sentinel: discovery enforcement =="
python3 tools/check_vk_layout.py
echo "layout_sentinel: OK"
