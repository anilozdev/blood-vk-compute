# Phase 4 Evidence (planning)

## Teardown SIGABRT check (mandatory, before Phase 4 implementation)

**Finding: the `SIGABRT` in the skip-destroy negative control is NOT reproducible in normal / non-intentional creation-failure cleanup paths.**

- Cause in negative control (`tools/gate3_blood_negative_destroy.sh`, temp copy): the test intentionally skipped `destroy_device`, then called `destroy_context(move ctx)` while `VkDevice` was still alive. Validation reported `VUID-vkDestroyInstance-instance-00629` ("All child objects that were created with instance ... must have been destroyed ... prior to destroying instance"). The leaked `Device` Blood value was then torn down by the runtime after its `VkInstance` had been destroyed, calling `destroy_device` -> `vkDeviceWaitIdle` on an invalid/already-destroyed device: `[Vulkan Loader] ERROR: vkDeviceWaitIdle: Invalid device [VUID-vkDeviceWaitIdle-device-parameter]`, followed by `blood crash: SIGABRT (signal 6)`. This is a consequence of the intentional double-invalid teardown of a leaked handle, not a normal cleanup path.
- Normal / failure cleanup verification (Blood library, lavapipe, `VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json`):
  - Out-of-range device index (`create_compute_device_by_index(ctx, 9999, ...)`) returns typed `VkError.InvalidArgument`; context remains usable; subsequent valid `create_compute_device(ctx)` + `destroy_device` + `destroy_context` completes with zero validation errors, no `SIGABRT`. Output: `ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0` (test `phase4 sigabrt check bad context options`).
  - Additional probe requesting all optional features (`phase4 sigabrt check failure paths`) also produced **no `SIGABRT`**, but exposed a **pre-existing unrelated validation defect** in `lib.blood` (`VUID-VkDeviceCreateInfo-pNext-pNext`: unexpected `VK_STRUCTURE_TYPE_SUBMIT_INFO_2` in device `pNext` chain when `synchronization2` feature is requested alongside cooperative matrix). Recorded here for visibility; not fixed in Phase 4 unless owner asks, and Gate 3 is frozen at `0ce8984`.

## Phase 4 plan (awaiting approval — no implementation code written)

Baseline frozen: branch `phase3` commit `0ce8984`; work branch `phase4` created from it. Gate 3 regression protection: `bash tools/gate3.sh local` must remain `PASS=9 FAIL=0 SKIP_RX=0` after Phase 4.

### 1. Objectives (from `todo.md` Phase 4: Buffers and memory)
1. Device-local, upload (host-visible), and readback buffer kinds.
2. Memory type selection, alignment and `nonCoherentAtomSize` handling.
3. Persistent mapping with bounds-checked typed copies.
4. Staging upload and download (via GPU command buffer where required for device-local buffers).
5. Block sub-allocator that respects `maxMemoryAllocationCount`.
6. Prevent use-after-destroy and destroy-while-in-flight.

*Note:* much of this exists in `lib.blood` / `runtime_ext.blood` (`create_buffer`, `MemoryPool`, `StagingBelt`, typed copies, `CommandBatch.in_flight`). Phase 4 will audit these against the criteria below and complete only the missing pieces, using Blood-based tests.

### 2. Gate 4 criteria (measurable PASS/FAIL, defined before running)

| # | Criterion | Blood-based test path | C baseline / negative controls |
|---|---|---|---|
| 1 | Byte-exact round trips for **1 B, odd sizes (3 B, 7 B, 255 B), 4 KiB, 1 MiB, 256 MiB** on both lavapipe and RX 9070 XT; validation errors == 0. | `gate4_buffer_tests.blood` using Blood `create_buffer`/`buffer_upload_bytes`/`buffer_read_bytes` (and staged path for device-local); explicit `--timeout` for 256 MiB. | C baseline: `tools/gate4_c_baseline.c` using Vulkan C API with equivalent buffer create/map/copy/read; compare byte equality and elapsed ms. Negative control: corrupt 1 byte in expected pattern -> must FAIL with byte mismatch (not build/crash). |
| 2 | Randomized allocate/free test (deterministic seed, ≥2000 ops) with **no overlapping ranges** and live object count returns to 0; validation errors == 0. | `gate4_pool_tests.blood` using Blood `MemoryPool` (`pool_alloc`, `pool_free`) + buffer creation; assert disjoint ranges and zero leaks. | C baseline: `tools/gate4_c_baseline.c` randomized allocator check with same seed/op count. Negative control: force overlapping allocation on temp copy -> must FAIL with overlap detected. |
| 3 | Out-of-memory returns a **typed Blood error** (`VkErrorKind.OutOfDeviceMemory` / `OutOfHostMemory`), no crash, no validation errors, and pool remains usable afterward. | `gate4_oom_tests.blood` via Blood allocation request larger than device `maxStorageBufferRange`/memory budget (with C baseline confirming limit), assert typed error. | C baseline: `tools/gate4_c_baseline.c` checks `vkAllocateMemory` returns `VK_ERROR_OUT_OF_DEVICE_MEMORY`/`VK_ERROR_OUT_OF_HOST_MEMORY`. Negative control: temp copy returning `VK_SUCCESS` for the OOM request must FAIL. |
| 4 | Buffer kind + alignment + `nonCoherentAtomSize` + persistent mapping + bounds-checked typed copies: every kind/type combination passes, non-coherent flush/invalidate exercised, out-of-bounds copy returns typed `VkError.BufferTooSmall`, use-after-destroy and destroy-while-in-flight are prevented (typed error or compile/lifetime guarantee). | `gate4_buffer_tests.blood` with Blood `create_buffer`, `buffer_upload_*_at`, `buffer_read_*_at`, `buffer_upload_staged`/`buffer_read_staged`, `CommandBatch.in_flight` guard. | C baseline checks alignment/atomSize from `VkPhysicalDeviceProperties`/`VkPhysicalDeviceMemoryProperties`. Negative control: temp copy removing the bounds check must FAIL with validation/out-of-bounds (not a build error). |
| 5 | Gate 3 regression: `bash tools/gate3.sh local` still exits 0 (`PASS=9 FAIL=0 SKIP_RX=0`). | Existing gate3 Blood tests. | — |

### 3. Timeouts & evidence
- Long loops and 256 MiB transfers use explicit `--timeout` flags (`blood test --engine native --timeout ...`). Cycle counts and thresholds are not weakened after running.
- All raw command outputs (RED first if anything fails, then GREEN) will be saved verbatim in `docs/evidence/phase-4.md`.
- Report format: per-item PASS/FAIL table showing exact code path executed, measurement results, negative controls, and final `git commit` hash.

**Awaiting plan approval before writing implementation code.**
