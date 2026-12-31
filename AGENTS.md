# blood-vk-compute — Agent Handoff Note

## Overview
Blood (`v0.0.26`) headless Vulkan compute (GPGPU / AI / Vision / Signal) library package (`blood_vk_compute`, version **`1.0.0`**).
Goal: zero-overhead, safe, production-grade wrapper over the Vulkan C API with no dependency on `<vulkan/vulkan.h>` or OS headers at C compile time.

## Current State (Verified)
- `blood check` passes (`ok: check`) on Blood `0.0.26`.
- `blood test --engine vm -k vk_` passes **13/13** pure unit/fuzz tests (15 GPU tests refused in VM as expected).
- `blood test --engine native` passes **28/28** tests on `AMD Radeon RX 9070 XT (RADV GFX1201)` + `AMD Ryzen 9 9950X` dual-GPU setup (including `VK_LAYER_KHRONOS_validation` zero-error check).
- `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c` passes with zero warnings and all C11 `_Static_assert` ABI layout assertions green.
- `clang -Wall -Wextra -Werror -fsanitize=address,undefined src/vk_helpers.c tools/test_c_helpers.c -o /tmp/test_vk_helpers && /tmp/test_vk_helpers` passes (`test_c_helpers: OK`).
- All **40** GLSL shaders in `shaders/` compile via `python3 tools/compile_shaders.py` (`glslangValidator` -> `spirv-opt -O` -> `spirv-val`) with SHA-256 hashes in `shaders/manifest.sha256`.
- Language policy: **All repository files, comments, docs, and tests must be written in English.**

## Layout (Single Source of Truth)
- `package.blood` — Manifest (`1.0.0`; `tests`, `examples`, and `default` batches; compiles `src/vk_helpers.c` & `src/vk_kernels.c`; links `vulkan` / `vulkan-1`).
- `ffi.blood` — `@repr(C)` Vulkan structs/constants + `extern service VulkanFFI`.
- `lib.blood` — Core safe API (context/device options, `Buffer`, `MemoryPool` with 3-way coalescing, `PipelineCache` validation/merge, `ComputePipeline`, `BindGroup` exact pool sizing, `CommandBatch` `in_flight` guard, `TimelineSemaphore`, `TimestampPool`, `checked_mul_u64`, `vk_error_message`).
- `runtime_ext.blood` — Live `VK_EXT_memory_budget`, `pool_trim`, `StagingBelt` (fenced tail + multi-chunk), `DescriptorArena`, `VK_KHR_push_descriptor`, indirect dispatch, fill/update, Sync2, `VK_EXT_debug_utils`, `CoopMatrixShape`, `Image2D`.
- `infra.blood` — `Sampler`, `DeviceFaultReport`, `HostAllocationStats`, `CommandStream`, pure-Blood `reflect_spirv`, `KernelRegistry`, and additional `with_*` RAII helpers.
- `ai_ops.blood` — Quantization packers (`Q8_0`, `Q4_0`, `BitNet b1.58`, GGUF-native `block_q8_0`/`block_q4_0`), push constant builders, and `KernelRegistry`-backed `op_*` dispatchers.
- `tensor.blood` — Block-aware `Tensor`, `ComputeGraph` planner & fusion pass, `graph_execute_add_silu_fused`, `MultiGpuContext` all-reduce, hardened `parse_safetensors_entries`, `parse_gguf_header`, and streaming GPU loader.
- `bench.blood` — `bench_matmul_f32`, `bench_bandwidth_h2d`, and `benchmark_result_to_json`.
- `kernels.blood` / `src/vk_kernels.c` — Auto-generated embedded SPIR-V for **40** compute/AI/vision/signal kernels.
- `src/vk_helpers.c` — Header-free standard-C helpers with overflow guards, C11 `_Static_assert` ABI checks, striped atomic queue locks, atomic in-flight command buffer tracking, live object leak counters, and optional `VkAllocationCallbacks` telemetry.
- `examples/` — `llm_inference.blood`, `vision_pipeline.blood`, `multi_gpu_bench.blood`.
- `tools/` — `compile_shaders.py`, `test_c_helpers.c`.
- `docs/` — `ARCHITECTURE.md`, `KERNELS.md`, `SAFETY_AND_SECURITY.md`.
- `unit_tests.blood` / `gpu_integration_tests.blood` — 13 VM unit/fuzz tests + 15 native GPU integration tests (**28 total**).
- `LICENSE`, `CHANGELOG.md`, `CONTRIBUTING.md`, `README.md`, `todo.md`, `.github/workflows/ci.yml`.
