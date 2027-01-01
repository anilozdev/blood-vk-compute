# Architecture

## Design Principles
1. **Runtime Vulkan loading**: `package.blood` does not link `libvulkan` at build time. `src/vk/loader.blood` resolves entry points with `dlopen` / `dlsym` and `@indirect` dispatch.
2. **Header-free C ABI shim**: `src/vk_helpers.c` uses only standard C headers (`<stdint.h>`, `<stddef.h>`, `<string.h>`, `<stdio.h>`, `<stdlib.h>`). Layout of bound structs is checked by the Gate 2 sentinel tools.
3. **Zero `std.Unsafe` in library sources and `examples/`**: Those files do not provide `std.Unsafe`. A standalone consumer `main` and the test harnesses provide `std.Unsafe` plus the Vulkan services, because Blood permits that capability only in the root program entry or in tests.
4. **Strict FFI buffer lifetime safety**: Raw pointers taken from Blood buffers via `bv_slice_ptr` / `bv_mut_slice_ptr` / `bv_u32_slice_ptr` are always anchored past the consuming FFI call via `keep(...)`.
5. **Thread-safe queue submission and in-flight guards**:
   - Striped atomic spinlocks (`bv_queue_lock` / `bv_queue_unlock`) enforce external host synchronization per `VkQueue`.
   - Atomic `VkCommandBuffer` in-flight tracking prevents resetting or double-submitting active command buffers.
   - Atomic per-`VkDevice` live object counters (`bv_dev_track_obj` / `bv_dev_live_objects`) catch leaked handles before teardown.
6. **Remaining C trampolines**: A small set of extension entry points (`bv_vk_create_debug_messenger`, push descriptors, cooperative-matrix properties, device-fault info, and related debug labels) still go through C trampolines in `src/vk_helpers.c`.

## Module Layout
- `package.blood` — Package manifest (`0.1.0`, `tests` / `examples` / `default` batches). Compiles `src/vk_helpers.c` only.
- `src/vk/ffi.blood` — Vulkan constants, `@repr(C)` structs, and `service VulkanFFI`.
- `src/vk/loader.blood` — `dlopen` / `dlsym` loader and dispatch tables.
- `lib.blood` — Core safe API (`Context`, `Device`, `Buffer`, `MemoryPool`, `PipelineCache`, `ComputePipeline`, `BindGroup`, `CommandBatch`, `TimelineSemaphore`, `TimestampPool`).
- `runtime_ext.blood` — `MemoryBudgetInfo` (`VK_EXT_memory_budget`), `StagingBelt` (fenced ring + chunking), `DescriptorArena`, `VK_KHR_push_descriptor`, indirect dispatch, Sync2, `VK_EXT_debug_utils`, `CoopMatrixShape`, and `Image2D`.
- `infra.blood` — `Sampler`, `DeviceFaultReport`, `HostAllocationStats`, `CommandStream`, pure-Blood `reflect_spirv`, `KernelRegistry`, and additional `with_*` RAII helpers.
- `ai_ops.blood` — Quantization packers (`Q8_0`, `Q4_0`, `BitNet b1.58`, GGUF-native `block_q8_0` & `block_q4_0`), push constant builders, and `KernelRegistry`-backed `op_*` dispatchers.
- `tensor.blood` — Block-aware `Tensor` views, DAG `ComputeGraph` memory planner & fusion pass, executable `graph_execute_add_silu_fused`, `MultiGpuContext` collectives, hardened `safetensors` & `GGUF` parsers, and streaming GPU loader.
- `llm_runner.blood` — LLaMA-like GGUF runner, sentencepiece tokenizer, and greedy text generation.
- `apps/` — Standalone consumer programs that provide the Vulkan session in `main`.
- `bench.blood` — `TimestampPool`-based benchmarks and JSON telemetry formatting.
- `kernels.blood` — Auto-generated embedded SPIR-V accessors for 48 compute/AI/vision/signal kernels.
- `src/vk_kernels.c` — Matching generated C arrays for C baseline tools and CI; not part of the Blood library link.
- `tests/` — Unit, loader, GPU integration, and Gate 3–9 tests.
