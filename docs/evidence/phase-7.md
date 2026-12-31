# Phase 7 Evidence (Blood-based Gate 7)

## Deferred Item Check (from plan `77d94ab`) — REMAINS DEFERRED
The teardown `SIGABRT` finding (intentional skip-destroy leak) **remains out of scope for Phase 7** and stays documented/deferred (no normal path reproduces it).

## Objectives (from `todo.md` Phase 7)
Write `docs/api.md` with usage examples before implementing (owner approval); implement `Context`, `Buffer`, `Kernel`, `CommandStream`, `Fence` public API; declare effects honestly (`needs`/`fails`); check binding count, buffer size and dispatch limits before calling Vulkan; state thread-safety contract and mark FFI services `shareable` only where Vulkan allows; ship `examples/vector_add`, `examples/saxpy`, `examples/reduction`.

## Thresholds / timeouts (stated before runs)
- Examples run on lavapipe and RX 9070 XT using only public API; zero `std.Unsafe` in user code; zero validation errors.
- Misuse tests return typed `VkErrorKind` for invalid buffer size, OOB upload, over-limit push constants, zero-dimension dispatch, 1 ns timeout.
- Explicit `--timeout 300`; headless compute-only, sequential.

## Report (Gate 3/4/5/6 table format)
| # | Criterion | Result | Exact code path executed | Measurement / evidence |
|---|---|---|---|---|
| 1 | `docs/api.md` with usage examples for Context/Buffer/Kernel/CommandStream/Fence | PASS | `docs/api.md` sections 1-7 | file present, sections `## 1. Context`..`## 7. Examples`; negative control 1 (remove doc) fails |
| 2 | Public API declares `needs`/`fails` honestly; `blood check` clean | PASS | `blood check` on package (all `pub fn` in `lib.blood`/`infra.blood`/`runtime_ext.blood`) | `ok: check`; negative control 2 (undeclared `VulkanFFI` call) rejected by `blood check` |
| 3 | Binding count, buffer size, dispatch limits checked before Vulkan | PASS | `gate7_api_tests.blood` (`run_misuse`: `create_storage_buffer(dev,0,...)` -> `InvalidArgument`; `buffer_upload_bytes` 65B into 64B -> `BufferTooSmall`; `create_compute_pipeline(dev,spirv,3,999999)` -> `PushConstantOutOfRange`; `dispatch(...,0,1,1)` -> `InvalidArgument`; `batch_wait(mut batch,1)` on non-submitted -> `Timeout`) lavapipe + RX 9070 XT | all misuse cases return typed errors; 0 validation errors; negative control 3 (remove push-constant check) fails |
| 4 | Thread-safety contract documented; `shareable` policy stated | PASS | `docs/api.md` section 5 | contains `## 5. Effects and thread-safety` and `shareable`; negative control 4 (remove section) fails |
| 5 | `examples/vector_add.blood`, `examples/saxpy.blood`, `examples/reduction.blood` run with public API only, no `std.Unsafe` | PASS | `gate7_api_tests.blood` (`run_example_vector_add`/`_saxpy`/`_reduction` -> `example_*_main()`) lavapipe + RX 9070 XT | all 3 examples pass on both devices; `grep -rn "Unsafe" examples/` empty; negative control 5 (inject `std.Unsafe`) detected |
| 6 | Misuse tests return clear errors | PASS | `gate7_api_tests.blood` (`gate7 blood misuse lavapipe`/`rx9070xt`) | all typed `VkErrorKind` cases pass; 0 validation errors; negative control 6 (remove OOB check) fails |
| 7 | Gate 3 regression (`bash tools/gate3.sh local`) | PASS | Gate 3 Blood tests + C baselines | `PASS=9 FAIL=0 SKIP_RX=0` / `GATE 3: PASS` |
| 8 | Gate 4 regression (`bash tools/gate4.sh local`) | PASS | Gate 4 Blood tests + C baselines | `PASS=31 FAIL=0 SKIP_RX=0` / `GATE 4: PASS` |
| 9 | Gate 5 regression (`bash tools/gate5.sh local`) | PASS | Gate 5 Blood tests + C baselines | `PASS=20 FAIL=0 SKIP_RX=0` / `GATE 5: PASS` |
| 10 | Gate 6 regression (`bash tools/gate6.sh local`) | PASS | Gate 6 Blood tests + C baselines | `PASS=15 FAIL=0 SKIP_RX=0` / `GATE 6: PASS` |

