# Quickstart

## Prerequisites

- Blood `0.0.26`
- Vulkan loader, validation layers, and a compute-capable device or lavapipe
- `clang`
- Shader tools for shader changes: `glslangValidator`, `spirv-opt`, `spirv-val`

## Bootstrap Vulkan headers

```sh
bash tools/ensure_vulkan_headers.sh
```

## Check the package

```sh
~/.blood/toolchains/v0.0.26/blood check
```

## Run tests

Tests live under `tests/`.

```sh
# Pure VM unit tests (16 of 17; the safetensors/GGUF fuzz test needs native)
~/.blood/toolchains/v0.0.26/blood test --engine vm tests/unit_tests.blood \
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

# All native tests
~/.blood/toolchains/v0.0.26/blood test --engine native

# Gate 9 fault-injection tests on lavapipe
VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json \
  ~/.blood/toolchains/v0.0.26/blood test --engine native --timeout 300 \
  -k "gate9 fault creation lavapipe"

# Gate 9 fault-injection tests on RX 9070 XT
VK_DRIVER_FILES=/usr/share/vulkan/icd.d/radeon_icd.json \
  ~/.blood/toolchains/v0.0.26/blood test --engine native --timeout 300 \
  -k "gate9 fault creation rx9070xt"
```

## Run examples

```sh
VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json \
  ~/.blood/toolchains/v0.0.26/blood test --engine native --timeout 300 \
  -k "gate7 example vector_add lavapipe"
```

## One-hour soak test

```sh
bash tools/soak9.sh
```

## Build C helpers

```sh
clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
```
