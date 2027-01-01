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

echo "== vulkan headers =="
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
# `vk_safetensors_and_gguf_fuzz_hardening` needs native host effects and is
# covered by the native test step below.
"$BLOOD" test --engine vm tests/unit_tests.blood \
  -k "gguf tokenizer" \
  -k "vk_align_up" \
  -k "vk_checked_mul" \
  -k "vk_device_scoring" \
  -k "vk_error maps" \
  -k "vk_f16_and_bf16" \
  -k "vk_fp8" \
  -k "vk_gguf_q8" \
  -k "vk_graph_fusion" \
  -k "vk_ok accepts" \
  -k "vk_quantize" \
  -k "vk_reflect_spirv" \
  -k "vk_tensor_strides" \
  -k "vk_validate_spirv"

echo "== test (native, lavapipe) =="
bash tools/test_native_lavapipe.sh

echo "== build =="
"$BLOOD" build

echo "== layout sentinel (GATE 2) =="
bash tools/run_layout_sentinel.sh

echo "ok: ci"