## Negative controls (temp copy; all failed for their own reason)
| # | Injection | Result | Reason |
|---|---|---|---|
| NC1 | Remove `docs/api.md` in temp copy | PASS (gate fails) | missing required doc |
| NC2 | Undeclared `VulkanFFI` call in a public function in temp copy | PASS (gate fails) | `blood check` rejects (missing effect) |
| NC3 | Remove push-constant range check in `create_compute_pipeline_ex` in temp copy | PASS (gate fails) | misuse test no longer returns `PushConstantOutOfRange` |
| NC4 | Remove `## 5. Effects and thread-safety` section from `docs/api.md` in temp copy | PASS (gate fails) | missing thread-safety contract |
| NC5 | Inject `std.Unsafe` into `examples/vector_add.blood` in temp copy | PASS (gate fails) | forbidden unsafe in user code detected |
| NC6 | Remove OOB upload misuse check in temp copy | PASS (gate fails) | test no longer exercises `BufferTooSmall` |

## Full raw output: `bash tools/gate7.sh local`
```text
== GATE 7 (mode=local) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 7: PASS). Only local mode with both devices may print GATE 7: PASS.
CODE: Blood tests = gate7_api_tests.blood (Blood library); C baseline = tools/gate7_c_baseline.c; negative controls = temp-copy patches.
== criterion 1: docs/api.md exists with usage examples ==
PASS: docs/api.md present with Context/Buffer/Kernel/CommandStream/Fence sections
== criterion 2: public API declares needs/fails honestly ==
PASS: blood check clean (all public API effects declared)
== criterion 3: limits checked before calling Vulkan ==
PASS: misuse tests lavapipe: invalid buffer size 0 -> InvalidArgument; OOB upload -> BufferTooSmall; over-limit push constants -> PushConstantOutOfRange; zero-dimension dispatch -> InvalidArgument; 1 ns wait -> Timeout; 0 validation errors
PASS: misuse tests rx9070xt: invalid buffer size 0 -> InvalidArgument; OOB upload -> BufferTooSmall; over-limit push constants -> PushConstantOutOfRange; zero-dimension dispatch -> InvalidArgument; 1 ns wait -> Timeout; 0 validation errors
== criterion 5: examples run using only public API ==
PASS: example vector_add.blood runs on lavapipe (public API only, 0 validation errors)
PASS: example saxpy.blood runs on lavapipe (public API only, 0 validation errors)
PASS: example reduction.blood runs on lavapipe (public API only, 0 validation errors)
PASS: example vector_add.blood runs on RX 9070 XT (public API only, 0 validation errors)
PASS: example saxpy.blood runs on RX 9070 XT (public API only, 0 validation errors)
PASS: example reduction.blood runs on RX 9070 XT (public API only, 0 validation errors)
PASS: no std.Unsafe in examples/
== criterion 6: thread-safety contract documented ==
PASS: docs/api.md states thread-safety contract and shareable policy
== negative controls (temp copy) ==
PASS: negative control 1: removing docs/api.md makes criterion 1 fail (right reason: missing required doc)
PASS: negative control 2: undeclared VulkanFFI call rejected by blood check (right reason: missing effect)
PASS: negative control 3: removing push-constant check makes misuse test fail (right reason: missing limit check)
PASS: negative control 4: removing thread-safety section makes criterion 6 fail (right reason: missing contract)
PASS: negative control 5: injected std.Unsafe detected in example (right reason: forbidden unsafe in user code)
PASS: negative control 6: removing OOB misuse check makes the test no longer exercise BufferTooSmall (right reason: missing misuse check)
== SUMMARY ==
PASS=18 FAIL=0 SKIP_RX=0
GATE 7: PASS
```

