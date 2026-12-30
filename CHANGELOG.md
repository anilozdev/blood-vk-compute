# Changelog

## [1.1.0-dev] - Unreleased

### Added
- Tensor-based async `record_op_*` API (single-batch recording into begun `CommandBatch`) and `TensorRecorder` convenience.
- `try_pipeline_bind_buffer_range` / `try_pipeline_bind_slice` / `try_pipeline_bind_tensor` for slice/offset-aware binding.
- New shaders/kernels: `flash_attention2` (tiled FlashAttention-2, LDS KV tiling + online softmax) and `matmul_coopmat_tiled` (multi-subgroup LDS-tiled CoopMat f16->f32, 32x32 tile).
- GGUF LLM runner (`llm_runner.blood`): config/metadata parsing, GGUF tokenizer metadata (tokens/merges/scores) with BPE/greedy/byte fallback, Q8_0/Q4_0 direct quantized projection path, batched prefill submission, decode loop, `run_gguf_text_generation`.
- Example: `examples/gguf_text_gen.blood`.
- Native GPU test for tensor record-op single-batch + FlashAttention-2 parity.

### Notes
- Native full suite passes on AMD RADV/GFX1201 (`passed=31 failed=0`); real-model E2E and llama.cpp parity benchmarking remain external blockers.


All notable changes to `blood-vk-compute` are documented in this file.

## [1.0.0] - 2026-12-30

### Added
- **P9 Correctness & Spec Hardening**: `CommandBatch` `in_flight` state tracking (mirrored atomically in C via `bv_cmd_set_in_flight`), `StagingBelt` fenced tail tracking & automatic multi-chunk fallback, exact `create_bind_group` descriptor pool sizing for all 6 descriptor types, full 3-way bidirectional `MemoryPool` coalescing + tombstone compaction + `pool_trim`, overflow-checked `checked_mul_u64`, `nonCoherentAtomSize` clamping to `allocation_size`, alignment & dispatch-limit checks, C11 `_Static_assert` ABI layout assertions, and `device_wait_idle` / `device_live_object_count`.
- **P10 Resilience & Resource Management**: `VK_EXT_device_fault` `query_device_fault_info`, live `VK_EXT_memory_budget` querying, `create_storage_buffer_with_fallback`, portable header-free striped atomic queue locks (`bv_queue_lock`/`bv_queue_unlock`), `CommandStream` N-buffered submission ring, `PipelineCache` header validation (`validate_pipeline_cache_header`) & `merge_pipeline_caches`, and host allocation telemetry hooks (`bv_alloc_callbacks_ptr`).
- **P11 Infrastructure**: `Sampler` (`CombinedImageSampler`), pure-Blood `reflect_spirv` & `create_compute_pipeline_auto`, persistent `KernelRegistry`, compact C-embedded `src/vk_kernels.c` + `shaders/manifest.sha256`, and `spirv-opt -O` optimization in `tools/compile_shaders.py`.
- **P12 Kernel Suite (40 validated shaders)**: Upgraded `attention` (`head_dim <= 256` + sliding window), `rope` (multi-token, LLaMA/NeoX modes, YaRN `freq_scale`), bank-conflict-free `matmul` and tiled `batched_matmul`; added `gemm_q8_0`, `gemm_q4_0`, `gemv_q4_k`, `add_rmsnorm`, `kv_cache_update`, `top_k_sampling`, `elementwise_binary`, `elementwise_unary`, `cast`, `contiguous_copy`, `prefix_sum`, `radix_sort`, `conv2d`, `groupnorm`, `pool2d_resize`, `fft_1d`, `adamw`, and `image_sample_bilinear`.
- **P13 Graph & Loaders**: Block-aware `tensor_nbytes` & `byte_offset`-safe tensor transfers, hardened `parse_safetensors_entries` (non-overlapping bounds & overflow checks), `graph_count_add_rmsnorm_fusions`, `graph_execute_add_silu_fused`, and `multi_gpu_all_reduce_sum_f32`.
- **P14 API & Examples**: `KernelRegistry`-backed `op_*` dispatchers, `vk_error_message`, expanded `with_*` RAII helpers, and `examples/{llm_inference,vision_pipeline,multi_gpu_bench}.blood`.
- **P15/P16 Testing, CI & Docs**: `tools/test_c_helpers.c` ASan/UBSan harness, expanded **28/28** passing test suite (13 VM + 15 native GPU), `bench_bandwidth_h2d` + JSON telemetry export, removed legacy `src/vector_add.comp`, added `LICENSE`, `CHANGELOG.md`, `CONTRIBUTING.md`, `docs/`, and cross-platform CI matrix (`linux-lavapipe`, `macos-moltenvk`, `windows-latest`).

## [0.3.0] - 2026-12-30
- Completed P5–P8 milestones (dynamic proc loading, `StagingBelt`, `DescriptorArena`, `VK_KHR_push_descriptor`, cooperative matrix `f16->f32`, quantized LLM GEMV, `Tensor`, `ComputeGraph` planner, `MultiGpuContext`, `Image2D`, `VK_EXT_debug_utils`, `bench_matmul_f32`).

## [0.2.0] - 2026-12-30
- Completed P0–P4 milestones (safety checks, Vulkan 1.2/1.3 negotiation, staging transfers, `MemoryPool`, `TimelineSemaphore`, `TimestampPool`, `PipelineCache`, `SpecConstantU32`, BDA, `f16`/`bf16`, reference shaders, CI).
