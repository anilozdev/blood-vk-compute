# Phase 9 Evidence (Blood-based Gate 9)

## Deferred Item Check (pre-existing finding)
The teardown `SIGABRT` finding (intentional skip-destroy leak) **remains out of scope for Phase 9** and stays documented/deferred unless the owner explicitly schedules it. It is not reproducible in normal creation-failure paths.

## Objectives (from `todo.md` Phase 9)
- Fault-injection tests for every creation path.
- 1-hour soak test on the RX 9070 XT.
- Audit every `std.Unsafe` use and document its invariant.
- API docs, quickstart and troubleshooting guide.
- Compatibility table: Blood version, driver, GPU.
- Add CHANGELOG and tag `v0.1.0`.

## Thresholds / timeouts (stated before runs)
- Fault-injection tests: `--timeout 300` on lavapipe and RX 9070 XT.
- Soak test: 3600 s on RX 9070 XT only, headless compute-only, sequential, no memory-pressure loops.
- Static checks: `blood check`, `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c`.
- Zero Vulkan validation errors on new runs.
- Fresh-clone smoke: `blood check` plus all three public examples on lavapipe.

## Report (Gate 3-8 table format)
| # | Criterion | Result | Exact code path executed | Measurement / evidence |
|---|---|---|---|---|
| 1 | Fault injection: invalid creation inputs return typed `VkError` (no crash, no leak) | PASS | `gate9_fault_injection_tests.blood` (`run_fault_creation`) on lavapipe + RX 9070 XT | all invalid cases return typed errors; live object count unchanged; 0 validation errors |
| 2 | Fault injection: invalid SPIR-V rejected before pipeline creation | PASS | `gate9_fault_injection_tests.blood` (`run_fault_creation`, bad SPIR-V) | bad magic/size/alignment rejected; 0 validation errors |
| 3 | Fault injection: invalid buffer sizes rejected | PASS | `gate9_fault_injection_tests.blood` (`run_fault_creation`, size 0 and max+1) | size 0 -> InvalidArgument; over-limit -> OutOfDeviceMemory; no allocation or leak |
| 4 | Fault injection: invalid device index rejected | PASS | `gate9_fault_injection_tests.blood` (`run_fault_creation`, index 999999) | typed InvalidArgument; no instance/device leak |
| 5 | 1-hour soak on RX 9070 XT | PASS | `tools/soak9.sh` -> `gate9 soak rx9070xt` | 3600 s completed; 0 validation errors; no device lost; RSS baseline 59512 kB, final 62136 kB (bounded growth) |
| 6 | `std.Unsafe` audit complete | PASS | `docs/unsafe-audit.md` + grep checks | 84 test-harness blocks documented; 0 unsafe uses in `src/` or `examples/` |
| 7 | API docs / quickstart / troubleshooting present and accurate | PASS | `docs/api.md`, `docs/quickstart.md`, `docs/troubleshooting.md` + example smoke | docs reference public API; all three examples pass |
| 8 | Compatibility table present | PASS | `docs/compatibility.md` | Blood 0.0.26, Vulkan 1.3 baseline, lavapipe and RX 9070 XT entries with driver versions |
| 9 | CHANGELOG present | PASS | `CHANGELOG.md` | phase/gate summary and deferred teardown item recorded |
| 10 | Fresh-clone smoke test | PASS | clean copy of the phase9 tree: `blood check` + three examples | `blood check` ok; vector_add, saxpy, reduction pass on lavapipe |
| 11 | Gate 3 regression | PASS | `bash tools/gate3.sh local` | PASS=9 FAIL=0 SKIP_RX=0 / GATE 3: PASS |
| 12 | Gate 4 regression | PASS | `bash tools/gate4.sh local` | PASS=31 FAIL=0 SKIP_RX=0 / GATE 4: PASS |
| 13 | Gate 5 regression | PASS | `bash tools/gate5.sh local` | PASS=20 FAIL=0 SKIP_RX=0 / GATE 5: PASS |
| 14 | Gate 6 regression | PASS | `bash tools/gate6.sh local` | PASS=15 FAIL=0 SKIP_RX=0 / GATE 6: PASS |
| 15 | Gate 7 regression | PASS | `bash tools/gate7.sh local` | PASS=18 FAIL=0 SKIP_RX=0 / GATE 7: PASS |
| 16 | Gate 8 regression | PASS | `bash tools/gate8.sh local` | PASS=24 FAIL=0 SKIP_RX=0 / GATE 8: PASS |
| 17 | Gate 9 | PASS | `bash tools/gate9.sh local` | PASS=25 FAIL=0 SKIP_RX=0 / GATE 9: PASS |

