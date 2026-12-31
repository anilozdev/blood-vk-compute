# Phase 9 Evidence (planning — awaiting approval)

Branch: `phase9` created from frozen `phase8` (`4454413`). No Phase 9 implementation code written yet.

## Deferred Item Check (pre-existing finding)
The teardown `SIGABRT` finding (intentional skip-destroy leak) **remains out of scope for Phase 9** and stays documented/deferred unless the owner explicitly schedules it. It is not reproducible in normal creation-failure paths and is not part of the Phase 9 objectives below.

## Objectives (from `todo.md` Phase 9)
1. Fault-injection tests for every creation path.
2. 1-hour soak test on the RX 9070 XT.
3. Audit every `std.Unsafe` use and document its invariant.
4. API docs, quickstart and troubleshooting guide.
5. Compatibility table: Blood version, driver, GPU.
6. Add `CHANGELOG.md` and tag `v0.1.0`.

Final Gate:
- A fresh clone on a clean machine follows only the README and runs all examples.
- All tests pass on lavapipe and the RX 9070 XT, with logs saved.
- No `[ ]` or `[!]` remains, or the owner has explicitly deferred it in writing.

## Planned Deliverables (no implementation until approval)
- `gate9_fault_injection_tests.blood`: Blood tests for invalid inputs on creation paths (`create_context_with_options`, `create_compute_device*`, `create_storage_buffer`, `create_uniform_buffer`, `create_buffer`, `create_memory_pool`, `create_pipeline_cache`, `create_compute_pipeline*`, `create_bind_group`, `create_command_batch*`, `create_timeline_semaphore`, `create_timestamp_pool`, `create_staging_belt`, `create_descriptor_arena`, `create_push_descriptor_pipeline`, `create_storage_image_2d`, `create_sampler*`, `create_command_stream`, `create_multi_gpu_context`).
- `gate9_soak_tests.blood` or `tools/soak9.sh`: 1-hour RX 9070 XT soak using a stable dispatch (SAXPY, n=65536) with timestamp queries, repeated submissions, zero validation errors, and bounded RSS growth.
- `tools/gate9.sh`: Blood-based runner in `local` and `lavapipe` modes, including negative controls and regression gates.
- `docs/unsafe-audit.md` (or equivalent section in `docs/SAFETY_AND_SECURITY.md`): every `std.Unsafe` site, location, reason, invariant, and ownership/aliasing assumptions.
- `docs/quickstart.md`, `docs/troubleshooting.md`, `docs/compatibility.md`.
- `CHANGELOG.md` and release tag `v0.1.0` (tag only after Final Gate passes).
- Fresh-clone smoke script/checklist and saved logs under `docs/evidence/`.

## Gate 9 Criteria (proposed, before execution)
| # | Criterion | Planned test / command | Pass condition |
|---|---|---|---|
| 1 | Fault injection: invalid creation inputs return typed `VkError` (no crash, no leak) | `gate9_fault_injection_tests.blood` (`run_fault_*`) on lavapipe + RX 9070 XT | all invalid cases return typed errors; live object count unchanged; 0 validation errors |
| 2 | Fault injection: invalid SPIR-V rejected before pipeline creation | `gate9_fault_injection_tests.blood` (`run_fault_bad_spirv`) | bad magic/size/alignment rejected; 0 validation errors |
| 3 | Fault injection: invalid buffer sizes rejected | `gate9_fault_injection_tests.blood` (`run_fault_bad_buffer_size`) | size 0 / overflow rejected; no allocation or leak |
| 4 | Fault injection: invalid device index rejected | `gate9_fault_injection_tests.blood` (`run_fault_bad_device_index`) | typed error; no instance/device leak |
| 5 | 1-hour soak on RX 9070 XT | `tools/soak9.sh` (or Blood soak test) | 3600 s completed; 0 validation errors; no device lost; bounded RSS growth documented |
| 6 | `std.Unsafe` audit complete | `grep` inventory + `docs/unsafe-audit.md` | all unsafe sites listed with invariants; no unsafe in `examples/` or public API user code |
| 7 | API docs / quickstart / troubleshooting present and accurate | docs review + example smoke | docs reference only public API symbols; examples build/run |
| 8 | Compatibility table present | `docs/compatibility.md` | Blood 0.0.26, Vulkan 1.3, lavapipe and RX 9070 XT entries with driver versions |
| 9 | CHANGELOG present | `CHANGELOG.md` | phase/gate summary and known deferred item recorded |
| 10 | Fresh-clone smoke test | clean clone procedure | `blood check`, representative gates/examples pass from clean clone |
| 11 | Gate 3 regression | `bash tools/gate3.sh local` | `PASS=9 FAIL=0 SKIP_RX=0` / `GATE 3: PASS` |
| 12 | Gate 4 regression | `bash tools/gate4.sh local` | `PASS=31 FAIL=0 SKIP_RX=0` / `GATE 4: PASS` |
| 13 | Gate 5 regression | `bash tools/gate5.sh local` | `PASS=20 FAIL=0 SKIP_RX=0` / `GATE 5: PASS` |
| 14 | Gate 6 regression | `bash tools/gate6.sh local` | `PASS=15 FAIL=0 SKIP_RX=0` / `GATE 6: PASS` |
| 15 | Gate 7 regression | `bash tools/gate7.sh local` | `PASS=18 FAIL=0 SKIP_RX=0` / `GATE 7: PASS` |
| 16 | Gate 8 regression | `bash tools/gate8.sh local` | `PASS=24 FAIL=0 SKIP_RX=0` / `GATE 8: PASS` |

## Thresholds / timeouts (stated before runs)
- Fault-injection tests use `--timeout 300` unless a case requires `--timeout 600`.
- Soak test runs for 3600 s on RX 9070 XT only, headless compute-only, sequential; no memory-pressure loops.
- RSS growth threshold for soak: document baseline and final RSS; fail on unbounded growth or device loss.
- Static checks remain clean: `blood check`, `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c`.
- Zero Vulkan validation errors on new runs.

## Negative controls (planned, temp copy only)
| # | Injection | Expected failure |
|---|---|---|
| NC1 | Valid-looking but invalid SPIR-V magic | pipeline creation rejects input (typed error) |
| NC2 | Buffer size 0 / overflow | allocation rejected (typed error) |
| NC3 | Out-of-range device index | device creation rejected (typed error) |
| NC4 | Inject `std.Unsafe` into an example | example hygiene check fails |
| NC5 | Missing required doc section / wrong compatibility entry | doc smoke check fails |
| NC6 | Shortened soak duration or injected device-lost condition | soak check fails for the right reason |

## Approval Requested
This is the proposed Phase 9 plan. No implementation code has been written. Awaiting owner approval before creating tests, docs, soak scripts, CHANGELOG, or release tag.
