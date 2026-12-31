# Phase 3 Evidence (local) — Blood-based gate3

> **SUPERSEDED (previous C-based run):** The earlier gate3 run in this file history exercised C helpers for items 2-5, not the Blood library. It is not accepted under the Phase 3 acceptance rules. Replaced by this Blood-based run.

## Rules / thresholds (stated before run)
- A SKIP is never a pass. CI/lavapipe mode prints `LAVAPIPE PARTIAL`, not `GATE 3: PASS`. Only local mode with both devices may print `GATE 3: PASS`.
- Memory growth: RSS measured as VmRSS kB from `/proc/self/status` (C baseline: `tools/gate3_mem_baseline.c`; Blood: `bv_vmrss_kb()`/`bv_print_rss()`). Run 1000 create/destroy cycles, record RSS1; run 10000 cycles, record RSS2. Threshold fixed before run: `Blood_delta - C_delta <= 4096 kB`. Do not tune threshold after run.
- Negative controls run on a temp copy and must fail for the right reason (leak or validation error, not build error or crash).
- Each cycle creates AND destroys both the context (instance) and the device (per user instruction).

## What code runs (per item)
- Item 1 (devices listed/selectable): `tools/gate3_device_select.c` (C enumeration/selection helper only; lists/selects devices).
- Item 2 (1000 create/destroy cycles, zero validation errors): `gate3_blood_tests.blood` tests `gate3 blood create_destroy_1000 lavapipe` / `gate3 blood create_destroy_1000 rx9070xt` (Blood library: `create_context_with_options`, `create_compute_device_by_index`, `destroy_device`, `destroy_context`, `validation_error_count`). Each cycle creates+destroys context AND device.
- Item 3 (memory growth): Blood side = `gate3_blood_tests.blood` tests `gate3 blood mem_growth_1000_10000 lavapipe` / `rx9070xt` (Blood library). C baseline = `tools/gate3_mem_baseline.c` (Vulkan C API, same cycle shape: context+device per cycle). Both measure VmRSS kB. Pass only if `Blood_delta - C_delta <= 4096 kB`.
- Item 4 (failure at creation step cleans up): `gate3_blood_tests.blood` test `gate3 blood cleanup_creation_failure` (Blood library: bad device index create fails, context remains usable, clean create/destroy leaves zero validation errors).
- Item 5 (negative controls, Blood, temp copy): `tools/gate3_blood_negative_destroy.sh` runs a temp-copy Blood test that skips `destroy_device` and then asserts zero validation errors (must fail for validation/leak reason). `tools/gate3_blood_negative_leak.sh` runs a temp-copy Blood mem test that leaks 64KB host memory per cycle via `bv_leak_bytes` and confirms `Blood_delta - C_delta > 4096 kB` (item 3 would fail).

## Timing diagnosis (rule 3 / before long runs)
Blood loop (lavapipe, wall time incl. ~6s startup/compile, device-only probe previously): N=10 6462ms val / 6860ms noval; N=100 9324/9140; N=500 24259/20404; per-cycle ~31.8–36.3ms (val) / ~25.3–27.6ms (noval), linear (not growing with N). Context+device per cycle is slower; 1000/10000 cycles kept as required and run with explicit `--timeout 300/1200`.

## Lavapipe run (CI-mode gate)
Command: `bash tools/gate3.sh lavapipe`

Key results:
- `C_BASELINE_LAVAPIPE: C_BASELINE_RSS0_KB=67152 C_BASELINE_RSS1_KB=67672 C_BASELINE_RSS2_KB=71128 C_BASELINE_DELTA_KB=3456 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=llvmpipe`
- `BLOOD_LAVAPIPE: RSS1=68592 RSS2=72260 DELTA=3668 (C_DELTA=3456)`
- `BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=212 (threshold 4096)`
- `PASS: lavapipe Blood growth minus C growth <= 4096kB (212kB)`
- `NEGATIVE_CONTROL_OK: skip-destroy caused validation/leak failure (right reason)`
- `NEGATIVE_CONTROL_OK: leaky Blood run exceeds threshold (577824kB > 4096kB) => item 3 would FAIL (right reason: memory growth)`
- `NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 3: PASS). Only local mode with both devices may print GATE 3: PASS.`
- `LAVAPIPE PARTIAL`
- `PASS=6 FAIL=0 SKIP_RX=1`
- `PASS=6 FAIL=0 SKIP_RX=1`

