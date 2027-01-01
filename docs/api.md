# blood-vk-compute Public API (v0.1.0)

This document is the public API contract for `blood_vk_compute` version `0.1.0` (Blood toolchain `0.0.26`).
Library sources and `examples/` contain no `std.Unsafe`. A standalone consumer
program must still provide the Vulkan session in its own `main`, because Blood
allows `provide { std.Unsafe }` only in the root program entry or in tests.

## 0. Module scope and API counts

Public API counts are taken from current `pub fn` declarations in the `0.1.0` tree.
The Phase 9 evidence commit was `75ebca218c08df747c0201f4e90903f0ce523c56`. The
core `lib.blood` count is unchanged. `llm_runner.blood` is now a library source.

| Module file | `pub fn` count | Stability in `0.1.0` |
|---|---:|---|
| `lib.blood` | 144 | Core stable API documented in sections 1-7 |
| `runtime_ext.blood` | 41 | Experimental extension API |
| `infra.blood` | 33 | Infrastructure / helper API |
| `tensor.blood` | 29 | Tensor and graph API |
| `ai_ops.blood` | 74 | AI/ML operation API |
| `bench.blood` | 3 | Benchmark helper API |
| `kernels.blood` | 48 | Generated SPIR-V accessor API |
| `llm_runner.blood` | 16 | GGUF runner, tokenizer, and generation API |
| `src/vk/loader.blood` | 3 | Loader API |
| **Total** | **391** | 144 core + 247 non-core |

Core `0.1.0` API sections below document the 144 functions in `lib.blood`. The
remaining 247 functions are public but are not part of the minimal core contract;
their signatures live in the corresponding source files and are subject to change
in later releases.

## Session bootstrap

Every public Vulkan call declares `needs { VulkanFFI }`. A consumer `main` loads
the dispatch table and provides the services before calling the library:

```blood
let dispatch = provide { blood_vk_compute.Dl } { blood_vk_compute.vk_load_default() }
provide { std.Unsafe } {
    provide { blood_vk_compute.VulkanRaw, blood_vk_compute.VulkanHelpers, blood_vk_compute.LibC, blood_vk_compute.VulkanFFI.Loaded(dispatch) } {
        let ctx = blood_vk_compute.create_context()?
        // buffers, pipelines, dispatch
        blood_vk_compute.destroy_context(move ctx)
    }
}
```

The consumer package needs `ffi: Ffi {}` and must depend on `blood_vk_compute` with `allow_ffi: true`.
Runnable programs live in `apps/vector_add` and `apps/gguf_generate`.

## 1. Context

```blood
pub fn create_context() -> Context needs { VulkanFFI } fails { VkError }
pub fn create_context_with_options(opts: ContextOptions) -> Context needs { VulkanFFI } fails { VkError }
pub fn destroy_context(move ctx: Context) needs { VulkanFFI }
pub fn enumerate_devices(ctx: Context) -> Vec<DeviceInfo> needs { VulkanFFI } fails { VkError }
pub fn create_compute_device(ctx: Context) -> Device needs { VulkanFFI } fails { VkError }
pub fn create_compute_device_with_options(ctx: Context, opts: DeviceOptions) -> Device needs { VulkanFFI } fails { VkError }
pub fn create_compute_device_by_index(ctx: Context, device_index: u32, opts: DeviceOptions) -> Device needs { VulkanFFI } fails { VkError }
pub fn destroy_device(move dev: Device) needs { VulkanFFI }
```

`Context` owns the `VkInstance` and optional debug messenger. `Device` owns the
logical device and compute queue. Both are `linear`-owned: exactly one
`destroy_*` call per value.

`ContextOptions`:
- `validation: bool` (default false)
- `validation_required: bool` (default false) — fail creation if the validation layer is missing
- `debug_utils: bool` (default true)
- `api_version: u32` (default `VK_API_VERSION_1_3`)

