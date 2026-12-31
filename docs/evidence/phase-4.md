# Phase 4 Evidence (Blood-based Gate 4)

## Teardown SIGABRT check (mandatory, before Phase 4 implementation)
**Finding: the `SIGABRT` in the skip-destroy negative control is NOT reproducible in normal / non-intentional creation-failure cleanup paths.**
- Negative-control cause: intentionally skipped `destroy_device`, then called `destroy_context` while `VkDevice` was alive -> `VUID-vkDestroyInstance-instance-00629`; leaked `Device` torn down against destroyed instance -> `[Vulkan Loader] ERROR: vkDeviceWaitIdle: Invalid device [VUID-vkDeviceWaitIdle-device-parameter]`, `SIGABRT (signal 6)`. This is a consequence of the intentional double-invalid teardown, not a normal cleanup path.
- Normal failure-path check (Blood, lavapipe): out-of-range device index (`create_compute_device_by_index(ctx, 9999, ...)`) returns typed `VkError.InvalidArgument`, context remains usable, valid create/destroy had zero validation errors and **no SIGABRT** (`passed=1 failed=0`).
- Pre-existing unrelated finding (documented, NOT touched): all-features probe produced **no SIGABRT**, but exposed `VUID-VkDeviceCreateInfo-pNext-pNext` (`VK_STRUCTURE_TYPE_SUBMIT_INFO_2` in device `pNext` when `synchronization2` + cooperative matrix requested). Remains as-is; Gate 3 files untouched except regression run.

## Approved plan & criteria (from commit `c09be81`)
Objectives: device-local/upload/readback buffer kinds; memory type selection, alignment and `nonCoherentAtomSize`; persistent mapping + bounds-checked typed copies; staging upload/download; block sub-allocator respecting `maxMemoryAllocationCount`; prevent use-after-destroy / destroy-while-in-flight.
Implementation in Phase 4: added `DeviceInfo.max_memory_allocation_size` (queried via `VkPhysicalDeviceMaintenance3Properties` through `vkGetPhysicalDeviceProperties2` in `VulkanFFI.bv_pd_max_mem_alloc_size`); added typed `OutOfDeviceMemory` pre-check for over-limit allocations in `create_buffer` and `create_raw_storage_buffer` (lib.blood); added test-only C helpers and FFI bindings; added `gate4_buffer_tests.blood` + `tools/gate4_c_baseline.c` + `tools/gate4.sh`. Existing `create_buffer`, `MemoryPool` (3-way coalescing), `buffer_upload_staged`/`buffer_read_staged`, `ensure_host_writable`, `CommandBatch.in_flight` guard were audited and exercised.

## Thresholds / timeouts (stated before runs)
- Byte-exact equality (no tolerance) for 1 B, 3 B, 7 B, 255 B, 4 KiB, 1 MiB, 256 MiB; 0 validation errors.
- Randomized alloc/free: >=2000 ops (2500 run), 0 overlapping ranges within the same Vulkan buffer, 0 validation errors.
- OOM: typed `VkErrorKind.OutOfDeviceMemory`, no crash, 0 validation errors, small allocation succeeds afterward.
- Explicit `--timeout 600` for 256 MiB / 2500-op loops and `--timeout 300` for others.
- Runs are headless compute-only (no swapchain/presentation); no memory-pressure loops.

