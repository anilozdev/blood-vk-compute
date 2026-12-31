# Phase 8 Evidence (planning — awaiting approval)

Branch: `phase8` created from frozen `phase7` (`f31caf6`). No Phase 8 implementation code written yet.

## Deferred Item Check (pre-existing finding)

The teardown `SIGABRT` finding (intentional skip-destroy leak) **remains out of scope for Phase 8** and stays documented/deferred (no normal path reproduces it).

## 1. Objectives (from `todo.md` Phase 8: Compute kernels and performance)

1. Kernels: fill, copy, saxpy, reduce, prefix sum, matrix multiply (existing: `contiguous_copy`, `kernel_saxpy_f32_spirv`, `kernel_reduce_sum_f32_spirv`, `kernel_prefix_sum_f32_spirv`, `kernel_matmul_f32_spirv`; `batch_fill_buffer` covers fill via `vkCmdFillBuffer`).
2. GPU timestamp queries (existing: `TimestampPool`, `batch_write_timestamp`, `timestamp_elapsed_ns`).
3. Subgroup and workgroup size tuning from device limits (`dev.info.max_workgroup_size_*`, `max_workgroup_invocations`, `max_compute_shared_memory_size`).
4. Benchmarks for transfer, dispatch latency and matmul GFLOPS (`bench.blood`: `bench_matmul_f32`, `bench_bandwidth_h2d`, `benchmark_result_to_json`).
5. Compare matmul and dispatch latency against an equivalent C baseline with the same SPIR-V.

**GATE 8 (from `todo.md`):**
- Every kernel matches its CPU reference across edge sizes and seeds, within a documented float tolerance.
- `bench/RESULTS.md` has device, driver, command, median and variance.
- Any overhead above 10% over C is profiled and explained.

## 2. Gate 8 criteria (defined BEFORE running)

| # | Criterion | Blood-based test (exact path) | C baseline | Negative control (temp copy; must fail for its own specific reason, not build/crash) |
|---|---|---|---|---|
| 1 | Fill + copy kernels: `batch_fill_buffer` (vkCmdFillBuffer) and `contiguous_copy` kernel match CPU reference for 1 B, odd sizes, 4 KiB, 1 MiB on both devices; 0 validation errors | `gate8_kernel_tests.blood` (`create_storage_buffer`, `batch_fill_buffer`, `buffer_read_bytes` compare; `contiguous_copy` kernel dispatch + read-back compare) lavapipe + RX 9070 XT | `tools/gate8_c_baseline.c` (vkCmdFillBuffer + vkCmdCopyBuffer) | NC1: wrong fill value in temp copy -> must FAIL with byte mismatch |
| 2 | SAXPY kernel matches CPU reference for n in {1, 7, 64, 1024, 65536} with seeds {0,1,42} on both devices; tolerance 0 (exact for these inputs) | `gate8_kernel_tests.blood` (`kernel_saxpy_f32_spirv`, push constants alpha=2.0, n, dispatch, read-back, CPU reference `2.0*x[i]+y[i]`) | C baseline using same SPIR-V | NC2: alpha push constant wrong (3.0 instead of 2.0) in temp copy -> must FAIL with element mismatch |
| 3 | Reduce (sum) kernel matches CPU reference for n in {1, 63, 64, 65, 1024, 65537} on both devices; float tolerance 1e-3 relative | `gate8_kernel_tests.blood` (`kernel_reduce_sum_f32_spirv`, two-pass or single workgroup) | C baseline using same SPIR-V | NC3: wrong reduction (sum of squares) in temp copy -> must FAIL with value mismatch |
| 4 | Prefix sum (inclusive) matches CPU reference for n in {1, 63, 64, 65, 1024} on both devices; tolerance 1e-3 relative | `gate8_kernel_tests.blood` (`kernel_prefix_sum_f32_spirv`) | C baseline using same SPIR-V | NC4: off-by-one in prefix (exclusive) in temp copy -> must FAIL with element mismatch |
| 5 | Matrix multiply (16x16 tiled) matches CPU reference for (M,N,K) in {(1,1,1),(16,16,16),(32,32,32),(64,64,64),(100,100,100)} on both devices; tolerance 1e-3 relative | `gate8_kernel_tests.blood` (`kernel_matmul_f32_spirv`, A/B/C buffers, CPU reference triple loop) | `tools/gate8_c_baseline.c` matmul with same SPIR-V + CPU reference | NC5: wrong tile size / transpose in temp copy -> must FAIL with element mismatch |
| 6 | GPU timestamp queries: `create_timestamp_pool`, `batch_write_timestamp`, `timestamp_elapsed_ns` returns > 0 ns for a dispatch on both devices | `gate8_kernel_tests.blood` (timestamp pool, dispatch, read elapsed) | C baseline `vkCmdWriteTimestamp` + `vkGetQueryPoolResults` | NC6: read timestamps before `device_wait_idle` -> must FAIL with `VK_NOT_READY`/typed error or invalid elapsed |
| 7 | Subgroup/workgroup tuning: select `local_size_x` from `dev.info.max_workgroup_size_x`/`max_workgroup_invocations`/`max_compute_shared_memory_size`; dispatch succeeds with chosen size | `gate8_kernel_tests.blood` (tune local size, dispatch, verify result) | — | NC7: request local size exceeding device max -> must FAIL with `VkErrorKind.InvalidArgument` or validation error |
| 8 | Benchmarks: `bench_matmul_f32`, `bench_bandwidth_h2d` produce JSON with device, driver, command, median, variance; overhead vs C within 10% or explained | `gate8_bench_tests.blood` (`bench_matmul_f32`, `bench_bandwidth_h2d`, `benchmark_result_to_json`) | `tools/gate8_c_baseline.c` matmul + transfer timing | NC8: inject 10x slowdown in Blood path in temp copy -> overhead > 10% reported (informational, not a hard fail) |
| 9 | Regression protection: Gate 3, 4, 5, 6, 7 still green | `bash tools/gate3.sh local`, `gate4.sh local`, `gate5.sh local`, `gate6.sh local`, `gate7.sh local` | — | — |

## 3. Execution discipline & evidence

- Headless compute-only, sequential runs; explicit `--timeout 600` for 65536-element/64x64 matmul and `--timeout 300` for others; no memory-pressure loops.
- `blood check` and `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c` clean; `shaders/manifest.sha256` reproducible if any shaders change; zero Vulkan validation errors (including sync validation where enabled).
- All raw outputs (RED first if anything fails, then GREEN) saved verbatim to `docs/evidence/phase-8.md`.
- Final report uses the Gate 3–7 table format (`#`, `Criterion`, `Result`, `Exact code path executed`, `Measurement / evidence`), negative-controls summary, Gate 3–7 regression results, and final `git commit` hash.

**Awaiting plan approval before writing implementation code.**