`DeviceOptions`:
- `queue_preference: QueuePreference` (default `DefaultCompute`)
- `features: DeviceFeatures` (all default false; request only what you need)

`DeviceFeatures`: `float16`, `int8`, `int64`, `storage_16bit`, `storage_8bit`,
`buffer_device_address`, `timeline_semaphore`, `cooperative_matrix`,
`synchronization2`.

## 2. Buffer

```blood
pub fn create_storage_buffer(dev: Device, size: u64, kind: BufferKind) -> Buffer needs { VulkanFFI } fails { VkError }
pub fn create_uniform_buffer(dev: Device, size: u64) -> Buffer needs { VulkanFFI } fails { VkError }
pub fn create_buffer(dev: Device, size: u64, kind: BufferKind, usage: BufferUsage) -> Buffer needs { VulkanFFI } fails { VkError }
pub fn destroy_buffer(move buf: Buffer) needs { VulkanFFI }

pub fn buffer_upload_bytes(buf: Buffer, data: [u8]) -> () needs { VulkanFFI } fails { VkError }
pub fn buffer_upload_bytes_at(buf: Buffer, offset: u64, data: [u8]) -> () needs { VulkanFFI } fails { VkError }
pub fn buffer_read_bytes(buf: Buffer, mut out: [u8]) -> () needs { VulkanFFI } fails { VkError }
pub fn buffer_read_bytes_at(buf: Buffer, offset: u64, mut out: [u8]) -> () needs { VulkanFFI } fails { VkError }

pub fn buffer_upload_f32(buf: Buffer, data: [f32]) -> () needs { VulkanFFI } fails { VkError }
pub fn buffer_read_f32(buf: Buffer, mut out: [f32]) -> () needs { VulkanFFI } fails { VkError }

pub fn buffer_upload_staged(dev: Device, mut batch: CommandBatch, dst: Buffer, data: [u8]) -> () needs { VulkanFFI } fails { VkError }
pub fn buffer_read_staged(dev: Device, mut batch: CommandBatch, src: Buffer, mut out: [u8]) -> () needs { VulkanFFI } fails { VkError }
```

`BufferKind`: `HostVisible`, `DeviceLocal`, `DeviceLocalHostVisible`, `HostCached`.
`BufferUsage`: `Storage`, `Uniform`, `StagingSrc`, `StagingDst`.

Host-visible buffers are persistently mapped; `buffer_upload_bytes_at`/`buffer_read_bytes_at`
perform bounds checks (`VkErrorKind.BufferTooSmall` on overflow) and non-coherent
flush/invalidate using `nonCoherentAtomSize`. Out-of-memory returns
`VkErrorKind.OutOfDeviceMemory`.

## 3. Kernel (ComputePipeline)

```blood
pub fn create_compute_pipeline(dev: Device, spirv: [u8], binding_count: u32, push_constant_bytes: u32) -> ComputePipeline needs { VulkanFFI } fails { VkError }
pub fn create_compute_pipeline_cached(dev: Device, cache: PipelineCache, spirv: [u8], binding_count: u32, push_constant_bytes: u32) -> ComputePipeline needs { VulkanFFI } fails { VkError }
pub fn destroy_pipeline(move p: ComputePipeline) needs { VulkanFFI }

pub fn pipeline_bind_buffer(p: ComputePipeline, binding: u32, buf: Buffer) needs { VulkanFFI }
pub fn pipeline_binding_count(p: ComputePipeline) -> u32
pub fn pipeline_push_constant_bytes(p: ComputePipeline) -> u32

pub fn create_pipeline_cache(dev: Device, initial_data: [u8]) -> PipelineCache needs { VulkanFFI } fails { VkError }
pub fn destroy_pipeline_cache(move cache: PipelineCache) needs { VulkanFFI }
```