## Report (Gate 3 table format)
| # | Criterion | Result | Exact code path executed | Measurement / evidence |
|---|---|---|---|---|
| 1 | Byte-exact round trips 1B, 3B, 7B, 255B, 4KiB, 1MiB, 256MiB on both devices; 0 validation errors | PASS | Blood `gate4_buffer_tests.blood` (`create_buffer` -> `bv_fill_pattern` -> `buffer_upload_bytes`/`buffer_read_bytes` for `HostVisible`; `buffer_upload_staged`/`buffer_read_staged` via `CommandBatch` for `DeviceLocal`); C baseline `tools/gate4_c_baseline.c` (`vkCreateBuffer`/`vkAllocateMemory`/map/memcpy) | All 7 sizes x 2 modes x 2 devices byte-exact (`ok=1 first_diff=0`); C baseline all 14 `C_ROUNDTRIP_OK=1`, `C_VALIDATION_ERRORS=0` |
| 2 | Randomized alloc/free >=2000 ops, no overlapping ranges | PASS | Blood `pool_alloc`/`pool_free`/`pool_reset` (`MemoryPool`, `gate4 blood pool_random lavapipe`/`rx9070xt`); C baseline `tools/gate4_c_baseline.c pool` (free-list allocator, same seed 0x12345678) | Blood 2500 ops lavapipe: 1731 allocs / 769 frees / 0 overlaps; RX 9070 XT: 0 overlaps; C baseline 2000 ops: 1427 allocs / 573 frees / 0 overlaps, `C_VALIDATION_ERRORS=0` |
| 3 | Out-of-memory returns typed Blood error | PASS | Blood `create_buffer` pre-check using `VulkanFFI.bv_pd_max_mem_alloc_size` (`VkPhysicalDeviceMaintenance3Properties`), `gate4 blood oom lavapipe`/`rx9070xt`; C baseline `tools/gate4_c_baseline.c oom` | lavapipe `max_alloc=2147483648`, request 2147487744 -> `VkErrorKind.OutOfDeviceMemory`; RX 9070 XT `max_alloc=4294967292`, request 4294971388 -> `VkErrorKind.OutOfDeviceMemory`; small buffer succeeds afterward; 0 validation errors |
| 4 | Buffer kinds, alignment/atomSize, persistent mapping, bounds checks, in-flight guards | PASS | Blood `create_buffer` (HostVisible, DeviceLocal, DeviceLocalHostVisible, HostCached), `buffer_upload_bytes_at`/`buffer_read_bytes_at`, `ensure_host_writable`, `batch_submit`/`batch_begin` in-flight guard (`gate4 blood buffer_kinds lavapipe`/`rx9070xt`) | lavapipe `non_coherent_atom_size=64 min_ssbo_align=16`; RX 9070 XT `non_coherent_atom_size=64 min_ssbo_align=4`; 4 kinds, odd-offset round trips, `BufferTooSmall` for OOB offset/length, `InvalidState` while in flight, `device_live_object_count=0`, 0 validation errors |
| 5 | Gate 3 regression (`bash tools/gate3.sh local`) | PASS | Gate 3 Blood tests + C baselines | Final line: `PASS=9 FAIL=0 SKIP_RX=0` / `GATE 3: PASS` |

## Negative controls (temp copy in Blood, all failed for their own reason)
| # | Injection | Result | Reason |
|---|---|---|---|
| NC1 | Compare against corrupted expected pattern in roundtrip | PASS (gate fails) | `GATE4_ROUNDTRIP ... ok=0 first_diff=...` -> byte mismatch; no build/crash |
| NC2 | Force cross-block overlap check in pool test | PASS (gate fails) | `GATE4_POOL ... overlaps > 0` and assertion failure -> overlap detected |
| NC3 | Remove `OutOfDeviceMemory` pre-check from `create_buffer` in temp copy | PASS (gate fails) | no typed `OutOfDeviceMemory` / validation failure; no build/crash |
| NC4 | Remove bounds check in `ensure_host_writable` in temp copy | PASS (gate fails) | validation/type failure; no build/crash |