## Full raw output: `bash tools/gate7.sh lavapipe` (CI-mode partial)
```text
== GATE 7 (mode=lavapipe) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 7: PASS). Only local mode with both devices may print GATE 7: PASS.
CODE: Blood tests = gate7_api_tests.blood (Blood library); C baseline = tools/gate7_c_baseline.c; negative controls = temp-copy patches.
== criterion 1: docs/api.md exists with usage examples ==
PASS: docs/api.md present with Context/Buffer/Kernel/CommandStream/Fence sections
== criterion 2: public API declares needs/fails honestly ==
PASS: blood check clean (all public API effects declared)
== criterion 3: limits checked before calling Vulkan ==
PASS: misuse tests lavapipe: invalid buffer size 0 -> InvalidArgument; OOB upload -> BufferTooSmall; over-limit push constants -> PushConstantOutOfRange; zero-dimension dispatch -> InvalidArgument; 1 ns wait -> Timeout; 0 validation errors
SKIP: RX 9070 XT criterion 3 (mode=lavapipe; SKIP is never a pass)
== criterion 5: examples run using only public API ==
PASS: example vector_add.blood runs on lavapipe (public API only, 0 validation errors)
PASS: example saxpy.blood runs on lavapipe (public API only, 0 validation errors)
PASS: example reduction.blood runs on lavapipe (public API only, 0 validation errors)
SKIP: RX 9070 XT examples (mode=lavapipe; SKIP is never a pass)
PASS: no std.Unsafe in examples/
== criterion 6: thread-safety contract documented ==
PASS: docs/api.md states thread-safety contract and shareable policy
== negative controls (temp copy) ==
PASS: negative control 1: removing docs/api.md makes criterion 1 fail (right reason: missing required doc)
PASS: negative control 2: undeclared VulkanFFI call rejected by blood check (right reason: missing effect)
PASS: negative control 3: removing push-constant check makes misuse test fail (right reason: missing limit check)
PASS: negative control 4: removing thread-safety section makes criterion 6 fail (right reason: missing contract)
PASS: negative control 5: injected std.Unsafe detected in example (right reason: forbidden unsafe in user code)
PASS: negative control 6: removing OOB misuse check makes the test no longer exercise BufferTooSmall (right reason: missing misuse check)
== SUMMARY ==
PASS=14 FAIL=0 SKIP_RX=1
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
C_BASELINE_LAVAPIPE: C_BASELINE_RSS0_KB=67536 C_BASELINE_RSS1_KB=67748 C_BASELINE_RSS2_KB=71376 C_BASELINE_DELTA_KB=3628 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=llvmpipe 
BLOOD_LAVAPIPE: RSS1=68636 RSS2=72228 DELTA=3592 (C_DELTA=3628)
BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=-36 (threshold 4096)
PASS: lavapipe Blood growth minus C growth <= 4096kB (-36kB)
C_BASELINE_RX9070XT: C_BASELINE_RSS0_KB=33360 C_BASELINE_RSS1_KB=33684 C_BASELINE_RSS2_KB=36800 C_BASELINE_DELTA_KB=3116 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=9070 
BLOOD_RX9070XT: RSS1=34544 RSS2=37588 DELTA=3044 (C_DELTA=3116)
BLOOD_MINUS_C_DELTA_KB_RX9070XT=-72 (threshold 4096)
PASS: RX 9070 XT Blood growth minus C growth <= 4096kB (-72kB)
== item 4: failure at each creation step cleans up correctly ==
CODE: gate3_blood_tests.blood :: gate3 blood cleanup_creation_failure (Blood library)
PASS: Blood cleanup on creation failure (bad index) + clean cycle zero validation errors
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
== item 5: negative controls (Blood, temp copy) ==
CODE: tools/gate3_blood_negative_destroy.sh (Blood: skip destroy_device -> must fail with validation/leak)
PASS: negative control (Blood): skip-destroy fails for right reason (validation/leak)


[Vulkan Loader] ERROR:          vkDeviceWaitIdle: Invalid device [VUID-vkDeviceWaitIdle-device-parameter]
blood crash: SIGABRT (signal 6) addr=0x3e8000cd9c3
backtrace:
  #0 0x7fc2586ae4eb

  rerun: blood test 'blood_vk_compute.gate3 blood negative skip_destroy' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
NEGATIVE_CONTROL_OK: skip-destroy caused validation/leak failure (right reason)
CODE: tools/gate3_blood_negative_leak.sh (Blood: per-cycle host memory leak -> must make item 3 fail / exceed threshold)
PASS: negative control (Blood): per-cycle host memory leak makes item 3 fail (right reason: memory growth > threshold)
BLOOD_RSS0_KB=74528
BLOOD_RSS1_KB=142368
BLOOD_RSS2_KB=724712
BLOOD_DELTA_KB=582344

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
C_BASELINE_DELTA_KB=3776
BLOOD_LEAK_RSS1_KB=142368 BLOOD_LEAK_RSS2_KB=724712 BLOOD_LEAK_DELTA_KB=582344
BLOOD_MINUS_C_DELTA_KB=578568 (threshold 4096)
NEGATIVE_CONTROL_OK: leaky Blood run exceeds threshold (578568kB > 4096kB) => item 3 would FAIL (right reason: memory growth)
== SUMMARY ==
PASS=9 FAIL=0 SKIP_RX=0
GATE 3: PASS
```