SPIR-V is validated by `validate_spirv` (size >= 20, multiple of 4, magic 0x07230203)
before `vkCreateShaderModule`. Push constants are checked against
`dev.info.max_push_constants_size`. Binding count is checked against the layout.

## 4. CommandStream / CommandBatch / Fence

```blood
pub fn create_command_batch(dev: Device) -> CommandBatch needs { VulkanFFI } fails { VkError }
pub fn destroy_command_batch(move batch: CommandBatch) needs { VulkanFFI }

pub fn batch_begin(mut batch: CommandBatch) -> () needs { VulkanFFI } fails { VkError }
pub fn batch_end(mut batch: CommandBatch) -> () needs { VulkanFFI } fails { VkError }
pub fn batch_submit(dev: Device, mut batch: CommandBatch) -> () needs { VulkanFFI } fails { VkError }
pub fn batch_submit_and_wait(dev: Device, mut batch: CommandBatch) -> () needs { VulkanFFI } fails { VkError }
pub fn batch_wait(mut batch: CommandBatch, timeout_ns: u64) -> () needs { VulkanFFI } fails { VkError }
pub fn batch_reset(mut batch: CommandBatch) -> () needs { VulkanFFI } fails { VkError }

pub fn batch_bind_pipeline(batch: CommandBatch, p: ComputePipeline) needs { VulkanFFI }
pub fn batch_bind_group(batch: CommandBatch, p: ComputePipeline, g: BindGroup) needs { VulkanFFI }
pub fn batch_dispatch(batch: CommandBatch, gx: u32, gy: u32, gz: u32) needs { VulkanFFI }
pub fn batch_compute_barrier(batch: CommandBatch) needs { VulkanFFI }
pub fn batch_transfer_to_compute_barrier(batch: CommandBatch) needs { VulkanFFI }
pub fn batch_compute_to_transfer_barrier(batch: CommandBatch) needs { VulkanFFI }
pub fn batch_transfer_to_host_barrier(batch: CommandBatch) needs { VulkanFFI }

pub fn dispatch(dev: Device, p: ComputePipeline, batch: CommandBatch, gx: u32, gy: u32, gz: u32) -> () needs { VulkanFFI } fails { VkError }
pub fn dispatch_with_push_constants(dev: Device, p: ComputePipeline, batch: CommandBatch, gx: u32, gy: u32, gz: u32, push: [u8]) -> () needs { VulkanFFI } fails { VkError }

pub fn create_command_stream(dev: Device, frames_in_flight: u32) -> CommandStream needs { VulkanFFI } fails { VkError }
pub fn stream_next_slot(mut stream: CommandStream) -> u64 needs { VulkanFFI } fails { VkError }
pub fn stream_mark_submitted(mut stream: CommandStream, idx: u64)
pub fn stream_wait_all(mut stream: CommandStream) -> () needs { VulkanFFI } fails { VkError }
pub fn destroy_command_stream(move stream: CommandStream) needs { VulkanFFI }
```

`CommandBatch` is single-use recording state with an `in_flight` guard: `batch_begin`/`batch_submit`/`batch_wait` enforce state machine invariants (`VkErrorKind.InvalidState` on misuse). `CommandStream` is an N-buffered ring over `CommandBatch` slots with wait-on-reuse.

`Fence` is owned by `CommandBatch` (created internally) and waited via `batch_wait`.

## 5. Effects and thread-safety

- Every public function that touches Vulkan declares `needs { VulkanFFI }`.
- Functions that can fail declare `fails { VkError }`.
- Pure helpers (`validate_spirv`, `checked_mul_u64`) have no `needs`/`fails`.
- Thread-safety: a single `CommandBatch`/`Buffer`/`ComputePipeline` must not be used concurrently from multiple threads without external synchronization. `VulkanFFI` service instances are `shareable` only for read-only operations; mutation (submit, map, upload) requires external locking. The `bv_queue_lock`/`bv_queue_unlock` helpers serialize queue submission.

## 6. Misuse returns clear errors