## Full raw output: `bash tools/gate4.sh local`
```text
== GATE 4 (mode=local) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 4: PASS). Only local mode with both devices may print GATE 4: PASS.
CODE: Blood tests = gate4_buffer_tests.blood (Blood library); C baseline = tools/gate4_c_baseline.c (Vulkan C API); negative controls = temp-copy Blood patches.
== criterion 1: byte-exact round trips (host + staged) + C baseline ==
PASS: C baseline roundtrip lavapipe 1B ok, validation=0
PASS: C baseline roundtrip lavapipe 3B ok, validation=0
PASS: C baseline roundtrip lavapipe 7B ok, validation=0
PASS: C baseline roundtrip lavapipe 255B ok, validation=0
PASS: C baseline roundtrip lavapipe 4096B ok, validation=0
PASS: C baseline roundtrip lavapipe 1048576B ok, validation=0
PASS: C baseline roundtrip lavapipe 268435456B ok, validation=0
PASS: Blood host roundtrips (1B..256MiB) lavapipe, 0 validation errors
GATE4_ROUNDTRIP label=host_lavapipe size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=268435456 ok=1 first_diff=0\n
PASS: Blood staged roundtrips (1B..256MiB) lavapipe, 0 validation errors
GATE4_ROUNDTRIP label=staged_lavapipe size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=268435456 ok=1 first_diff=0\n
PASS: C baseline roundtrip rx9070xt 1B ok, validation=0
PASS: C baseline roundtrip rx9070xt 3B ok, validation=0
PASS: C baseline roundtrip rx9070xt 7B ok, validation=0
PASS: C baseline roundtrip rx9070xt 255B ok, validation=0
PASS: C baseline roundtrip rx9070xt 4096B ok, validation=0
PASS: C baseline roundtrip rx9070xt 1048576B ok, validation=0
PASS: C baseline roundtrip rx9070xt 268435456B ok, validation=0
PASS: Blood host roundtrips (1B..256MiB) rx9070xt, 0 validation errors
GATE4_ROUNDTRIP label=host_rx9070xt size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=268435456 ok=1 first_diff=0\n
PASS: Blood staged roundtrips (1B..256MiB) rx9070xt, 0 validation errors
GATE4_ROUNDTRIP label=staged_rx9070xt size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=268435456 ok=1 first_diff=0\n
== criterion 2: randomized alloc/free (2500 ops, >=2000) with no overlapping ranges ==
PASS: C baseline randomized pool lavapipe (2000 ops, 0 overlaps)
C_POOL_OPS=2000
C_POOL_ALLOCS=1427
C_POOL_FREES=573
C_POOL_LIVE=854
C_POOL_OVERLAPS=0
C_VALIDATION_ERRORS=0
PASS: Blood MemoryPool randomized alloc/free lavapipe (2500 ops, 0 overlaps, zero validation errors)
GATE4_POOL label=pool_lavapipe allocs=1731 frees=769 overlaps=0\n
PASS: Blood MemoryPool randomized alloc/free rx9070xt (2500 ops, 0 overlaps, zero validation errors)
GATE4_POOL label=pool_rx9070xt allocs=1731 frees=769 overlaps=0\n
== criterion 3: out-of-memory returns typed Blood error ==
PASS: C baseline OOM limit lavapipe
C_MAX_MEMORY_ALLOCATION_SIZE=2147483648
C_OOM_REQUEST_BYTES=2147487744
C_VALIDATION_ERRORS=0
PASS: Blood OOM typed error (OutOfDeviceMemory) lavapipe, pool usable, 0 validation errors
GATE4_OOM label=oom_lavapipe request=2147487744 max_alloc=2147483648 typed_error=OutOfDeviceMemory
PASS: C baseline OOM limit rx9070xt
C_MAX_MEMORY_ALLOCATION_SIZE=4294967292
C_OOM_REQUEST_BYTES=4294971388
C_VALIDATION_ERRORS=0
PASS: Blood OOM typed error (OutOfDeviceMemory) rx9070xt, pool usable, 0 validation errors
GATE4_OOM label=oom_rx9070xt request=4294971388 max_alloc=4294967292 typed_error=OutOfDeviceMemory
== criterion 4: buffer kinds, alignment/atomSize, persistent mapping, bounds + in-flight guards ==
PASS: Blood buffer kinds + atomSize/alignment + bounds + in-flight guard lavapipe
GATE4_KINDS label=kinds_lavapipe non_coherent_atom_size=64 min_ssbo_align=16 kinds=4 bounds=ok in_flight=ok
PASS: Blood buffer kinds + atomSize/alignment + bounds + in-flight guard rx9070xt
GATE4_KINDS label=kinds_rx9070xt non_coherent_atom_size=64 min_ssbo_align=4 kinds=4 bounds=ok in_flight=ok
== negative controls (Blood, temp copy) ==
PASS: negative control 1: byte corruption makes criterion 1 fail (right reason: byte mismatch)
PASS: negative control 2: forced overlapping ranges make criterion 2 fail (right reason: overlap detected)
PASS: negative control 3: removing OOM guard makes criterion 3 fail (right reason: no typed OutOfDeviceMemory / validation)
PASS: negative control 4: removing bounds check makes criterion 4 fail (right reason: validation/type error)
== SUMMARY ==
PASS=31 FAIL=0 SKIP_RX=0
GATE 4: PASS
```