## Full raw output: Gate 4 regression `bash tools/gate4.sh local`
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

## Full raw output: Gate 5 regression `bash tools/gate5.sh local`
```text
== GATE 5 (mode=local) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 5: PASS). Only local mode with both devices may print GATE 5: PASS.
CODE: Blood tests = gate5_pipeline_tests.blood + gate5_vector_add_tests.blood + gate5_sync2_tests.blood; C baseline = tools/gate5_c_baseline.c
== criterion 1: SPIR-V validation (size%4, magic 0x07230203) ==
PASS: C baseline SPIR-V header valid (magic ok, size multiple of 4)
C_SPIRV_OK=1
C_SPIRV_SIZE=1036
PASS: Blood validate_spirv: empty/misaligned/bad-magic rejected; valid add.spv accepted
== criterion 2: descriptor set layouts/pools/sets, push constants ==
PASS: Blood descriptors + push constants lavapipe (binding count 3, push constants 16 bytes, OOB binding typed BindingOutOfRange, 0 validation errors)
PASS: Blood descriptors + push constants rx9070xt (binding count 3, push constants 16 bytes, OOB binding typed BindingOutOfRange, 0 validation errors)
== criterion 3: pipeline layout, compute pipeline, pipeline cache ==
PASS: Blood pipeline cache + compute pipeline + corrupted-SPIR-V typed InvalidSpirv lavapipe (0 validation errors)
PASS: Blood pipeline cache + compute pipeline + corrupted-SPIR-V typed InvalidSpirv rx9070xt (0 validation errors)
== criterion 4: command pool, buffer, submit, fence wait with timeout ==
PASS: Blood command buffer: submit-without-end -> InvalidState, 1 ns wait -> Timeout, full wait succeeds, 0 validation errors lavapipe
PASS: Blood command buffer: submit-without-end -> InvalidState, 1 ns wait -> Timeout, full wait succeeds, 0 validation errors rx9070xt
== criterion 5: add.comp vector add of 1,000,000 elements matches CPU reference ==
PASS: C baseline vector add 256 elements (sanity)
C_VECADD_OK=1
C_VALIDATION_ERRORS=0
PASS: Blood vector add 1,000,000 elements lavapipe matches CPU reference, 0 validation errors
PASS: Blood vector add 1,000,000 elements rx9070xt matches CPU reference, 0 validation errors
== criterion 6: sync2 constant fix (1000314004 -> 1000314007), all-features device creation ==
PASS: C baseline sanity (sync2 run piggybacks lavapipe device creation)
PASS: Blood all-features (synchronization2) device creation lavapipe, 0 validation errors
PASS: Blood all-features (synchronization2) device creation rx9070xt, 0 validation errors
== negative controls (Blood, temp copy) ==
PASS: negative control 1: removing SPIR-V magic check makes criterion 1 fail (right reason: invalid SPIR-V accepted)
PASS: negative control 2: removing binding check makes criterion 2 fail (right reason: no BindingOutOfRange)
PASS: negative control 3: removing SPIR-V validation makes criterion 3 fail (right reason: invalid SPIR-V accepted / validation error)
PASS: negative control 4: removing in-flight guard makes criterion 4 fail (right reason: no InvalidState)
PASS: negative control 5: broken shader makes vector add fail (right reason: element mismatch)
PASS: negative control 6: restoring wrong sync2 constant makes criterion 6 fail (right reason: VUID validation error)
== SUMMARY ==
PASS=20 FAIL=0 SKIP_RX=0
GATE 5: PASS
```