## Negative controls (temp copy; all failed for their own reason)
| # | Injection | Result | Reason |
|---|---|---|---|
| NC1 | Replace the first invalid-SPIR-V input with valid SPIR-V | PASS (gate fails) | the InvalidSpirv check no longer fails |
| NC2 | Remove the size-0 fault check | PASS (gate fails) | the test no longer exercises InvalidArgument |
| NC3 | Inject `std.Unsafe` into `examples/vector_add.blood` | PASS (gate fails) | forbidden unsafe in user code detected |
| NC4 | Remove `docs/compatibility.md` | PASS (gate fails) | missing required document |
| NC5 | Remove `docs/unsafe-audit.md` | PASS (gate fails) | missing unsafe audit |

## Fresh-clone smoke test
```
ok: check
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```

## Soak test summary
```text
query-v2 test scope=workspace
blood_vk_compute.gate9 soak rx9070xt (depth 0, Direct) native
  pass cases=1
BLOOD_RSS0_KB=59512
BLOOD_RSS1_KB=59512
BLOOD_RSS2_KB=62132
BLOOD_DELTA_KB=2620
BLOOD_RSS0_KB=59512
...
BLOOD_DELTA_KB=2624
BLOOD_RSS0_KB=59512
BLOOD_RSS1_KB=59512
BLOOD_RSS2_KB=62136
BLOOD_DELTA_KB=2624

refused selection: superseded K2 test run
listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=1
soak log lines: 328257
BLOOD_RSS0 samples: 82062
first RSS sample: BLOOD_RSS0_KB=59512
last RSS sample: BLOOD_RSS0_KB=59512
final summary: listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=1
```

## Full raw output: `bash tools/gate9.sh local`
```text
== GATE 9 (mode=local) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 9: PASS). Only local mode with both devices may print GATE 9: PASS.
CODE: Blood tests = gate9_fault_injection_tests.blood + gate9_soak_tests.blood; soak = tools/soak9.sh; negative controls = temp-copy patches.
PASS: blood check clean
PASS: clang syntax check clean
PASS: fault injection lavapipe: invalid creation inputs return typed VkError, no leaks, 0 validation errors
PASS: fault injection rx9070xt: invalid creation inputs return typed VkError, no leaks, 0 validation errors
PASS: required document present: docs/api.md
PASS: required document present: docs/quickstart.md
PASS: required document present: docs/troubleshooting.md
PASS: required document present: docs/compatibility.md
PASS: required document present: docs/unsafe-audit.md
PASS: required document present: CHANGELOG.md
PASS: no std.Unsafe in examples/
PASS: no std.Unsafe in src/
PASS: compatibility table present
PASS: one-hour soak on RX 9070 XT already completed with 0 validation errors
PASS: Gate 3 regression passed
PASS: Gate 4 regression passed
PASS: Gate 5 regression passed
PASS: Gate 6 regression passed
PASS: Gate 7 regression passed
PASS: Gate 8 regression passed
PASS: negative control 1: valid SPIR-V makes the InvalidSpirv check fail (right reason: missing invalid-input rejection)
PASS: negative control 2: removing size-0 check makes the test no longer exercise InvalidArgument (right reason: missing fault check)
PASS: negative control 3: injected std.Unsafe detected in example (right reason: forbidden unsafe in user code)
PASS: negative control 4: removing compatibility.md makes documentation check fail (right reason: missing required document)
PASS: negative control 5: removing unsafe-audit.md makes documentation check fail (right reason: missing audit)
== SUMMARY ==
PASS=25 FAIL=0 SKIP_RX=0
GATE 9: PASS
```

## Full raw output: `bash tools/gate9.sh lavapipe`
```text
== GATE 9 (mode=lavapipe) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 9: PASS). Only local mode with both devices may print GATE 9: PASS.
CODE: Blood tests = gate9_fault_injection_tests.blood + gate9_soak_tests.blood; soak = tools/soak9.sh; negative controls = temp-copy patches.
PASS: blood check clean
PASS: clang syntax check clean
PASS: fault injection lavapipe: invalid creation inputs return typed VkError, no leaks, 0 validation errors
SKIP: RX 9070 XT fault injection (mode=lavapipe; SKIP is never a pass)
PASS: required document present: docs/api.md
PASS: required document present: docs/quickstart.md
PASS: required document present: docs/troubleshooting.md
PASS: required document present: docs/compatibility.md
PASS: required document present: docs/unsafe-audit.md
PASS: required document present: CHANGELOG.md
PASS: no std.Unsafe in examples/
PASS: no std.Unsafe in src/
PASS: compatibility table present
PASS: Gate 3 regression passed
PASS: Gate 4 regression passed
PASS: Gate 5 regression passed
PASS: Gate 6 regression passed
PASS: Gate 7 regression passed
PASS: Gate 8 regression passed
PASS: negative control 1: valid SPIR-V makes the InvalidSpirv check fail (right reason: missing invalid-input rejection)
PASS: negative control 2: removing size-0 check makes the test no longer exercise InvalidArgument (right reason: missing fault check)
PASS: negative control 3: injected std.Unsafe detected in example (right reason: forbidden unsafe in user code)
PASS: negative control 4: removing compatibility.md makes documentation check fail (right reason: missing required document)
PASS: negative control 5: removing unsafe-audit.md makes documentation check fail (right reason: missing audit)
== SUMMARY ==
PASS=23 FAIL=0 SKIP_RX=1
LAVAPIPE PARTIAL
```