## Full raw output: `bash tools/gate4.sh lavapipe` (CI-mode partial)
```text
== GATE 4 (mode=lavapipe) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 4: PASS). Only local mode with both devices may print GATE 4: PASS.
CODE: Blood tests = gate4_buffer_tests.blood (Blood library); C baseline = tools/gate4_c_baseline.c (Vulkan C API); negative controls = temp-copy Blood patches.
== criterion 1: byte-exact round trips (host + staged) + C baseline ==
PASS: C baseline roundtrip lavapipe 1B ok, validation=0
PASS: C baseline roundtrip lavapipe 3B ok, validation=0
PASS: C baseline roundtrip lavapipe 7B ok, validation=0
PASS: C baseline roundtrip lavapipe 255B ok, validation=0
PASS: C baseline roundtrip lavapipe 4096B ok, validation=0
PASS: C baseline roundtrip lavapipe 1048576B ok, validation=0
PASS: C baseline roundtrip lavapipe 268435456B ok, validation=0
PASS: Blood host roundtrips (1B..256MiB) lavapipe, 0 validation errors
GATE4_ROUNDTRIP label=host_lavapipe size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=268435456 ok=1 first_diff=0\n
PASS: Blood staged roundtrips (1B..256MiB) lavapipe, 0 validation errors
GATE4_ROUNDTRIP label=staged_lavapipe size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=268435456 ok=1 first_diff=0\n
SKIP: RX 9070 XT criterion 1 (mode=lavapipe; SKIP is never a pass)
== criterion 2: randomized alloc/free (2500 ops, >=2000) with no overlapping ranges ==
PASS: C baseline randomized pool lavapipe (2000 ops, 0 overlaps)
C_POOL_OPS=2000
C_POOL_ALLOCS=1427
C_POOL_FREES=573
C_POOL_LIVE=854
C_POOL_OVERLAPS=0
C_VALIDATION_ERRORS=0
PASS: Blood MemoryPool randomized alloc/free lavapipe (2500 ops, 0 overlaps, zero validation errors)
GATE4_POOL label=pool_lavapipe allocs=1731 frees=769 overlaps=0\n
SKIP: RX 9070 XT criterion 2 (mode=lavapipe; SKIP is never a pass)
== criterion 3: out-of-memory returns typed Blood error ==
PASS: C baseline OOM limit lavapipe
C_MAX_MEMORY_ALLOCATION_SIZE=2147483648
C_OOM_REQUEST_BYTES=2147487744
C_VALIDATION_ERRORS=0
PASS: Blood OOM typed error (OutOfDeviceMemory) lavapipe, pool usable, 0 validation errors
GATE4_OOM label=oom_lavapipe request=2147487744 max_alloc=2147483648 typed_error=OutOfDeviceMemory
SKIP: RX 9070 XT criterion 3 (mode=lavapipe; SKIP is never a pass)
== criterion 4: buffer kinds, alignment/atomSize, persistent mapping, bounds + in-flight guards ==
PASS: Blood buffer kinds + atomSize/alignment + bounds + in-flight guard lavapipe
GATE4_KINDS label=kinds_lavapipe non_coherent_atom_size=64 min_ssbo_align=16 kinds=4 bounds=ok in_flight=ok
SKIP: RX 9070 XT criterion 4 (mode=lavapipe; SKIP is never a pass)
== negative controls (Blood, temp copy) ==
PASS: negative control 1: byte corruption makes criterion 1 fail (right reason: byte mismatch)
PASS: negative control 2: forced overlapping ranges make criterion 2 fail (right reason: overlap detected)
PASS: negative control 3: removing OOM guard makes criterion 3 fail (right reason: no typed OutOfDeviceMemory / validation)
PASS: negative control 4: removing bounds check makes criterion 4 fail (right reason: validation/type error)
== SUMMARY ==
PASS=18 FAIL=0 SKIP_RX=1
LAVAPIPE PARTIAL
```

