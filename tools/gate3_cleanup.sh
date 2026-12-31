#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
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
mkdir -p /tmp/gate3
$CC_BIN -O2 -Wall -Wextra -Werror tools/gate3_cleanup.c -o /tmp/gate3/cleanup $VK_CFLAGS $VK_LDFLAGS
/tmp/gate3/cleanup