## Gate 3-8 regression raw outputs
### Gate 3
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
C_BASELINE_LAVAPIPE: C_BASELINE_RSS0_KB=67352 C_BASELINE_RSS1_KB=67368 C_BASELINE_RSS2_KB=71308 C_BASELINE_DELTA_KB=3940 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=llvmpipe 
BLOOD_LAVAPIPE: RSS1=68728 RSS2=72240 DELTA=3512 (C_DELTA=3940)
BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=-428 (threshold 4096)
PASS: lavapipe Blood growth minus C growth <= 4096kB (-428kB)
C_BASELINE_RX9070XT: C_BASELINE_RSS0_KB=33268 C_BASELINE_RSS1_KB=33604 C_BASELINE_RSS2_KB=36656 C_BASELINE_DELTA_KB=3052 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=9070 
BLOOD_RX9070XT: RSS1=34524 RSS2=37564 DELTA=3040 (C_DELTA=3052)
BLOOD_MINUS_C_DELTA_KB_RX9070XT=-12 (threshold 4096)
PASS: RX 9070 XT Blood growth minus C growth <= 4096kB (-12kB)
== item 4: failure at each creation step cleans up correctly ==
CODE: gate3_blood_tests.blood :: gate3 blood cleanup_creation_failure (Blood library)
PASS: Blood cleanup on creation failure (bad index) + clean cycle zero validation errors
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
== item 5: negative controls (Blood, temp copy) ==
CODE: tools/gate3_blood_negative_destroy.sh (Blood: skip destroy_device -> must fail with validation/leak)
PASS: negative control (Blood): skip-destroy fails for right reason (validation/leak)


[Vulkan Loader] ERROR:          vkDeviceWaitIdle: Invalid device [VUID-vkDeviceWaitIdle-device-parameter]
blood crash: SIGABRT (signal 6) addr=0x3e8003a09c4
backtrace:
  #0 0x7fb7f8eae4eb

  rerun: blood test 'blood_vk_compute.gate3 blood negative skip_destroy' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
