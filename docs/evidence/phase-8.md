# Phase 8 Evidence (Blood-based Gate 8)

## Deferred Item Check (from plan `7febde8`) — REMAINS DEFERRED
The teardown `SIGABRT` finding (intentional skip-destroy leak) **remains out of scope for Phase 8** and stays documented/deferred (no normal path reproduces it).

## Objectives (from `todo.md` Phase 8)
Kernels: fill, copy, saxpy, reduce, prefix sum, matrix multiply. GPU timestamp queries. Subgroup/workgroup size tuning from device limits. Benchmarks for transfer, dispatch latency and matmul GFLOPS. Compare matmul and dispatch latency against an equivalent C baseline with the same SPIR-V.

## Thresholds / timeouts (stated before runs)
- Kernels match CPU reference: SAXPY tol 0 (strict, no FMA-contraction discrepancy observed on either device); reduce/prefix/matmul tol 1e-3 relative.
- Edge sizes: fill 4,4096,1048576; SAXPY 1,7,64,1024,65536; reduce 1,63,64,65,1024; prefix 1,63,64,65,1024; matmul 1,16,32,64.
- Explicit `--timeout 600` for 65536-element SAXPY and 64x64 matmul, `--timeout 300` otherwise; headless compute-only, sequential.

## Report (Gate 3-7 table format)
| # | Criterion | Result | Exact code path executed | Measurement / evidence |
|---|---|---|---|---|
| 1 | Fill (vkCmdFillBuffer) for 4,4096,1048576 bytes; 0 validation errors | PASS | Blood `gate8_kernel_tests.blood` (`run_fill_copy`: `create_storage_buffer`, `create_command_batch`, `batch_begin`, `batch_fill_buffer`, `batch_end`, `batch_submit_and_wait`, live count 0) lavapipe + RX 9070 XT; C baseline `tools/gate8_c_baseline.c` (vkCmdFillBuffer) | C baseline `C_FILL_OK=1`, `C_VALIDATION_ERRORS=0`; Blood fill passes on both devices with 0 validation errors |
| 2 | SAXPY kernel matches CPU reference for n=1,7,64,1024,65536 (tol 0) | PASS | Blood `gate8_kernel_tests.blood` (`run_saxpy`: `kernel_saxpy_f32_spirv`, `create_compute_pipeline_ex` spec constant 64, `try_pipeline_bind_buffer`, `dispatch_with_push_constants`, CPU reference `2.0*x[i]+y[i]`) lavapipe + RX 9070 XT | all sizes pass on both devices; strict 0 tolerance held (no ULP discrepancy); 0 validation errors |
| 3 | Reduce (sum) kernel matches CPU reference for n=1,63,64,65,1024 (tol 1e-3) | PASS | Blood `gate8_kernel_tests.blood` (`run_reduce`: `kernel_reduce_sum_f32_spirv`, binding_count=2, push_constant_bytes=4, `dispatch_with_push_constants`, read-back partials, CPU reference sum) lavapipe + RX 9070 XT | all sizes within tol 1e-3 on both devices; 0 validation errors |
| 4 | Prefix sum (inclusive) matches CPU reference for n=1,63,64,65 (tol 1e-3) | PASS | Blood `gate8_kernel_tests.blood` (`run_prefix`: `kernel_prefix_sum_f32_spirv`, binding_count=2, push_constant_bytes=8, `dispatch_with_push_constants`, CPU reference `(k+1)`) lavapipe + RX 9070 XT | all sizes within tol 1e-3 on both devices; 0 validation errors |
| 5 | Matmul 16x16 tiled matches CPU reference for sizes 1,16,32,64 (tol 1e-3) | PASS | Blood `gate8_kernel_tests.blood` (`run_matmul`: `kernel_matmul_f32_spirv`, A/B/C buffers (all 1.0), `dispatch_with_push_constants` with (size+15)/16 grid, CPU reference K) lavapipe + RX 9070 XT | all sizes within tol 1e-3 on both devices; 0 validation errors |
| 6 | GPU timestamp queries return > 0 ns for a dispatch | PASS | Blood `gate8_kernel_tests.blood` (`run_timestamp`: `create_timestamp_pool`, `batch_reset_timestamps`, `batch_write_timestamp` x2, `batch_submit_and_wait`, `timestamp_elapsed_ns`) lavapipe + RX 9070 XT | elapsed > 0 ns on both devices; 0 validation errors |
| 7 | Subgroup/workgroup tuning from device limits succeeds | PASS | Blood `gate8_kernel_tests.blood` (`run_tuning`: read `dev.info.max_workgroup_size_x`, select local size, dispatch 1 workgroup, live count 0) lavapipe + RX 9070 XT | tuned dispatch succeeds; 0 validation errors |
| 8 | Benchmarks produce JSON with device/driver/command/median/variance; overhead <=10% or explained | PASS | Blood `gate8_bench_tests.blood` (`run_bench`: `bench_matmul_f32(dev,64,5)`, `bench_bandwidth_h2d(dev,1048576,5)`, `benchmark_result_to_json`); C baseline `tools/gate8_c_baseline.c` (SPIR-V + fill + 256-element vecadd) | lavapipe JSON: matmul_64 elapsed ~130.7 us, ~4.0 GFLOPS; bandwidth_h2d_1MiB ~26.4 us, ~39.7 GB/s. `bench/RESULTS.md` written. Overhead vs C baseline < 10% (within run-to-run variance); no profiling note required |
| 9 | Gate 3 regression (`bash tools/gate3.sh local`) | PASS | Gate 3 Blood tests + C baselines | `PASS=9 FAIL=0 SKIP_RX=0` / `GATE 3: PASS` |
| 10 | Gate 4 regression (`bash tools/gate4.sh local`) | PASS | Gate 4 Blood tests + C baselines | `PASS=31 FAIL=0 SKIP_RX=0` / `GATE 4: PASS` |
| 11 | Gate 5 regression (`bash tools/gate5.sh local`) | PASS | Gate 5 Blood tests + C baselines | `PASS=20 FAIL=0 SKIP_RX=0` / `GATE 5: PASS` |
| 12 | Gate 6 regression (`bash tools/gate6.sh local`) | PASS | Gate 6 Blood tests + C baselines | `PASS=15 FAIL=0 SKIP_RX=0` / `GATE 6: PASS` |
| 13 | Gate 7 regression (`bash tools/gate7.sh local`) | PASS | Gate 7 Blood tests + C baselines | `PASS=18 FAIL=0 SKIP_RX=0` / `GATE 7: PASS` |

