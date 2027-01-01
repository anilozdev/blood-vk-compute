# Contributing to blood-vk-compute

## Prerequisites

- Blood toolchain `0.0.26` at `~/.blood/toolchains/v0.0.26/blood`
- `clang`, `glslangValidator`, `spirv-opt`, `spirv-val`
- Vulkan loader + a driver (lavapipe for CI, or a real GPU)

## Setup

```sh
git clone https://github.com/anilozdev/blood-vk-compute.git
cd blood-vk-compute
bash tools/ensure_vulkan_headers.sh
```

## Required checks (must pass before PR)

```sh
~/.blood/toolchains/v0.0.26/blood check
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
# `vk_safetensors_and_gguf_fuzz_hardening` needs native execution.
clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
# Lavapipe CI native tests. RX 9070 XT coverage stays in the local gate runners.
bash tools/test_native_lavapipe.sh
```

## Running gates

```sh
bash tools/gate2.sh
bash tools/gate3.sh local
bash tools/gate4.sh local
bash tools/gate5.sh local
bash tools/gate6.sh local
bash tools/gate7.sh local
bash tools/gate8.sh local
bash tools/gate9.sh local
```

Local mode must report `PASS` with `FAIL=0`. A SKIP is never a pass. Lavapipe-only runs print `LAVAPIPE PARTIAL`.

## Shader regeneration

```sh
python3 tools/compile_shaders.py
git diff --exit-code -- shaders/manifest.sha256 kernels.blood src/vk_kernels.c
```

## Submitting hardware compatibility reports

Use the `hardware_report` issue template with your `gate7`/`gate8` output,
GPU model, driver version, and Vulkan version. Untested GPUs: NVIDIA, Intel,
Windows, macOS/MoltenVK.

## Rules

- Do not add `std.Unsafe` to `src/` or `examples/`.
- Do not modify Gates 3–9 tests or thresholds.
- Keep all files, comments, docs, and tests in English.
- Update living docs when public API, layout, kernel count, or test layout changes.
- Keep `blood check` and clang warning-free.
- Tests live under `tests/`. FFI bindings live under `src/vk/`.
