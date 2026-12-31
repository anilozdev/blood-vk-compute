# blood-vk-compute

> **Status:** `blood-vk-compute` `0.1.0` (Blood toolchain `0.0.26`). APIs remain subject to change until a stable release.

General-purpose, headless Vulkan compute library for **Blood** (`v0.0.26`).

`blood-vk-compute` wraps Vulkan compute behind a typed Blood API (no raw pointers in public signatures) for buffer/pipeline/command-batch workflows: staging uploads, SSBO storage, push constants, barriers, fences, and SPIR-V compute kernels.

## Core abstractions

- `Context` / `Device` — Vulkan instance + compute device selection.
- `Buffer` / typed slices — GPU buffer allocation, upload/readback, host-visible/device-local paths.
- `ComputePipeline` — SPIR-V module + pipeline layout/bindings.
- `CommandBatch` — record/submit/wait/reset command buffers; batch-scoped descriptor pool with bulk reset (growing pool list on OOM/fragmented).

## Layout

```text
ffi.blood                  # Vulkan FFI declarations / C ABI surface
lib.blood                  # Core compute API (Context/Device/Buffer/Pipeline/CommandBatch)
runtime_ext.blood          # Runtime extensions/helpers
infra.blood                # Infrastructure utilities
tensor.blood               # Tensor/buffer helpers
ai_ops.blood               # Compute/ML op kernels (general)
kernels.blood              # Kernel dispatch helpers
bench.blood                # Bench helpers
examples/
  vector_add.blood         # Minimal compute pipeline + buffer upload/readback
  saxpy.blood              # SAXPY compute kernel dispatch
  reduction.blood          # Reduction kernel dispatch
  vision_pipeline.blood    # Image load/process pipeline example
  llm_inference.blood      # LLM inference example
  llm_runner.blood         # GGUF/LLM runner example (built on core API)
  gguf_text_gen.blood      # GGUF text generation example
  multi_gpu_bench.blood    # Multi-GPU benchmark example
  vs_raw_vulkan_bench.blood # Blood vs raw Vulkan benchmark example
src/
  vk_helpers.c             # C helpers
  vk_kernels.c             # C kernel helpers
*_tests.blood              # Native/VM tests
```

## Commands

```sh
# Type/check
~/.blood/toolchains/v0.0.26/blood check

# Native tests (includes 16x CommandBatch reuse + descriptor-pool overflow tests)
~/.blood/toolchains/v0.0.26/blood test --engine native

# Validation (example)
VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation ~/.blood/toolchains/v0.0.26/blood test --engine native
```

## Notes

- Target: any Vulkan-capable GPU (feature/extension gated where supported).
- GGUF/LLM code is kept under `examples/` as an API consumer example; core library remains general-purpose Vulkan compute.
