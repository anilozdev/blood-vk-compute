# blood-vk-compute — Agent Handoff Note

## Overview
Blood (`v0.0.26`) headless Vulkan compute (GPGPU / AI / Vision / Signal) library package (`blood_vk_compute`, version **`0.1.0`**).
Goal: a typed, safe wrapper over the Vulkan compute API. The C ABI shim in `src/vk_helpers.c` uses only standard C headers; Vulkan is loaded at runtime through `src/vk/loader.blood`.

## Current State
- Package version is `0.1.0` (`package.blood`). Tag `v0.1.0` exists; later commits on `main` are documented under `CHANGELOG.md` `Unreleased`.
- `blood check` is the type-check gate on Blood `0.0.26`.
- Tests live under `tests/`: **18** VM unit/fuzz tests, **22** native GPU integration tests, **2** loader error tests, and Gate 3–9 tests (**105** named tests total).
- Native GPU tests require a Vulkan device. GitHub CI uses Mesa lavapipe. Local Gate PASS requires both lavapipe and the RX 9070 XT.
- `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c` must stay warning-free.
- All **48** GLSL shaders in `shaders/` compile via `python3 tools/compile_shaders.py` (`glslangValidator` -> `spirv-opt -O` -> `spirv-val`) with SHA-256 hashes in `shaders/manifest.sha256`.
- Language policy: **All repository files, comments, docs, and tests must be written in English.**
- Gate rule: a SKIP is never a pass. Do not modify Gate 3–9 tests or thresholds.

## Layout (Single Source of Truth)
- `package.blood` — Manifest (`0.1.0`; `tests`, `examples`, and `default` batches; compiles `src/vk_helpers.c` only; does not link `vulkan` at build time).
- `src/vk/ffi.blood` — Vulkan constants, `@repr(C)` structs, and `service VulkanFFI`.
- `src/vk/loader.blood` — Runtime `dlopen` / `dlsym` dispatch tables for `libvulkan`.
- `lib.blood` — Core safe API (context/device options, `Buffer`, `MemoryPool` with 3-way coalescing, `PipelineCache` validation/merge, `ComputePipeline`, `BindGroup` exact pool sizing, `CommandBatch` `in_flight` guard, `TimelineSemaphore`, `TimestampPool`, `checked_mul_u64`, `vk_error_message`). 144 public functions.
- `runtime_ext.blood` — Live `VK_EXT_memory_budget`, `pool_trim`, `StagingBelt` (fenced tail + multi-chunk), `DescriptorArena`, `VK_KHR_push_descriptor`, indirect dispatch, fill/update, Sync2, `VK_EXT_debug_utils`, `CoopMatrixShape`, `Image2D`.
- `infra.blood` — `Sampler`, `DeviceFaultReport`, `HostAllocationStats`, `CommandStream`, pure-Blood `reflect_spirv`, `KernelRegistry`, and additional `with_*` RAII helpers.
- `ai_ops.blood` — Quantization packers (`Q8_0`, `Q4_0`, `BitNet b1.58`, GGUF-native `block_q8_0`/`block_q4_0`), push constant builders, and `KernelRegistry`-backed `op_*` dispatchers.
- `tensor.blood` — Block-aware `Tensor`, `ComputeGraph` planner & fusion pass, `graph_execute_add_silu_fused`, `MultiGpuContext` all-reduce, hardened `parse_safetensors_entries`, `parse_gguf_header`, and streaming GPU loader.
- `bench.blood` — `bench_matmul_f32`, `bench_bandwidth_h2d`, and `benchmark_result_to_json`.
- `kernels.blood` — Auto-generated embedded SPIR-V accessors for **48** compute/AI/vision/signal kernels.
- `src/vk_kernels.c` — Generated C-embedded SPIR-V used by C baseline tools and CI shader checks; not compiled into the Blood library build.
- `src/vk_helpers.c` — Standard-C helpers for slice/struct conversion, physical-device parsing, remaining `bv_vk_*` trampolines, queue locks, in-flight tracking, and leak counters.
- `llm_runner.blood` — LLaMA GGUF loader, sentencepiece tokenizer, and greedy generation.
- `workspace.blood` — Workspace root for the library plus consumer apps.
- `apps/vector_add` — Standalone vector-add consumer.
- `apps/gguf_generate` — CLI that takes a GGUF path, prompt, and token count.
- `examples/` — `vector_add`, `saxpy`, `reduction`, `llm_inference`, `gguf_text_gen`, `vision_pipeline`, `multi_gpu_bench`, `vs_raw_vulkan_bench`.
- `tests/` — unit, loader, GPU integration, and Gate 3–9 tests.
- `tests/fixtures/tiny_llama_q8_0.gguf` — Handwritten llama fixture for CI parse, tokenize, and one forward pass.
- `tools/` — shader compile, layout sentinel, C baselines, and Gate 2–9 runners.
- `docs/` — living docs plus historical `docs/evidence/` and `docs/blockers/`.
- `LICENSE`, `CHANGELOG.md`, `CONTRIBUTING.md`, `README.md`, `todo.md`, `.github/workflows/ci.yml`.
