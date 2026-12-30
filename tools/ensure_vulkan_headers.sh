#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

fetch_headers() {
  local dest="$1"
  mkdir -p "$dest"
  if [ -f /usr/include/vulkan/vulkan.h ]; then
    cp -r /usr/include/vulkan "$dest/"
    cp -r /usr/include/vk_video "$dest/" 2>/dev/null || true
  elif [ -d /tmp/Vulkan-Headers/include/vulkan ]; then
    cp -r /tmp/Vulkan-Headers/include/vulkan "$dest/"
    cp -r /tmp/Vulkan-Headers/include/vk_video "$dest/" 2>/dev/null || true
  else
    tmp="$(mktemp -d)"
    git clone --depth 1 https://github.com/KhronosGroup/Vulkan-Headers.git "$tmp/Vulkan-Headers"
    cp -r "$tmp/Vulkan-Headers/include/vulkan" "$dest/"
    cp -r "$tmp/Vulkan-Headers/include/vk_video" "$dest/" 2>/dev/null || true
    rm -rf "$tmp"
  fi
}

if [ ! -f src/vulkan_include/vulkan/vulkan.h ]; then
  fetch_headers src/vulkan_include
  echo "vulkan headers: installed src/vulkan_include"
else
  echo "vulkan headers: src/vulkan_include present"
fi

if [ ! -f tools/layout_check/vk_hdr/include/vulkan/vulkan.h ]; then
  fetch_headers tools/layout_check/vk_hdr/include
  echo "vulkan headers: installed tools/layout_check/vk_hdr/include"
else
  echo "vulkan headers: tools/layout_check/vk_hdr/include present"
fi
