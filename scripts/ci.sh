#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

BLOOD="${BLOOD:-$(command -v blood 2>/dev/null || echo "$HOME/.blood/toolchains/v0.0.26/blood")}"

echo "== toolchain =="
"$BLOOD" --version
vulkaninfo --summary 2>/dev/null | head -5 || true
glslc --version | head -1 || true
spirv-val --version | head -1 || true

echo "== vulkan headers ==
bash tools/ensure_vulkan_headers.sh

echo "== C helpers =="
clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
clang -Wall -Wextra -Werror -fsanitize=address,undefined src/vk_helpers.c tools/test_c_helpers.c -o /tmp/test_vk_helpers
/tmp/test_vk_helpers

echo "== shaders =="
python3 tools/compile_shaders.py

echo "== check =="
"$BLOOD" check

echo "== test (vm) =="
"$BLOOD" test --engine vm -k vk_

echo "== test (native) =="
"$BLOOD" test --engine native

echo "== build =="
"$BLOOD" build

echo "== layout sentinel (GATE 2) =="
bash tools/run_layout_sentinel.sh

echo "ok: ci"
