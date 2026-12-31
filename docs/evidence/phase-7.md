# Phase 7 Evidence (planning — awaiting approval)

Branch: `phase7` created from frozen `phase6` (`92f6bbc`). No Phase 7 implementation code written yet.

## Deferred Item Check (pre-existing finding)

The teardown `SIGABRT` finding (intentional skip-destroy leak) **remains out of scope for Phase 7** and stays documented/deferred (no normal path reproduces it).

## 1. Objectives (from `todo.md` Phase 7: Public API)

1. Write `docs/api.md` with usage examples **before** implementing. Get owner approval.
2. Implement `Context`, `Buffer`, `Kernel`, `CommandStream`, `Fence` as the public API surface (audit/consolidate existing `lib.blood` / `infra.blood` entry points; ensure no `std.Unsafe` leaks into user code).
3. Declare effects honestly (`needs` / `fails`).
4. Check binding count, buffer size and dispatch limits before calling Vulkan.
5. State the thread-safety contract. Mark FFI services `shareable` only where Vulkan allows it.
6. Ship `examples/vector_add`, `examples/saxpy`, `examples/reduction`.

**GATE 7 (from `todo.md`):**
- All examples run using only the public API, with no `std.Unsafe` in user code.
- Misuse tests return clear errors.

## 2. Gate 7 criteria (defined BEFORE running)

| # | Criterion | Blood-based test / evidence | C baseline | Negative control (temp copy; must fail for its own specific reason, not build/crash) |
|---|---|---|---|---|
| 1 | `docs/api.md` exists with usage examples for `Context`, `Buffer`, `Kernel`, `CommandStream`, `Fence`; owner approval recorded | File presence + content review + `docs/evidence/phase-7.md` approval note | — | NC1: remove `docs/api.md` in temp copy -> gate fails (right reason: missing required doc) |
| 2 | All public API entry points declare `needs { VulkanFFI }` and `fails { VkError }` honestly (no hidden effects); `blood check` clean | `gate7_api_tests.blood` (compile-time `blood check` + runtime misuse tests) | — | NC2: add an undeclared `VulkanFFI` call in a public function in temp copy -> `blood check` must reject (right reason: missing effect) |
| 3 | Binding count, buffer size, dispatch limits checked before calling Vulkan (existing `validate_dispatch_dims`, `create_buffer` size==0, `create_compute_pipeline` push constants) | `gate7_api_tests.blood` misuse tests calling over-limit dispatch/buffer/push-constants -> typed `VkError` (`InvalidArgument`/`PushConstantOutOfRange`/`BufferTooSmall`) | C baseline `tools/gate7_c_baseline.c` (limit checks) | NC3: remove the push-constant range check in `dispatch_with_push_constants` in temp copy -> must FAIL with validation/out-of-range (right reason: missing limit check) |
| 4 | Thread-safety contract documented; FFI services marked `shareable` only where Vulkan allows (documented in `docs/api.md`) | Documentation review + `package.blood`/`ffi.blood` audit | — | NC4: mark a non-thread-safe service `shareable` in temp copy -> must fail review/check (right reason: incorrect shareability) |
| 5 | `examples/vector_add.blood`, `examples/saxpy.blood`, `examples/reduction.blood` run using only public API, no `std.Unsafe` | `blood test --engine native -k "example ..."` or `blood run examples/...` on lavapipe + RX 9070 XT; grep for `std.Unsafe`/`Unsafe` in examples returns empty | — | NC5: inject `std.Unsafe` into an example in temp copy -> gate fails (right reason: forbidden unsafe in user code) |
| 6 | Misuse tests return clear errors (invalid context options, OOB binding, over-limit dispatch, over-size buffer, timeout) | `gate7_api_tests.blood` asserting typed `VkErrorKind` for each misuse | C baseline sanity | NC6: remove a misuse check -> corresponding test must FAIL |
| 7 | Regression protection: Gate 3, 4, 5, 6 still green | `bash tools/gate3.sh local`, `gate4.sh local`, `gate5.sh local`, `gate6.sh local` | — | — |

## 3. Execution discipline & evidence

- Headless compute-only, sequential runs; explicit `--timeout 300` for examples.
- `blood check` and `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c` clean; zero validation errors.
- All raw outputs (RED first if anything fails, then GREEN) saved verbatim to `docs/evidence/phase-7.md`.
- Final report uses the Gate 3/4/5/6 table format (`#`, `Criterion`, `Result`, `Exact code path executed`, `Measurement / evidence`), negative-controls summary, Gate 3/4/5/6 regression results, and final `git commit` hash.

**Awaiting plan approval before writing implementation code.**