- `create_buffer(dev, 0, ...)` -> `VkErrorKind.InvalidArgument`
- OOB `buffer_upload_bytes_at` -> `VkErrorKind.BufferTooSmall`
- OOB binding -> `VkErrorKind.BindingOutOfRange`
- Over-limit push constants -> `VkErrorKind.PushConstantOutOfRange`
- Dispatch with zero dimension -> `VkErrorKind.InvalidArgument`
- Over-limit dispatch dimensions -> `VkErrorKind.InvalidArgument`
- Submit without `batch_end` -> `VkErrorKind.InvalidState`
- `batch_wait` with 1 ns while in flight -> `VkErrorKind.Timeout`
- OOM allocation -> `VkErrorKind.OutOfDeviceMemory`

## 7. Examples

See `examples/vector_add.blood`, `examples/saxpy.blood`, `examples/reduction.blood`.
Those example functions contain no `std.Unsafe`; the Gate 7 harness provides the
Vulkan session. Standalone programs under `apps/` provide that session in `main`.

Higher-level calls used by real programs, outside the 144 core functions:

```blood
pub fn op_rmsnorm_f32(...)
pub fn parse_gguf_model(bytes: [u8]) -> GgufModel needs { VulkanFFI } fails { VkError }
pub fn create_gguf_llm_runner(dev: Device, gguf_path: str, max_seq: u32) -> GgufLlmRunner needs { VulkanFFI, std.sys.Fs } fails { VkError }
pub fn run_gguf_generation_tokens(dev: Device, gguf_path: str, prompt: str, max_new_tokens: u32) -> Vec<u32> needs { VulkanFFI, std.sys.Fs } fails { VkError }
pub fn run_gguf_text_generation(dev: Device, gguf_path: str, prompt: str, max_new_tokens: u32) -> str needs { VulkanFFI, std.sys.Fs } fails { VkError }
pub fn llm_tokenize(tok: LlmTokenizer, prompt: str) -> Vec<u32>
```

`op_*` signatures are in `ai_ops.blood`. GGUF parsing is in `tensor.blood`. The
LLaMA runner is in `llm_runner.blood`. `apps/gguf_generate` calls
`run_gguf_generation_tokens` and prints the detokenized text plus token ids.

## 8. Complete core API reference (lib.blood)

All public functions in lib.blood. Signatures reproduced verbatim from source.