## Full raw output: Gate 3 regression `bash tools/gate3.sh local`
```text
== GATE 3 (mode=local) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 3: PASS). Only local mode with both devices may print GATE 3: PASS.
MEMORY_GROWTH_THRESHOLD_KB=4096 (Blood_delta - C_delta <= 4096 kB, fixed before run)
== item 1: devices listed and explicitly selectable ==
CODE: tools/gate3_device_select.c (C helper for enumeration/selection only)
PASS: lavapipe listed and explicitly selectable
DEVICE[0] name=AMD Radeon RX 9070 XT (RADV GFX1201) type=2
DEVICE[1] name=AMD Ryzen 9 9950X 16-Core Processor (RADV RAPHAEL_MENDOCINO) type=1
DEVICE[2] name=llvmpipe (LLVM 23.1.7, 256 bits) type=4
SELECTED name=llvmpipe (LLVM 23.1.7, 256 bits) qf=0
PASS: RX 9070 XT listed and explicitly selectable
DEVICE[0] name=AMD Radeon RX 9070 XT (RADV GFX1201) type=2
SELECTED name=AMD Radeon RX 9070 XT (RADV GFX1201) qf=0
== item 2: 1000 create/destroy cycles, zero validation errors ==
CODE: gate3_blood_tests.blood :: gate3 blood create_destroy_1000 lavapipe (Blood library; each cycle creates+destroys context AND device)
PASS: Blood 1000 cycles lavapipe zero validation errors
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
CODE: gate3_blood_tests.blood :: gate3 blood create_destroy_1000 rx9070xt (Blood library; each cycle creates+destroys context AND device)
PASS: Blood 1000 cycles RX 9070 XT zero validation errors
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
== item 3: no steady memory growth (Blood vs C baseline) ==
CODE: gate3_blood_tests.blood (Blood library) + tools/gate3_mem_baseline.c (C baseline). Each cycle creates+destroys context(instance) AND device.
C_BASELINE_LAVAPIPE: C_BASELINE_RSS0_KB=67484 C_BASELINE_RSS1_KB=67704 C_BASELINE_RSS2_KB=71292 C_BASELINE_DELTA_KB=3588 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=llvmpipe 
BLOOD_LAVAPIPE: RSS1=68668 RSS2=72304 DELTA=3636 (C_DELTA=3588)
BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=48 (threshold 4096)
PASS: lavapipe Blood growth minus C growth <= 4096kB (48kB)
C_BASELINE_RX9070XT: C_BASELINE_RSS0_KB=33328 C_BASELINE_RSS1_KB=33708 C_BASELINE_RSS2_KB=36684 C_BASELINE_DELTA_KB=2976 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=9070 
BLOOD_RX9070XT: RSS1=34532 RSS2=37576 DELTA=3044 (C_DELTA=2976)
BLOOD_MINUS_C_DELTA_KB_RX9070XT=68 (threshold 4096)
PASS: RX 9070 XT Blood growth minus C growth <= 4096kB (68kB)
== item 4: failure at each creation step cleans up correctly ==
CODE: gate3_blood_tests.blood :: gate3 blood cleanup_creation_failure (Blood library)
PASS: Blood cleanup on creation failure (bad index) + clean cycle zero validation errors
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
== item 5: negative controls (Blood, temp copy) ==
CODE: tools/gate3_blood_negative_destroy.sh (Blood: skip destroy_device -> must fail with validation/leak)
PASS: negative control (Blood): skip-destroy fails for right reason (validation/leak)


[Vulkan Loader] ERROR:          vkDeviceWaitIdle: Invalid device [VUID-vkDeviceWaitIdle-device-parameter]
blood crash: SIGABRT (signal 6) addr=0x3e8000a1809
backtrace:
  #0 0x7fa97a4ae4eb

  rerun: blood test 'blood_vk_compute.gate3 blood negative skip_destroy' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
NEGATIVE_CONTROL_OK: skip-destroy caused validation/leak failure (right reason)
CODE: tools/gate3_blood_negative_leak.sh (Blood: per-cycle host memory leak -> must make item 3 fail / exceed threshold)
PASS: negative control (Blood): per-cycle host memory leak makes item 3 fail (right reason: memory growth > threshold)
BLOOD_RSS0_KB=74480
BLOOD_RSS1_KB=142684
BLOOD_RSS2_KB=724656
BLOOD_DELTA_KB=581972

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
C_BASELINE_DELTA_KB=3964
BLOOD_LEAK_RSS1_KB=142684 BLOOD_LEAK_RSS2_KB=724656 BLOOD_LEAK_DELTA_KB=581972
BLOOD_MINUS_C_DELTA_KB=578008 (threshold 4096)
NEGATIVE_CONTROL_OK: leaky Blood run exceeds threshold (578008kB > 4096kB) => item 3 would FAIL (right reason: memory growth)
== SUMMARY ==
PASS=9 FAIL=0 SKIP_RX=0
GATE 3: PASS
```

