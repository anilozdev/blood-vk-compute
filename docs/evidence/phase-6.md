# Phase 6 Evidence (planning — awaiting approval)

Branch: `phase6` created from frozen `phase5` (`1adf309`). No Phase 6 implementation code written yet.

## Deferred Item Check (pre-existing finding)

The deferred teardown `SIGABRT` finding (intentional skip-destroy leak → `VUID-vkDestroyInstance-instance-00629` then `vkDeviceWaitIdle` on invalid device) **remains out of scope for Phase 6**. It is not reproducible in any normal / creation-failure cleanup path (verified in Phase 4 evidence, including `bad context options` and out-of-range device index paths, all with zero validation errors and no `SIGABRT`). Phase 6 does not schedule it; it stays documented/deferred unless explicitly scheduled by the owner.

## 1. Objectives (from `todo.md` Phase 6: Synchronization and batching)

1. Command stream that records several dispatches.
2. Buffer barriers from declared read/write access.
3. Timeline semaphores and asynchronous submit.
4. Safe resource retirement after GPU completion.
5. Handle timeout and device-lost.

**GATE 6 (from `todo.md`):**
- A chain of 100 dependent dispatches is correct over 1000 runs.
- Synchronization validation is clean.

## 2. Gate 6 criteria (defined BEFORE running)

| # | Criterion | Blood-based test (exact path) | C baseline | Negative control (temp copy; must fail for its own specific reason, not build/crash) |
|---|---|---|---|---|
| 1 | Command stream records several dispatches (N-buffered `CommandStream`): 4 frames in flight, `stream_next_slot` / `stream_mark_submitted` / `stream_wait_all` / `destroy_command_stream`; 100 dependent dispatches correct over 1000 runs on both devices | `gate6_sync_tests.blood` using `create_command_stream`, `stream_next_slot`, `stream_mark_submitted`, `stream_wait_all`, `dispatch` with 100-dispatch chain repeated 1000 times, CPU reference compare, `validation_error_count()==0` | `tools/gate6_c_baseline.c`: same chain via `VkCommandBuffer` + `VkFence` per slot, CPU reference compare, zero validation errors | NC1: skip `stream_wait_all` before `destroy_command_stream` in temp copy -> must FAIL with validation/`vkDestroy...` leak (right reason: in-flight resource destroyed) |
| 2 | Buffer barriers from declared read/write access: `batch_compute_barrier`, `batch_transfer_to_compute_barrier`, `batch_compute_to_transfer_barrier`, `batch_transfer_to_host_barrier` between dispatches; no data races, 0 validation errors | `gate6_sync_tests.blood` using `buffer_upload_bytes`, `batch_compute_barrier`, second dispatch reading prior output, read-back compare | C baseline using `VkMemoryBarrier`/`VkBufferMemoryBarrier` with matching src/dst stage masks | NC2: omit `batch_compute_barrier` between two dispatches (same buffer) -> must FAIL with validation error (`VUID-vkCmdDispatch...` / sync validation) or data mismatch |
| 3 | Timeline semaphores + asynchronous submit: `create_timeline_semaphore` (initial value), `batch_submit_signal_timeline`, `timeline_value`, `timeline_wait_host` with timeout; signal value observed exactly, wait returns on time, 0 validation errors | `gate6_sync_tests.blood` using `create_timeline_semaphore`, `batch_submit_signal_timeline`, `timeline_wait_host`, `timeline_value` | C baseline using `VK_KHR_timeline_semaphore` (`vkSignalSemaphore`/`vkWaitSemaphores`) | NC3: signal wrong value (one less) -> `timeline_wait_host` must FAIL with `VkErrorKind.Timeout` (right reason: timeout, not crash) |
| 4 | Safe resource retirement after GPU completion: `device_wait_idle` + `destroy_buffer`/`destroy_pipeline` after `stream_wait_all`; no use-after-destroy, live object count returns to 0 | `gate6_sync_tests.blood` asserting `device_live_object_count(dev)==0` and no validation errors | C baseline `vkDeviceWaitIdle` then destroy, check no validation errors | NC4: destroy buffer before `stream_wait_all` completes -> must FAIL with validation error or typed `InvalidState` (right reason: use-after-destroy) |
| 5 | Handle timeout and device-lost: `batch_wait` with 1 ns -> typed `VkErrorKind.Timeout`; `vkGetDeviceFaultInfoEXT`/`query_device_fault_info` path exercised (no fault expected -> no fault info); device-lost mapped to typed `VkErrorKind.DeviceLost` | `gate6_sync_tests.blood` using `batch_wait(mut batch, 1)`, `query_device_fault_info`; C baseline `vkWaitForFences` timeout | NC5: pass `0` timeout to `batch_wait` and assert success -> must FAIL (right reason: `VkErrorKind.Timeout`, not crash) |
| 6 | Regression protection: Gate 3, Gate 4, Gate 5 still green | `bash tools/gate3.sh local`, `bash tools/gate4.sh local`, `bash tools/gate5.sh local` | — | — |

## 3. Execution discipline & evidence

- Headless compute-only, sequential runs; explicit `--timeout 600` for the 100-dispatch x 1000-run chain and `--timeout 300` for others; no memory-pressure loops.
- `blood check` and `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c` must stay clean; `shaders/manifest.sha256` reproducible if any shaders change; zero Vulkan validation errors (including sync validation where enabled).
- All raw outputs (RED first if anything fails, then GREEN) saved verbatim to `docs/evidence/phase-6.md`.
- Final report uses the Gate 3/4/5 table format (`#`, `Criterion`, `Result`, `Exact code path executed`, `Measurement / evidence`), negative-controls summary, Gate 3/4/5 regression results, and final `git commit` hash.

**Awaiting plan approval before writing implementation code.**