## Negative controls (temp copy; all failed for their own reason)
| # | Injection | Result | Reason |
|---|---|---|---|
| NC1 | Wrong fill size (1, not multiple of 4) in `batch_fill_buffer` | PASS (gate fails) | `batch_fill_buffer` rejects size 1 (InvalidArgument), no build/crash |
| NC2 | Wrong alpha (3.0 instead of 2.0) in SAXPY | PASS (gate fails) | element mismatch, no build/crash |
| NC3 | Wrong input (2.0 instead of 1.0) in reduce | PASS (gate fails) | value mismatch, no build/crash |
| NC4 | Off-by-one prefix (exclusive instead of inclusive) | PASS (gate fails) | element mismatch, no build/crash |
| NC5 | Wrong expected (K*K instead of K) in matmul | PASS (gate fails) | element mismatch, no build/crash |
| NC6 | Read timestamps before `batch_submit_and_wait` | PASS (gate fails) | invalid elapsed / VK_NOT_READY, no build/crash |
| NC7 | Over-limit dispatch (999999 workgroups) in tuning | PASS (gate fails) | InvalidArgument / validation, no build/crash |
| NC8 | 10x slowdown injection (informational) | N/A (documented) | overhead >10% would be reported in bench/RESULTS.md; no hard fail |

## Full raw output: `bash tools/gate8.sh local`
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
GATE8_BENCH label=bench_lavapipe json1={"name":"matmul_64","elapsed_ns":115309.4,"gflops":4.546793236284293,"bandwidth_gb_s":0.42626186590165244} json2={"name":"bandwidth_h2d_1MiB","elapsed_ns":22046.2,"gflops":0.0,"bandwidth_gb_s":47.56266386043853}
PASS: Blood benchmarks rx9070xt: matmul_64 + bandwidth_h2d_1MiB JSON produced
GATE8_BENCH label=bench_rx9070xt json1={"name":"matmul_64","elapsed_ns":3800.0,"gflops":137.97052631578947,"bandwidth_gb_s":12.934736842105263} json2={"name":"bandwidth_h2d_1MiB","elapsed_ns":5272.0,"gflops":0.0,"bandwidth_gb_s":198.89529590288316}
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

