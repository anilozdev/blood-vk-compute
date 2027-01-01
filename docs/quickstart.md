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
# Pure VM unit tests (17 of 18; the safetensors/GGUF fuzz test needs native)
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

# Native tests that can run on lavapipe. RX 9070 XT tests and the soak need that GPU.
bash tools/test_native_lavapipe.sh

# All native tests, including RX 9070 XT tests and the one-hour soak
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

## Session bootstrap

A consumer program provides the Vulkan session in `main`. Library sources and
`examples/` do not contain `std.Unsafe`; the root program entry does, because
Blood requires that capability for `@indirect` Vulkan calls.

```blood
let dispatch = provide { blood_vk_compute.Dl } { blood_vk_compute.vk_load_default() }
provide { std.Unsafe } {
    provide { blood_vk_compute.VulkanRaw, blood_vk_compute.VulkanHelpers, blood_vk_compute.LibC, blood_vk_compute.VulkanFFI.Loaded(dispatch) } {
        let ctx = blood_vk_compute.create_context()?
        blood_vk_compute.destroy_context(move ctx)
    }
}
```

## Run examples

From this repository:

```sh
VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json \
  ~/.blood/toolchains/v0.0.26/blood run vector_add.main
```

The same vector-add path is also covered by the Gate 7 harness:

```sh
VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json \
  ~/.blood/toolchains/v0.0.26/blood test --engine native --timeout 300 \
  -k "gate7 example vector_add lavapipe"
```

Generate text from a local GGUF model:

```sh
~/.blood/toolchains/v0.0.26/blood run gguf_generate.main -- /path/to/model.gguf "Once upon a time" 16
```

## Depend on the library

There is no release tag for the current `main` line. Pin the commit you checked:

```sh
blood pkg add github:anilozdev/blood-vk-compute@<commit> --allow-ffi
```

Replace `<commit>` with the full commit SHA you intend to use. The consumer
`package.blood` needs `ffi: Ffi {}` and `allow_ffi: true` on that dependency. Inside this
repository, `apps/vector_add` depends on the root package with
`source: .Path { path: "../.." }`.

## One-hour soak test

```sh
bash tools/soak9.sh
```

## Build C helpers

```sh
clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
```