## Key individual raw outputs
### Blood roundtrips host lavapipe
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood roundtrips host lavapipe (depth 0, Direct) native
  pass cases=1
GATE4_ROUNDTRIP label=host_lavapipe size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_lavapipe size=268435456 ok=1 first_diff=0\n
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### Blood roundtrips staged lavapipe
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood roundtrips staged lavapipe (depth 0, Direct) native
  pass cases=1
GATE4_ROUNDTRIP label=staged_lavapipe size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_lavapipe size=268435456 ok=1 first_diff=0\n
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### Blood roundtrips host rx9070xt
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood roundtrips host rx9070xt (depth 0, Direct) native
  pass cases=1
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
GATE4_ROUNDTRIP label=host_rx9070xt size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=host_rx9070xt size=268435456 ok=1 first_diff=0\n
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### Blood roundtrips staged rx9070xt
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood roundtrips staged rx9070xt (depth 0, Direct) native
  pass cases=1
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
GATE4_ROUNDTRIP label=staged_rx9070xt size=1 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=3 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=7 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=255 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=4096 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=1048576 ok=1 first_diff=0\nGATE4_ROUNDTRIP label=staged_rx9070xt size=268435456 ok=1 first_diff=0\n
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### C baseline roundtrip lavapipe 256MiB
```text
C_DEVICE=llvmpipe (LLVM 23.1.7, 256 bits)
C_NON_COHERENT_ATOM_SIZE=64
C_MIN_STORAGE_OFFSET_ALIGNMENT=16
C_MAX_MEMORY_ALLOCATION_COUNT=4294967295
C_MAX_STORAGE_BUFFER_RANGE=134217728
C_ROUNDTRIP_SIZE=268435456
C_ROUNDTRIP_OK=1
C_ROUNDTRIP_EXIT=0
C_VALIDATION_ERRORS=0
```
### C baseline roundtrip rx9070xt 256MiB
```text
WARNING: radv is not a conformant Vulkan implementation, testing use only.
C_DEVICE=AMD Radeon RX 9070 XT (RADV GFX1201)
C_NON_COHERENT_ATOM_SIZE=64
C_MIN_STORAGE_OFFSET_ALIGNMENT=4
C_MAX_MEMORY_ALLOCATION_COUNT=4294967295
C_MAX_STORAGE_BUFFER_RANGE=4294967295
C_ROUNDTRIP_SIZE=268435456
C_ROUNDTRIP_OK=1
C_ROUNDTRIP_EXIT=0
C_VALIDATION_ERRORS=0
```
### C baseline pool lavapipe
```text
C_DEVICE=llvmpipe (LLVM 23.1.7, 256 bits)
C_NON_COHERENT_ATOM_SIZE=64
C_MIN_STORAGE_OFFSET_ALIGNMENT=16
C_MAX_MEMORY_ALLOCATION_COUNT=4294967295
C_MAX_STORAGE_BUFFER_RANGE=134217728
C_POOL_OPS=2000
C_POOL_ALLOCS=1427
C_POOL_FREES=573
C_POOL_LIVE=854
C_POOL_OVERLAPS=0
C_VALIDATION_ERRORS=0
```
### Blood pool_random lavapipe
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood pool_random lavapipe (depth 0, Direct) native
  pass cases=1