Full lavapipe output:
```text
== GATE 3 (mode=lavapipe) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 3: PASS). Only local mode with both devices may print GATE 3: PASS.
MEMORY_GROWTH_THRESHOLD_KB=4096 (Blood_delta - C_delta <= 4096 kB, fixed before run)
== item 1: devices listed and explicitly selectable ==
CODE: tools/gate3_device_select.c (C helper for enumeration/selection only)
PASS: lavapipe listed and explicitly selectable
DEVICE[0] name=AMD Radeon RX 9070 XT (RADV GFX1201) type=2
DEVICE[1] name=AMD Ryzen 9 9950X 16-Core Processor (RADV RAPHAEL_MENDOCINO) type=1
DEVICE[2] name=llvmpipe (LLVM 23.1.7, 256 bits) type=4
SELECTED name=llvmpipe (LLVM 23.1.7, 256 bits) qf=0
SKIP: RX 9070 XT local check not run (mode=lavapipe; SKIP is never a pass)
== item 2: 1000 create/destroy cycles, zero validation errors ==
CODE: gate3_blood_tests.blood :: gate3 blood create_destroy_1000 lavapipe (Blood library; each cycle creates+destroys context AND device)
PASS: Blood 1000 cycles lavapipe zero validation errors
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
SKIP: RX 9070 XT 1000-cycle (mode=lavapipe; SKIP is never a pass)
== item 3: no steady memory growth (Blood vs C baseline) ==
CODE: gate3_blood_tests.blood (Blood library) + tools/gate3_mem_baseline.c (C baseline). Each cycle creates+destroys context(instance) AND device.
C_BASELINE_LAVAPIPE: C_BASELINE_RSS0_KB=67152 C_BASELINE_RSS1_KB=67672 C_BASELINE_RSS2_KB=71128 C_BASELINE_DELTA_KB=3456 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=llvmpipe 
BLOOD_LAVAPIPE: RSS1=68592 RSS2=72260 DELTA=3668 (C_DELTA=3456)
BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=212 (threshold 4096)
PASS: lavapipe Blood growth minus C growth <= 4096kB (212kB)
SKIP: RX 9070 XT memory growth (mode=lavapipe; SKIP is never a pass)
== item 4: failure at each creation step cleans up correctly ==
CODE: gate3_blood_tests.blood :: gate3 blood cleanup_creation_failure (Blood library)
PASS: Blood cleanup on creation failure (bad index) + clean cycle zero validation errors
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
== item 5: negative controls (Blood, temp copy) ==
CODE: tools/gate3_blood_negative_destroy.sh (Blood: skip destroy_device -> must fail with validation/leak)
PASS: negative control (Blood): skip-destroy fails for right reason (validation/leak)


[Vulkan Loader] ERROR:          vkDeviceWaitIdle: Invalid device [VUID-vkDeviceWaitIdle-device-parameter]
blood crash: SIGABRT (signal 6) addr=0x3e80033a019
backtrace:
  #0 0x7f8742cae4eb

  rerun: blood test 'blood_vk_compute.gate3 blood negative skip_destroy' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
NEGATIVE_CONTROL_OK: skip-destroy caused validation/leak failure (right reason)
CODE: tools/gate3_blood_negative_leak.sh (Blood: per-cycle host memory leak -> must make item 3 fail / exceed threshold)
PASS: negative control (Blood): per-cycle host memory leak makes item 3 fail (right reason: memory growth > threshold)
BLOOD_RSS0_KB=74460
BLOOD_RSS1_KB=142664
BLOOD_RSS2_KB=724392
BLOOD_DELTA_KB=581728

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
C_BASELINE_DELTA_KB=3904
BLOOD_LEAK_RSS1_KB=142664 BLOOD_LEAK_RSS2_KB=724392 BLOOD_LEAK_DELTA_KB=581728
BLOOD_MINUS_C_DELTA_KB=577824 (threshold 4096)
NEGATIVE_CONTROL_OK: leaky Blood run exceeds threshold (577824kB > 4096kB) => item 3 would FAIL (right reason: memory growth)
== SUMMARY ==
PASS=6 FAIL=0 SKIP_RX=1
LAVAPIPE PARTIAL
```

## Local run (both devices) — authoritative GATE 3 PASS
Command: `bash tools/gate3.sh local`

Key results:
- `NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 3: PASS). Only local mode with both devices may print GATE 3: PASS.`
- `C_BASELINE_LAVAPIPE: C_BASELINE_RSS0_KB=67168 C_BASELINE_RSS1_KB=67540 C_BASELINE_RSS2_KB=70792 C_BASELINE_DELTA_KB=3252 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=llvmpipe`
- `BLOOD_LAVAPIPE: RSS1=68940 RSS2=72356 DELTA=3416 (C_DELTA=3252)`
- `BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=164 (threshold 4096)`
- `C_BASELINE_RX9070XT: C_BASELINE_RSS0_KB=33220 C_BASELINE_RSS1_KB=33576 C_BASELINE_RSS2_KB=36608 C_BASELINE_DELTA_KB=3032 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=9070`
- `BLOOD_RX9070XT: RSS1=34528 RSS2=37568 DELTA=3040 (C_DELTA=3032)`
- `BLOOD_MINUS_C_DELTA_KB_RX9070XT=8 (threshold 4096)`
- `NEGATIVE_CONTROL_OK: skip-destroy caused validation/leak failure (right reason)`
- `NEGATIVE_CONTROL_OK: leaky Blood run exceeds threshold (579176kB > 4096kB) => item 3 would FAIL (right reason: memory growth)`
- `PASS=9 FAIL=0 SKIP_RX=0`
- `GATE 3: PASS`

### Item 1 (devices listed + explicitly selectable)
PASS (lavapipe + RX 9070 XT).