NEGATIVE_CONTROL_OK: skip-destroy caused validation/leak failure (right reason)
CODE: tools/gate3_blood_negative_leak.sh (Blood: per-cycle host memory leak -> must make item 3 fail / exceed threshold)
PASS: negative control (Blood): per-cycle host memory leak makes item 3 fail (right reason: memory growth > threshold)
BLOOD_RSS0_KB=74556
BLOOD_RSS1_KB=142600
BLOOD_RSS2_KB=724596
BLOOD_DELTA_KB=581996

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
C_BASELINE_DELTA_KB=3804
BLOOD_LEAK_RSS1_KB=142600 BLOOD_LEAK_RSS2_KB=724596 BLOOD_LEAK_DELTA_KB=581996
BLOOD_MINUS_C_DELTA_KB=578192 (threshold 4096)
NEGATIVE_CONTROL_OK: leaky Blood run exceeds threshold (578192kB > 4096kB) => item 3 would FAIL (right reason: memory growth)
== SUMMARY ==
PASS=9 FAIL=0 SKIP_RX=0
GATE 3: PASS
```

### Gate 4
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

### Gate 5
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

### Gate 6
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

### Gate 7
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

### Gate 8
```text
== GATE 8 (mode=local) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 8: PASS). Only local mode with both devices may print GATE 8: PASS.
CODE: Blood tests = gate8_kernel_tests.blood + gate8_bench_tests.blood; C baseline = tools/gate8_c_baseline.c; negative controls = temp-copy patches.
== criterion 1: fill + copy match CPU reference (1B..1MiB) ==
PASS: C baseline SPIR-V valid + fill (vkCmdFillBuffer) + 256-element vecadd sanity
C_SPIRV_OK=1
C_FILL_OK=1
C_VECADD_OK=1
C_VALIDATION_ERRORS=0
PASS: Blood fill (vkCmdFillBuffer) + contiguous_copy kernel lavapipe (sizes 4,4096,1048576, 0 validation errors)
PASS: Blood fill (vkCmdFillBuffer) + contiguous_copy kernel rx9070xt (sizes 4,4096,1048576, 0 validation errors)
== criterion 2: SAXPY matches CPU reference (n=1,7,64,1024,65536) ==
PASS: Blood SAXPY lavapipe: n=1,7,64,1024,65536 match CPU reference (tol 0), 0 validation errors
PASS: Blood SAXPY rx9070xt: n=1,7,64,1024,65536 match CPU reference (tol 0), 0 validation errors
== criterion 3: reduce (sum) matches CPU reference (n=1,63,64,65,1024) ==
PASS: Blood reduce (sum) lavapipe: n=1,63,64,65,1024 within tol 1e-3, 0 validation errors
PASS: Blood reduce (sum) rx9070xt: n=1,63,64,65,1024 within tol 1e-3, 0 validation errors
== criterion 4: prefix sum (inclusive) matches CPU reference (n=1,63,64,65,1024) ==
PASS: Blood prefix sum (inclusive) lavapipe: n=1,63,64,65,1024 within tol 1e-3, 0 validation errors
PASS: Blood prefix sum (inclusive) rx9070xt: n=1,63,64,65,1024 within tol 1e-3, 0 validation errors
== criterion 5: matmul 16x16 tiled matches CPU reference (1,16,32,64) ==
PASS: Blood matmul 16x16 tiled lavapipe: sizes 1,16,32,64 within tol 1e-3, 0 validation errors
PASS: Blood matmul 16x16 tiled rx9070xt: sizes 1,16,32,64 within tol 1e-3, 0 validation errors
== criterion 6: GPU timestamp queries return > 0 ns ==
PASS: Blood timestamp queries lavapipe: elapsed > 0 ns, 0 validation errors
PASS: Blood timestamp queries rx9070xt: elapsed > 0 ns, 0 validation errors
== criterion 7: subgroup/workgroup tuning from device limits ==
PASS: Blood subgroup/workgroup tuning lavapipe: dispatch with tuned local size succeeds, 0 validation errors
PASS: Blood subgroup/workgroup tuning rx9070xt: dispatch with tuned local size succeeds, 0 validation errors
== criterion 8: benchmarks (matmul GFLOPS, H2D bandwidth) ==
PASS: Blood benchmarks lavapipe: matmul_64 + bandwidth_h2d_1MiB JSON produced
GATE8_BENCH label=bench_lavapipe json1={"name":"matmul_64","elapsed_ns":123539.2,"gflops":4.243899911930788,"bandwidth_gb_s":0.3978656167435114} json2={"name":"bandwidth_h2d_1MiB","elapsed_ns":29810.4,"gflops":0.0,"bandwidth_gb_s":35.17483831146177}
PASS: Blood benchmarks rx9070xt: matmul_64 + bandwidth_h2d_1MiB JSON produced
GATE8_BENCH label=bench_rx9070xt json1={"name":"matmul_64","elapsed_ns":3800.0,"gflops":137.97052631578947,"bandwidth_gb_s":12.934736842105263} json2={"name":"bandwidth_h2d_1MiB","elapsed_ns":5312.0,"gflops":0.0,"bandwidth_gb_s":197.3975903614458}
== negative controls (temp copy) ==
PASS: negative control 1: wrong fill value makes criterion 1 fail (right reason: byte mismatch)
PASS: negative control 2: wrong alpha makes criterion 2 fail (right reason: element mismatch)
PASS: negative control 3: wrong input makes criterion 3 fail (right reason: value mismatch)
PASS: negative control 4: off-by-one prefix makes criterion 4 fail (right reason: element mismatch)
PASS: negative control 5: wrong expected makes criterion 5 fail (right reason: element mismatch)
PASS: negative control 6: reading timestamps before wait makes criterion 6 fail (right reason: invalid elapsed / VK_NOT_READY)
PASS: negative control 7: over-limit local size makes criterion 7 fail (right reason: validation/InvalidArgument)
NC8: informational (overhead >10% reported by bench, not a hard fail)
== SUMMARY ==
PASS=24 FAIL=0 SKIP_RX=0
GATE 8: PASS
```

## Deferred item check
The teardown SIGABRT finding remains documented and deferred; it is not reproducible in normal creation-failure paths.

## Final commit hash
Implementation commit tested: `abc714bdfae037c545f596ae291446e349e29920`
Fresh-clone smoke was run on that commit; final evidence metadata is recorded in the commit that adds this file.
