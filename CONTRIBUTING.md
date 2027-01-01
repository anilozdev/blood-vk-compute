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
clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
```

## Running gates

```sh
bash tools/gate3.sh local
bash tools/gate4.sh local
bash tools/gate5.sh local
bash tools/gate6.sh local
bash tools/gate7.sh local
bash tools/gate8.sh local
bash tools/gate9.sh local
```

All must report `PASS` with `FAIL=0`.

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
- Keep all files/comments in English.
- Keep `blood check` and clang warning-free.