## Full raw output: Gate 6 regression `bash tools/gate6.sh local`
```text
== GATE 6 (mode=local) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 6: PASS). Only local mode with both devices may print GATE 6: PASS.
== criterion 1: command stream, 100 dependent dispatches, correct over N runs ==
PASS: Blood command stream lavapipe: 100 dependent dispatches correct, live count 0, 0 validation errors
PASS: Blood command stream rx9070xt: 100 dependent dispatches correct, live count 0, 0 validation errors
== criterion 2: buffer barriers from declared read/write access ==
PASS: Blood buffer barriers lavapipe: compute barrier between dispatches, no data race, 0 validation errors
PASS: Blood buffer barriers rx9070xt: compute barrier between dispatches, no data race, 0 validation errors
== criterion 3: timeline semaphores + async submit ==
PASS: Blood timeline semaphore lavapipe: signal value observed, wait returns on time, 0 validation errors
PASS: Blood timeline semaphore rx9070xt: signal value observed, wait returns on time, 0 validation errors
== criterion 4: safe resource retirement after GPU completion ==
PASS: Blood safe retirement lavapipe: device_wait_idle + destroy after wait, live count 0, 0 validation errors
PASS: Blood safe retirement rx9070xt: device_wait_idle + destroy after wait, live count 0, 0 validation errors
== criterion 5: handle timeout and device-lost ==
PASS: Blood timeout/device-lost lavapipe: 1 ns wait -> typed Timeout, full wait succeeds, device-fault path documented, 0 validation errors
PASS: Blood timeout/device-lost rx9070xt: 1 ns wait -> typed Timeout, full wait succeeds, device-fault path documented, 0 validation errors
== negative controls (Blood, temp copy) ==
PASS: negative control 1: skipping fence wait makes criterion 1 fail (right reason: in-flight / data mismatch)
PASS: negative control 2: omitting compute barrier makes criterion 2 fail (right reason: sync validation or data mismatch)
PASS: negative control 3: signaling wrong value makes criterion 3 fail (right reason: typed Timeout / validation)
PASS: negative control 4: destroying device before resources makes criterion 4 fail (right reason: use-after-destroy/validation)
PASS: negative control 5: asserting success on a 1 ns wait makes criterion 5 fail (right reason: Timeout occurred)
== SUMMARY ==
PASS=15 FAIL=0 SKIP_RX=0
GATE 6: PASS
```
