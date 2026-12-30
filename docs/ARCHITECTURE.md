# Architecture

## Design Principles
1. **Header-free C ABI**: `src/vk_helpers.c` uses only standard C headers (`<stdint.h>`, `<stddef.h>`, `<string.h>`, `<stdlib.h>`), guarded by C11 `_Static_assert` layout assertions for all manually serialized Vulkan structs.
2. **Zero `std.Unsafe` leakage**: Dynamically loaded Vulkan extension entry points (`vkGetInstanceProcAddr` / `vkGetDeviceProcAddr`) are wrapped in C trampolines (`bv_vk_*`), keeping callers free of `std.Unsafe`.
3. **Strict FFI buffer lifetime safety**: Raw pointers taken from Blood buffers via `bv_slice_ptr` / `bv_mut_slice_ptr` / `bv_u32_slice_ptr` are always anchored past the consuming FFI call via `keep(...)`.
4. **Thread-safe queue submission & in-flight guards**:
   - Striped atomic spinlocks (`bv_queue_lock` / `bv_queue_unlock`) enforce external host synchronization per `VkQueue`.
   - Atomic `VkCommandBuffer` in-flight tracking (`bv_cmd_set_in_flight` / `bv_cmd_is_in_flight`) prevents resetting or double-submitting active command buffers.
   - Atomic per-`VkDevice` live object counters (`bv_dev_track_obj` / `bv_dev_live_objects`) catch leaked handles before teardown.

## Module Layout
- `package.blood` — Package manifest (`1.0.0`, `tests` / `examples` / `default` batches).
- `ffi.blood` — Vulkan constants, `@repr(C)` structs, and `extern service VulkanFFI`.
- `lib.blood` — Core safe API (`Context`, `Device`, `Buffer`, `MemoryPool`, `PipelineCache`, `ComputePipeline`, `BindGroup`, `CommandBatch`, `TimelineSemaphore`, `TimestampPool`).
- `runtime_ext.blood` — `MemoryBudgetInfo` (`VK_EXT_memory_budget`), `StagingBelt` (fenced ring + chunking), `DescriptorArena`, `VK_KHR_push_descriptor`, indirect dispatch, Sync2, `VK_EXT_debug_utils`, `CoopMatrixShape`, and `Image2D`.
- `infra.blood` — `Sampler`, `DeviceFaultReport`, `HostAllocationStats`, `CommandStream`, pure-Blood `reflect_spirv`, `KernelRegistry`, and additional `with_*` RAII helpers.
- `ai_ops.blood` — Quantization packers (`Q8_0`, `Q4_0`, `BitNet b1.58`, GGUF-native `block_q8_0` & `block_q4_0`), push constant builders, and `KernelRegistry`-backed `op_*` dispatchers.
- `tensor.blood` — Block-aware `Tensor` views, DAG `ComputeGraph` memory planner & fusion pass, executable `graph_execute_add_silu_fused`, `MultiGpuContext` collectives, hardened `safetensors` & `GGUF` parsers, and streaming GPU loader.
- `bench.blood` — `TimestampPool`-based benchmarks and JSON telemetry formatting.
- `kernels.blood` / `src/vk_kernels.c` — Auto-generated embedded SPIR-V for 40 compute/AI/vision/signal kernels.