GATE4_POOL label=pool_lavapipe allocs=1731 frees=769 overlaps=0\n
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### Blood pool_random rx9070xt
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood pool_random rx9070xt (depth 0, Direct) native
  pass cases=1
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
GATE4_POOL label=pool_rx9070xt allocs=1731 frees=769 overlaps=0\n
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### C baseline OOM lavapipe
```text
C_DEVICE=llvmpipe (LLVM 23.1.7, 256 bits)
C_NON_COHERENT_ATOM_SIZE=64
C_MIN_STORAGE_OFFSET_ALIGNMENT=16
C_MAX_MEMORY_ALLOCATION_COUNT=4294967295
C_MAX_STORAGE_BUFFER_RANGE=134217728
C_MAX_MEMORY_ALLOCATION_SIZE=2147483648
C_OOM_REQUEST_BYTES=2147487744
C_OOM_EXPECTED_ERROR=VK_ERROR_OUT_OF_DEVICE_MEMORY
C_OOM_USABLE_AFTER_FREE=1
C_VALIDATION_ERRORS=0
```
### C baseline OOM rx9070xt
```text
WARNING: radv is not a conformant Vulkan implementation, testing use only.
C_DEVICE=AMD Radeon RX 9070 XT (RADV GFX1201)
C_NON_COHERENT_ATOM_SIZE=64
C_MIN_STORAGE_OFFSET_ALIGNMENT=4
C_MAX_MEMORY_ALLOCATION_COUNT=4294967295
C_MAX_STORAGE_BUFFER_RANGE=4294967295
C_MAX_MEMORY_ALLOCATION_SIZE=4294967292
C_OOM_REQUEST_BYTES=4294971388
C_OOM_EXPECTED_ERROR=VK_ERROR_OUT_OF_DEVICE_MEMORY
C_OOM_USABLE_AFTER_FREE=1
C_VALIDATION_ERRORS=0
```
### Blood OOM lavapipe
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood oom lavapipe (depth 0, Direct) native
  pass cases=1
GATE4_OOM label=oom_lavapipe request=2147487744 max_alloc=2147483648 typed_error=OutOfDeviceMemory

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### Blood OOM rx9070xt
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood oom rx9070xt (depth 0, Direct) native
  pass cases=1
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
GATE4_OOM label=oom_rx9070xt request=4294971388 max_alloc=4294967292 typed_error=OutOfDeviceMemory

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### Blood buffer_kinds lavapipe
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood buffer_kinds lavapipe (depth 0, Direct) native
  pass cases=1
GATE4_KINDS label=kinds_lavapipe non_coherent_atom_size=64 min_ssbo_align=16 kinds=4 bounds=ok in_flight=ok

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### Blood buffer_kinds rx9070xt
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood buffer_kinds rx9070xt (depth 0, Direct) native
  pass cases=1
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
GATE4_KINDS label=kinds_rx9070xt non_coherent_atom_size=64 min_ssbo_align=4 kinds=4 bounds=ok in_flight=ok

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
### NC1 byte corruption
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood roundtrips host lavapipe (depth 0, Direct) native
  fail cases=1: GATE4_ROUNDTRIP label=host_lavapipe size=1 ok=0 first_diff=1\nblood failure: test blood_vk_compute.gate4 blood roundtrips host lavapipe returned error blood_vk_compute.VkError (tag 1), propagated by '?' or 'fail'

GATE4_ROUNDTRIP label=host_lavapipe size=1 ok=0 first_diff=1\nblood failure: test blood_vk_compute.gate4 blood roundtrips host lavapipe returned error blood_vk_compute.VkError (tag 1), propagated by '?' or 'fail'

  rerun: blood test 'blood_vk_compute.gate4 blood roundtrips host lavapipe' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
```
### NC2 forced overlap
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood pool_random lavapipe (depth 0, Direct) native
  fail cases=1: GATE4_POOL label=pool_lavapipe allocs=1731 frees=769 overlaps=3811\nblood trap: assertion_failed in blood_vk_compute:blood_vk_compute.run_pool_random at gate4_buffer_tests.blood:222
backtrace:
  #0 blood_vk_compute_blood_vk_compute.run_pool_random_1c2e81da3f2318 (0x55aaba0eae99)
  #1 blood_vk_compute_blood_vk_compute.gate4_blood_pool_random_lavapi (0x55aaba0e6d74)
  #2 entry.report (0x55aaba153f9f)
  #3 main (0x55aaba1543a8)
  #4 0x7fee80027ccd
  #5 0x7ffcc96d21d5

GATE4_POOL label=pool_lavapipe allocs=1731 frees=769 overlaps=3811\nblood trap: assertion_failed in blood_vk_compute:blood_vk_compute.run_pool_random at gate4_buffer_tests.blood:222
backtrace:
  #0 blood_vk_compute_blood_vk_compute.run_pool_random_1c2e81da3f2318 (0x55aaba0eae99)
  #1 blood_vk_compute_blood_vk_compute.gate4_blood_pool_random_lavapi (0x55aaba0e6d74)
  #2 entry.report (0x55aaba153f9f)
  #3 main (0x55aaba1543a8)
  #4 0x7fee80027ccd
  #5 0x7ffcc96d21d5

  rerun: blood test 'blood_vk_compute.gate4 blood pool_random lavapipe' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
```
### NC3 OOM guard removed
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood oom lavapipe (depth 0, Direct) native
  fail cases=1: [VK_VALIDATION] severity=0x1000 type=0x2 msg=vkAllocateMemory(): pAllocateInfo->allocationSize (2147487744) is larger than maxMemoryAllocationSize (2147483648). While this might work locally on your machine, there are many external factors each platform has that is used to determine this limit. You should receive VK_ERROR_OUT_OF_DEVICE_MEMORY from this call, but even if you do not, it is highly advised from all hardware vendors to not ignore this limit.