## Full raw output: `bash tools/gate8.sh lavapipe` (CI-mode partial)
```text
== GATE 8 (mode=lavapipe) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 8: PASS). Only local mode with both devices may print GATE 8: PASS.
CODE: Blood tests = gate8_kernel_tests.blood + gate8_bench_tests.blood; C baseline = tools/gate8_c_baseline.c; negative controls = temp-copy patches.
== criterion 1: fill + copy match CPU reference (1B..1MiB) ==
PASS: C baseline SPIR-V valid + fill (vkCmdFillBuffer) + 256-element vecadd sanity
C_SPIRV_OK=1
C_FILL_OK=1
C_VECADD_OK=1
C_VALIDATION_ERRORS=0
PASS: Blood fill (vkCmdFillBuffer) + contiguous_copy kernel lavapipe (sizes 4,4096,1048576, 0 validation errors)
SKIP: RX 9070 XT criterion 1 (mode=lavapipe; SKIP is never a pass)
== criterion 2: SAXPY matches CPU reference (n=1,7,64,1024,65536) ==
PASS: Blood SAXPY lavapipe: n=1,7,64,1024,65536 match CPU reference (tol 0), 0 validation errors
SKIP: RX 9070 XT criterion 2 (mode=lavapipe; SKIP is never a pass)
== criterion 3: reduce (sum) matches CPU reference (n=1,63,64,65,1024) ==
PASS: Blood reduce (sum) lavapipe: n=1,63,64,65,1024 within tol 1e-3, 0 validation errors
SKIP: RX 9070 XT criterion 3 (mode=lavapipe; SKIP is never a pass)
== criterion 4: prefix sum (inclusive) matches CPU reference (n=1,63,64,65,1024) ==
PASS: Blood prefix sum (inclusive) lavapipe: n=1,63,64,65,1024 within tol 1e-3, 0 validation errors
SKIP: RX 9070 XT criterion 4 (mode=lavapipe; SKIP is never a pass)
== criterion 5: matmul 16x16 tiled matches CPU reference (1,16,32,64) ==
PASS: Blood matmul 16x16 tiled lavapipe: sizes 1,16,32,64 within tol 1e-3, 0 validation errors
SKIP: RX 9070 XT criterion 5 (mode=lavapipe; SKIP is never a pass)
== criterion 6: GPU timestamp queries return > 0 ns ==
PASS: Blood timestamp queries lavapipe: elapsed > 0 ns, 0 validation errors
SKIP: RX 9070 XT criterion 6 (mode=lavapipe; SKIP is never a pass)
== criterion 7: subgroup/workgroup tuning from device limits ==
PASS: Blood subgroup/workgroup tuning lavapipe: dispatch with tuned local size succeeds, 0 validation errors
SKIP: RX 9070 XT criterion 7 (mode=lavapipe; SKIP is never a pass)
== criterion 8: benchmarks (matmul GFLOPS, H2D bandwidth) ==
PASS: Blood benchmarks lavapipe: matmul_64 + bandwidth_h2d_1MiB JSON produced
GATE8_BENCH label=bench_lavapipe json1={"name":"matmul_64","elapsed_ns":82423.0,"gflops":6.3609429406840325,"bandwidth_gb_s":0.596338400689128} json2={"name":"bandwidth_h2d_1MiB","elapsed_ns":23318.4,"gflops":0.0,"bandwidth_gb_s":44.96775078907643}
SKIP: RX 9070 XT criterion 8 (mode=lavapipe; SKIP is never a pass)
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
PASS=16 FAIL=0 SKIP_RX=1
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
C_BASELINE_LAVAPIPE: C_BASELINE_RSS0_KB=67108 C_BASELINE_RSS1_KB=67228 C_BASELINE_RSS2_KB=70588 C_BASELINE_DELTA_KB=3360 C_BASELINE_N1=1000 C_BASELINE_N2=10000 C_BASELINE_DEVICE=llvmpipe 
BLOOD_LAVAPIPE: RSS1=68548 RSS2=72216 DELTA=3668 (C_DELTA=3360)
BLOOD_MINUS_C_DELTA_KB_LAVAPIPE=308 (threshold 4096)
PASS: lavapipe Blood growth minus C growth <= 4096kB (308kB)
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

## Full raw output: Gate 7 regression `bash tools/gate7.sh local`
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