```blood
pub fn vk_error(code: i32) -> VkError
pub fn vk_error_message(err: VkError) -> str
pub fn checked_mul_u64(a: u64, b: u64) -> u64 fails
pub fn vk_ok(code: i32) -> () fails
pub fn align_up(value: u64, alignment: u64) -> u64
pub fn score_device_type(device_type: u32) -> u32
pub fn validate_spirv(spirv: [u8]) -> () fails
pub fn f32_to_f16_bits(x: f32) -> u16
pub fn f16_bits_to_f32(h: u16) -> f32
pub fn f32_to_bf16_bits(x: f32) -> u16
pub fn bf16_bits_to_f32(b: u16) -> f32
pub fn context_handle(ctx: Context) -> u64
pub fn context_api_version(ctx: Context) -> u32
pub fn context_validation_enabled(ctx: Context) -> bool
pub fn device_handle(dev: Device) -> u64
pub fn device_queue_family(dev: Device) -> u32
pub fn device_info(dev: Device) -> DeviceInfo
pub fn buffer_handle(buf: Buffer) -> u64
pub fn buffer_size(buf: Buffer) -> u64
pub fn buffer_kind(buf: Buffer) -> BufferKind
pub fn buffer_is_mapped(buf: Buffer) -> bool
pub fn pipeline_handle(p: ComputePipeline) -> u64
pub fn pipeline_binding_count(p: ComputePipeline) -> u32
pub fn pipeline_push_constant_bytes(p: ComputePipeline) -> u32
pub fn create_context() -> Context needs
pub fn create_context_with_options(opts: ContextOptions) -> Context needs
pub fn destroy_context(move ctx: Context) needs
pub fn enumerate_devices(ctx: Context) -> Vec<DeviceInfo> needs
pub fn create_compute_device(ctx: Context) -> Device needs
pub fn create_compute_device_with_options(ctx: Context, opts: DeviceOptions) -> Device needs
pub fn create_compute_device_by_index(ctx: Context, device_index: u32, opts: DeviceOptions) -> Device needs
pub fn device_live_object_count(dev: Device) -> i32 needs
pub fn device_wait_idle(dev: Device) -> () needs
pub fn destroy_device(move dev: Device) needs
pub fn create_storage_buffer(dev: Device, size: u64, kind: BufferKind) -> Buffer needs
pub fn create_uniform_buffer(dev: Device, size: u64) -> Buffer needs
pub fn create_buffer(dev: Device, size: u64, kind: BufferKind, usage: BufferUsage) -> Buffer needs
pub fn buffer_device_address(dev: Device, buf: Buffer) -> u64 needs
pub fn destroy_buffer(move buf: Buffer) needs
pub fn buffer_upload_bytes(buf: Buffer, data: [u8]) -> () needs
pub fn buffer_upload_bytes_at(buf: Buffer, offset: u64, data: [u8]) -> () needs
pub fn buffer_read_bytes(buf: Buffer, mut out: [u8]) -> () needs
pub fn buffer_read_bytes_at(buf: Buffer, offset: u64, mut out: [u8]) -> () needs
pub fn buffer_upload_i8(buf: Buffer, data: [i8]) -> () needs
pub fn buffer_read_i8(buf: Buffer, mut out: [i8]) -> () needs
pub fn buffer_upload_u16(buf: Buffer, data: [u16]) -> () needs
pub fn buffer_read_u16(buf: Buffer, mut out: [u16]) -> () needs
pub fn buffer_upload_i16(buf: Buffer, data: [i16]) -> () needs
pub fn buffer_read_i16(buf: Buffer, mut out: [i16]) -> () needs
pub fn buffer_upload_i32(buf: Buffer, data: [i32]) -> () needs
pub fn buffer_read_i32(buf: Buffer, mut out: [i32]) -> () needs
pub fn buffer_upload_u32(buf: Buffer, data: [u32]) -> () needs
pub fn buffer_read_u32(buf: Buffer, mut out: [u32]) -> () needs
pub fn buffer_upload_i64(buf: Buffer, data: [i64]) -> () needs
pub fn buffer_read_i64(buf: Buffer, mut out: [i64]) -> () needs
pub fn buffer_upload_u64(buf: Buffer, data: [u64]) -> () needs
pub fn buffer_read_u64(buf: Buffer, mut out: [u64]) -> () needs
pub fn buffer_upload_f32(buf: Buffer, data: [f32]) -> () needs
pub fn buffer_read_f32(buf: Buffer, mut out: [f32]) -> () needs
pub fn buffer_upload_f64(buf: Buffer, data: [f64]) -> () needs
pub fn buffer_read_f64(buf: Buffer, mut out: [f64]) -> () needs
pub fn buffer_upload_f16_from_f32(buf: Buffer, data: [f32]) -> () needs
pub fn buffer_read_f16_to_f32(buf: Buffer, mut out: [f32]) -> () needs
pub fn buffer_upload_bf16_from_f32(buf: Buffer, data: [f32]) -> () needs
pub fn buffer_read_bf16_to_f32(buf: Buffer, mut out: [f32]) -> () needs
pub fn buffer_upload_staged(dev: Device, mut batch: CommandBatch, dst: Buffer, data: [u8]) -> () needs
pub fn buffer_read_staged(dev: Device, mut batch: CommandBatch, src: Buffer, mut out: [u8]) -> () needs
pub fn buffer_upload_f32_staged(dev: Device, mut batch: CommandBatch, dst: Buffer, data: [f32]) -> () needs
pub fn buffer_read_f32_staged(dev: Device, mut batch: CommandBatch, src: Buffer, mut out: [f32]) -> () needs
pub fn buffer_upload_u32_staged(dev: Device, mut batch: CommandBatch, dst: Buffer, data: [u32]) -> () needs
pub fn buffer_read_u32_staged(dev: Device, mut batch: CommandBatch, src: Buffer, mut out: [u32]) -> () needs
pub fn create_memory_pool(dev: Device, block_size: u64, kind: BufferKind) -> MemoryPool needs
pub fn pool_alloc(mut pool: MemoryPool, size: u64) -> BufferSlice needs
pub fn pool_free(mut pool: MemoryPool, slice: BufferSlice)
pub fn pool_reset(mut pool: MemoryPool)
pub fn slice_upload_f32(slice: BufferSlice, data: [f32]) -> () needs
pub fn slice_read_f32(slice: BufferSlice, mut out: [f32]) -> () needs
pub fn destroy_memory_pool(move pool: MemoryPool) needs
pub fn create_pipeline_cache(dev: Device, initial_data: [u8]) -> PipelineCache needs
pub fn pipeline_cache_data(cache: PipelineCache) -> std.bytes.Bytes needs
pub fn save_pipeline_cache(cache: PipelineCache, path: str) -> () needs
pub fn validate_pipeline_cache_header(dev: Device, data: [u8]) -> bool needs
pub fn merge_pipeline_caches(dev: Device, dst: PipelineCache, srcs: [PipelineCache]) -> () needs
pub fn load_pipeline_cache(dev: Device, path: str) -> PipelineCache needs
pub fn destroy_pipeline_cache(move cache: PipelineCache) needs
pub fn load_spirv_file(path: str) -> std.bytes.Bytes needs
pub fn create_compute_pipeline(dev: Device, spirv: [u8], binding_count: u32, push_constant_bytes: u32) -> ComputePipeline needs
pub fn create_compute_pipeline_cached(dev: Device, cache: PipelineCache, spirv: [u8], binding_count: u32, push_constant_bytes: u32) -> ComputePipeline needs
pub fn pipeline_bind_buffer(p: ComputePipeline, binding: u32, buf: Buffer) needs
pub fn try_pipeline_bind_buffer(p: ComputePipeline, binding: u32, buf: Buffer) -> () needs
pub fn try_pipeline_bind_buffer_range(p: ComputePipeline, binding: u32, buf: Buffer, offset: u64, range: u64) -> () needs
pub fn try_pipeline_bind_slice(p: ComputePipeline, binding: u32, slice: BufferSlice) -> () needs
pub fn try_pipeline_bind_tensor(p: ComputePipeline, binding: u32, t: Tensor) -> () needs
pub fn destroy_pipeline(move p: ComputePipeline) needs
pub fn batch_alloc_bind_group(mut batch: CommandBatch, dev: Device, p: ComputePipeline) -> BindGroup needs
pub fn create_bind_group(dev: Device, p: ComputePipeline) -> BindGroup needs
pub fn bind_group_set_buffer(group: BindGroup, binding: u32, buf: Buffer) -> () needs
pub fn bind_group_set_buffer_range(group: BindGroup, binding: u32, buf: Buffer, offset: u64, range: u64) -> () needs
pub fn bind_group_set_slice(group: BindGroup, binding: u32, slice: BufferSlice) -> () needs
pub fn bind_group_set_tensor(group: BindGroup, binding: u32, t: Tensor) -> () needs
pub fn destroy_bind_group(move group: BindGroup) needs
pub fn batch_desc_pool_count(batch: CommandBatch) -> u64
pub fn create_command_batch_with_desc_capacity(dev: Device, desc_max_sets: u32) -> CommandBatch needs
pub fn create_command_batch(dev: Device) -> CommandBatch needs
pub fn batch_track_bind_group(mut batch: CommandBatch, move group: BindGroup)
pub fn batch_release_transient_bind_groups(mut batch: CommandBatch) needs
pub fn destroy_command_batch(move batch: CommandBatch) needs
pub fn batch_begin(mut batch: CommandBatch) -> () needs
pub fn batch_begin_reusable(mut batch: CommandBatch) -> () needs
pub fn batch_bind_pipeline(batch: CommandBatch, p: ComputePipeline) needs
pub fn batch_bind_group(batch: CommandBatch, p: ComputePipeline, group: BindGroup) needs
pub fn batch_push_constants(batch: CommandBatch, p: ComputePipeline, data: [u8]) -> () needs
pub fn batch_dispatch(batch: CommandBatch, gx: u32, gy: u32, gz: u32) needs
pub fn batch_copy_buffer(batch: CommandBatch, src: Buffer, dst: Buffer, src_offset: u64, dst_offset: u64, size: u64) needs
pub fn batch_compute_barrier(batch: CommandBatch) needs
pub fn batch_transfer_to_compute_barrier(batch: CommandBatch) needs
pub fn batch_compute_to_transfer_barrier(batch: CommandBatch) needs
pub fn batch_transfer_to_host_barrier(batch: CommandBatch) needs
pub fn batch_memory_barrier(batch: CommandBatch, src_stage: u32, dst_stage: u32, src_access: u32, dst_access: u32) needs
pub fn batch_end(mut batch: CommandBatch) -> () needs
pub fn batch_submit(dev: Device, mut batch: CommandBatch) -> () needs
pub fn batch_is_ready(batch: CommandBatch) -> bool needs
pub fn batch_wait(mut batch: CommandBatch, timeout_ns: u64) -> () needs
pub fn batch_submit_and_wait(dev: Device, mut batch: CommandBatch) -> () needs
pub fn batch_reset(mut batch: CommandBatch) -> () needs
pub fn dispatch(dev: Device, p: ComputePipeline, batch: CommandBatch, gx: u32, gy: u32, gz: u32) -> () needs
pub fn dispatch_with_push_constants(dev: Device, p: ComputePipeline, batch: CommandBatch, gx: u32, gy: u32, gz: u32, push: [u8]) -> () needs
pub fn create_timeline_semaphore(dev: Device, initial_value: u64) -> TimelineSemaphore needs
pub fn timeline_value(sem: TimelineSemaphore) -> u64 needs
pub fn timeline_signal_host(sem: TimelineSemaphore, value: u64) -> () needs
pub fn timeline_wait_host(sem: TimelineSemaphore, value: u64, timeout_ns: u64) -> () needs
pub fn batch_submit_signal_timeline(dev: Device, mut batch: CommandBatch, sem: TimelineSemaphore, signal_value: u64) -> () needs
pub fn destroy_timeline_semaphore(move sem: TimelineSemaphore) needs
pub fn create_timestamp_pool(dev: Device, query_count: u32) -> TimestampPool needs
pub fn batch_reset_timestamps(batch: CommandBatch, ts: TimestampPool, first_query: u32, count: u32) needs
pub fn batch_write_timestamp(batch: CommandBatch, ts: TimestampPool, query_index: u32, stage: u32) needs
pub fn timestamp_elapsed_ns(ts: TimestampPool, start_query: u32, end_query: u32) -> f64 needs
pub fn destroy_timestamp_pool(move ts: TimestampPool) needs
pub fn with_context<R, E>(f: Context -> R from
pub fn with_device<R, E>(ctx: Context, f: Device -> R from
pub fn with_storage_buffer<R, E>(dev: Device, size: u64, kind: BufferKind, f: Buffer -> R from
pub fn with_command_batch<R, E>(dev: Device, f: (mut CommandBatch) -> R from
```
