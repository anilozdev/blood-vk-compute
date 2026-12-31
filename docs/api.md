# blood-vk-compute Public API (v0.1.0)

This document is the public API contract for `blood_vk_compute` version `0.1.0` (Blood toolchain `0.0.26`).
All examples and user code must use only the symbols listed here. `std.Unsafe` is
never required in user code.

## 0. Module scope and API counts

Public API counts are taken from `pub fn` declarations in the source files at commit `75ebca218c08df747c0201f4e90903f0ce523c56`:

| Module file | `pub fn` count | Stability in `0.1.0` |
|---|---:|---|
| `lib.blood` | 144 | Core stable API documented in sections 1-7 |
| `runtime_ext.blood` | 41 | Experimental extension API |
| `infra.blood` | 33 | Infrastructure / helper API |
| `tensor.blood` | 29 | Tensor and graph API |
| `ai_ops.blood` | 74 | AI/ML operation API |
| `bench.blood` | 3 | Benchmark helper API |
| `kernels.blood` | 48 | Generated SPIR-V accessor API |
| `src/vk/loader.blood` | 3 | Loader API |
| **Total** | **375** | 144 core + 231 non-core |

Core `0.1.0` API sections below document the 144 functions in `lib.blood`. The
remaining 231 functions are public but are not part of the minimal core contract;
their signatures live in the corresponding source files and are subject to change
in later releases.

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
All examples use only the symbols in this document and contain no `std.Unsafe`.