blood trap: assertion_failed in blood_vk_compute:blood_vk_compute.run_oom at gate4_buffer_tests.blood:279
backtrace:
  #0 blood_vk_compute_blood_vk_compute.run_oom_ec822732ec3b64300bbae9 (0x55bb36a15931)
  #1 blood_vk_compute_blood_vk_compute.gate4_blood_oom_lavapipe (0x55bb36a1453f)
  #2 entry.report (0x55bb36a7ebdf)
  #3 main (0x55bb36a7efe8)
  #4 0x7fccfda27ccd
  #5 0x7ffe877f31d4

[VK_VALIDATION] severity=0x1000 type=0x2 msg=vkAllocateMemory(): pAllocateInfo->allocationSize (2147487744) is larger than maxMemoryAllocationSize (2147483648). While this might work locally on your machine, there are many external factors each platform has that is used to determine this limit. You should receive VK_ERROR_OUT_OF_DEVICE_MEMORY from this call, but even if you do not, it is highly advised from all hardware vendors to not ignore this limit.
blood trap: assertion_failed in blood_vk_compute:blood_vk_compute.run_oom at gate4_buffer_tests.blood:279
backtrace:
  #0 blood_vk_compute_blood_vk_compute.run_oom_ec822732ec3b64300bbae9 (0x55bb36a15931)
  #1 blood_vk_compute_blood_vk_compute.gate4_blood_oom_lavapipe (0x55bb36a1453f)
  #2 entry.report (0x55bb36a7ebdf)
  #3 main (0x55bb36a7efe8)
  #4 0x7fccfda27ccd
  #5 0x7ffe877f31d4

  rerun: blood test 'blood_vk_compute.gate4 blood oom lavapipe' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
```
### NC4 bounds check removed
```text
query-v2 test scope=workspace
blood_vk_compute.gate4 blood buffer_kinds lavapipe (depth 0, Direct) native
  fail cases=1: blood trap: assertion_failed in blood_vk_compute:blood_vk_compute.run_buffer_kinds at gate4_buffer_tests.blood:357
backtrace:
  #0 blood_vk_compute_blood_vk_compute.run_buffer_kinds_30b094e45c2c8 (0x5560c87f4e96)
  #1 blood_vk_compute_blood_vk_compute.gate4_blood_buffer_kinds_lavap (0x5560c87f2bff)
  #2 entry.report (0x5560c885de9f)
  #3 main (0x5560c885e2a8)
  #4 0x7fde5b027ccd
  #5 0x7ffe664de1d4

blood trap: assertion_failed in blood_vk_compute:blood_vk_compute.run_buffer_kinds at gate4_buffer_tests.blood:357
backtrace:
  #0 blood_vk_compute_blood_vk_compute.run_buffer_kinds_30b094e45c2c8 (0x5560c87f4e96)
  #1 blood_vk_compute_blood_vk_compute.gate4_blood_buffer_kinds_lavap (0x5560c87f2bff)
  #2 entry.report (0x5560c885de9f)
  #3 main (0x5560c885e2a8)
  #4 0x7fde5b027ccd
  #5 0x7ffe664de1d4

  rerun: blood test 'blood_vk_compute.gate4 blood buffer_kinds lavapipe' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
```