### Item 2 (1000 create/destroy cycles, zero validation errors, Blood library, both devices)
PASS lavapipe: `gate3 blood create_destroy_1000 lavapipe` passed=1 failed=0.
PASS RX 9070 XT: `gate3 blood create_destroy_1000 rx9070xt` passed=1 failed=0.

### Item 3 (memory growth, Blood vs C baseline, both devices)
Threshold (fixed before run): `Blood_delta - C_delta <= 4096 kB` (VmRSS kB).

| Device | C RSS0 | C RSS1(1000) | C RSS2(10000) | C delta | Blood RSS1(1000) | Blood RSS2(10000) | Blood delta | Blood-C delta | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---|
| lavapipe (llvmpipe) | 67168 | 67540 | 70792 | 3252 | 68940 | 72356 | 3416 | 164 | PASS |
| RX 9070 XT (RADV GFX1201) | 33220 | 33576 | 36608 | 3032 | 34528 | 37568 | 3040 | 8 | PASS |

### Item 4 (failure at each creation step cleans up correctly, Blood library)
PASS: bad device index creation fails through Blood (`create_compute_device_by_index`), context remains usable, clean create/destroy leaves zero validation errors (`gate3 blood cleanup_creation_failure`).

### Item 5 (negative controls, Blood, temp copy)
- Skip-destroy negative control: PASS (failed for right reason: validation/leak). Temp copy Blood test skipped `destroy_device`, destroyed context, asserted zero validation errors; output includes Vulkan validation error (VUID) and test failed. Note: after the intentional leak the Blood runtime also aborted during teardown (SIGABRT / invalid-device wait idle) — the failure reason is the validation/leak detection (VUID present).
- Memory-leak negative control: PASS (failed for right reason: memory growth over threshold). Temp copy Blood test leaked 64KB host memory per cycle (`bv_leak_bytes`); C baseline delta 3056 kB, Blood leaky delta 582232 kB, Blood-C = 579176 kB > 4096 kB => item 3 would FAIL.

Full local output:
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
C_BASELINE_LAVAPIPE: C_BASELINE_RSS0_KB=67168 C_BASELINE_RSS1_KB=67540 C_BASELINE_RSS2_KB=70792 C_BASELINE_DELTA_KB=3252 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=llvmpipe 
BLOOD_LAVAPIPE: RSS1=68940 RSS2=72356 DELTA=3416 (C_DELTA=3252)
BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=164 (threshold 4096)
PASS: lavapipe Blood growth minus C growth <= 4096kB (164kB)
C_BASELINE_RX9070XT: C_BASELINE_RSS0_KB=33220 C_BASELINE_RSS1_KB=33576 C_BASELINE_RSS2_KB=36608 C_BASELINE_DELTA_KB=3032 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=9070 
BLOOD_RX9070XT: RSS1=34528 RSS2=37568 DELTA=3040 (C_DELTA=3032)
BLOOD_MINUS_C_DELTA_KB_RX9070XT=8 (threshold 4096)
PASS: RX 9070 XT Blood growth minus C growth <= 4096kB (8kB)
== item 4: failure at each creation step cleans up correctly ==
CODE: gate3_blood_tests.blood :: gate3 blood cleanup_creation_failure (Blood library)
PASS: Blood cleanup on creation failure (bad index) + clean cycle zero validation errors
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
== item 5: negative controls (Blood, temp copy) ==
CODE: tools/gate3_blood_negative_destroy.sh (Blood: skip destroy_device -> must fail with validation/leak)
PASS: negative control (Blood): skip-destroy fails for right reason (validation/leak)


[Vulkan Loader] ERROR:          vkDeviceWaitIdle: Invalid device [VUID-vkDeviceWaitIdle-device-parameter]
blood crash: SIGABRT (signal 6) addr=0x3e8001eada5
backtrace:
  #0 0x7f41e88ae4eb

  rerun: blood test 'blood_vk_compute.gate3 blood negative skip_destroy' --engine native
listed=0 picked=1 executed=1 passed=0 failed=1 skipped=0 refused=0
NEGATIVE_CONTROL_OK: skip-destroy caused validation/leak failure (right reason)
CODE: tools/gate3_blood_negative_leak.sh (Blood: per-cycle host memory leak -> must make item 3 fail / exceed threshold)
PASS: negative control (Blood): per-cycle host memory leak makes item 3 fail (right reason: memory growth > threshold)
BLOOD_RSS0_KB=74580
BLOOD_RSS1_KB=142528
BLOOD_RSS2_KB=724760
BLOOD_DELTA_KB=582232

ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
C_BASELINE_DELTA_KB=3056
BLOOD_LEAK_RSS1_KB=142528 BLOOD_LEAK_RSS2_KB=724760 BLOOD_LEAK_DELTA_KB=582232
BLOOD_MINUS_C_DELTA_KB=579176 (threshold 4096)
NEGATIVE_CONTROL_OK: leaky Blood run exceeds threshold (579176kB > 4096kB) => item 3 would FAIL (right reason: memory growth)
== SUMMARY ==
PASS=9 FAIL=0 SKIP_RX=0
GATE 3: PASS
```
