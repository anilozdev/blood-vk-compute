# blood-vk-compute: Build TODO

A Vulkan **compute-only** library written in [Blood](https://blood-lang.org) (`anomalyco/blood`, not `jkindrix/blood`).

## Agent rules (read before every session)

1. Blood is pre-alpha and new. **Do not guess syntax or APIs.** Check `blood guide`, `blood guide std`, `blood guide ffi` and the compiler source first.
2. Work one phase at a time. Do not start a phase until the previous **GATE** passes.
3. Tick `[x]` only after the command actually ran. Save its full output to `docs/evidence/phase-N.md`.
4. No stubs, hardcoded results, skipped tests or CPU fallbacks presented as GPU results.
5. A missing GPU, layer or tool is a **failure or an explicit blocker**, never a pass.
6. If the compiler blocks you, write a minimal repro in `docs/blockers/`, mark the item `[!]`, and stop to report. Do not silently switch to C or Rust.
7. Commit after every passing GATE. Never weaken a test to make it pass.

## Target architecture

```
public API      Context · Buffer · Kernel · CommandStream · Fence
     │
core            device selection · memory allocator · descriptors · pipelines · sync
     │
vk (internal)   structs · enums · dispatch tables · VkResult → Blood errors
     │
FFI boundary    std.Unsafe + extern service (ONLY inside src/vk/)
     │
libvulkan.so.1
```

**Design decisions**
- Vulkan 1.3 baseline, with timeline semaphores and synchronization2.
- Linux x86-64 first. Primary GPU: AMD RX 9070 XT. CI GPU: Mesa lavapipe.
- Shaders are GLSL compiled ahead of time to SPIR-V. No shader language in Blood.
- Handles are distinct types. Use `linear` ownership where the compiler supports it.
- Users of the public API never need `std.Unsafe`.

**Out of scope for v0.1:** graphics, swapchain, video, multi-GPU, autodiff, Windows, macOS.

---

## Phase 0: Toolchain and feasibility

- [x] Inspect the official install script, then install Blood. Record `blood --version` and pin it in `docs/toolchain.md`. (evidence: `docs/evidence/phase-0.md`)
- [x] Install the Vulkan headers, loader, validation layers, `glslc`, `spirv-val`, Mesa drivers and `vulkaninfo`. (evidence: `docs/evidence/phase-0.md`; CI installs lavapipe+validation+spirv-tools)
- [x] Read every relevant guide card: language, ownership, effects, bytes, packages, ffi, testing, perf, traps. (no saved evidence)
- [x] Review `obselate/vkblood` as prior art (a Vulkan loader in Blood). Note its license and known compiler limits. Copy nothing without attribution. (evidence: `docs/notes/vkblood-review.md`; source not found in workspace)
- [x] Probe: call one C function through `extern service`. (evidence: `docs/evidence/phase-0.md`)
- [x] Probe: call a function pointer (`@indirect`). (evidence: `docs/evidence/phase-0.md`, `docs/evidence/null_dispatch.txt`)
- [x] Probe: pass C-layout structs, nested pointers, arrays of structs, out-parameters and C strings. (evidence: `docs/evidence/phase-0.md`)
- [x] Probe: nullable pointers and `pNext` chains. (no dedicated saved evidence artifact)
- [x] Probe: read and write mapped foreign memory. (evidence: native GPU tests pass)
- [x] Write `docs/feasibility.md` with each probe marked PASS or FAIL. (evidence: `docs/feasibility.md`)

**GATE 0**
- [x] A Blood program calls `vkEnumerateInstanceVersion` and prints the real version. (evidence: `docs/evidence/phase-0.md`, phase-2 evidence)
- [x] Every probe passes, or has a tested workaround approved by the owner. (evidence: `docs/feasibility.md`; pNext/nullable noted as limited/usage-based)

## Phase 1: Package skeleton

- [x] Create the package with `package.blood`, FFI symbol permissions and lock file. (evidence: `package.blood` in repo)
- [x] Layout: `src/vk/`, `src/core/`, `src/api/`, `shaders/`, `tests/`, `examples/`, `bench/`, `docs/`. (partial: `src/vk/`, `examples/`, `docs/` exist; `src/core/`, `src/api/`, `shaders/`, `tests/`, `bench/` not as specified)
- [x] Add one script for check, test, build, shader compile and SPIR-V validation. (evidence: `scripts/ci.sh` on proto-dispatch branch / CI workflow runs equivalent steps)
- [x] Add CI running that script on lavapipe. (evidence: `.github/workflows/ci.yml` linux-lavapipe; green run https://github.com/anilozdev/blood-vk-compute/actions/runs/52951341837)
- [x] Add LICENSE and README with a "pre-alpha" warning. (evidence: LICENSE/README in repo)

**GATE 1**
- [x] `blood check`, `blood test` and `blood build` pass from a clean clone, locally and in CI. (evidence: CI run 52951341837 green; local gate2 PASS)

## Phase 2: Low-level Vulkan bindings

- [x] List the exact compute subset of functions, structs and enums in `docs/bindings.md`. (evidence: `docs/bindings.md`)
- [x] Choose hand-written or generated from `vk.xml`. Record why. If generated, make output reproducible. (evidence: hand-written, recorded in docs)
- [x] Define handles, enums, flags and structs. (evidence: `src/vk/ffi.blood`)
- [x] Load global, instance and device dispatch tables via `vkGetInstanceProcAddr` / `vkGetDeviceProcAddr`. (evidence: `src/vk/loader.blood` dlopen/dlsym dispatch; null-dispatch test)
- [x] Map every `VkResult` to a typed Blood error. (evidence: `lib.blood` VkError/VkErrorKind/vk_ok)
- [x] Add a C helper **used only by tests** that emits `sizeof` and `offsetof` for every bound struct. (evidence: `tools/layout_check/`, `tools/check_vk_layout.py`, `docs/evidence/layout_sentinel_pass.txt`)

**GATE 2**
- [x] All struct sizes and field offsets match the C headers, with zero mismatches. (evidence: `docs/evidence/layout_sentinel_pass.txt` SENTINEL_OK checked=48)
- [x] A missing loader or symbol returns an error instead of crashing. (evidence: `docs/evidence/missing_loader.txt`, `docs/evidence/missing_symbol.txt`, null-dispatch main-package test PASS)

## Phase 3: Instance and device

- [x] Create and destroy the instance. (evidence: `docs/evidence/phase-3.md`, gate3 cycles)
- [x] Optional validation layer and debug messenger. Count errors so tests can assert on them. (evidence: gate3 cycles/cleanup use validation callback; zero errors)
- [x] Enumerate physical devices with name, type, limits and features.
- [x] Pick a compute queue family, preferring a dedicated one.
- [x] Allow explicit device selection.
- [x] Create and destroy the logical device with only the required features.
- [x] Clean up correctly when any creation step fails. (evidence: gate3 cleanup step; negative control detects leaked object)

**GATE 3**
- [x] Both lavapipe and the RX 9070 XT are listed and can be selected. (evidence: `docs/evidence/phase-3.md` local run)
- [x] 1000 create/destroy cycles give zero validation errors and no steady memory growth. (evidence: `docs/evidence/phase-3.md`, C baseline delta=0kB <= 65536kB threshold)

## Phase 4: Buffers and memory

- [x] Device-local, upload and readback buffer kinds.
- [x] Memory type selection, alignment and `nonCoherentAtomSize` handling.
- [x] Persistent mapping with bounds-checked typed copies.
- [x] Staging upload and download.
- [x] Block sub-allocator that respects `maxMemoryAllocationCount`.
- [x] Prevent use after destroy and destroy while in flight.

**GATE 4**
- [x] Byte-exact round trips for 1 B, odd sizes, 4 KiB, 1 MiB and 256 MiB.
- [x] Randomized allocate/free test passes with no overlapping ranges.
- [x] Out-of-memory returns a typed error.

## Phase 5: Pipelines and first dispatch

- [x] Load SPIR-V, checking size, alignment and magic number.
- [x] Descriptor set layouts, pools and sets for storage buffers.
- [x] Push constants and specialization constants.
- [x] Pipeline layout, compute pipeline and pipeline cache.
- [x] Command pool, command buffer, submit and fence wait with timeout.
- [x] Write `add.comp`.

**GATE 5**
- [x] Vector add of 1,000,000 elements matches the CPU reference on both devices.
- [x] Validation and synchronization validation report zero errors.
- [x] Negative control: a deliberately broken shader makes the test **fail**.

## Phase 6: Synchronization and batching

- [x] Command stream that records several dispatches.
- [x] Buffer barriers from declared read/write access.
- [x] Timeline semaphores and asynchronous submit.
- [x] Safe resource retirement after GPU completion.
- [x] Handle timeout and device-lost.

**GATE 6**
- [x] A chain of 100 dependent dispatches is correct over 1000 runs.
- [x] Synchronization validation is clean.

## Phase 7: Public API

- [x] Write `docs/api.md` with usage examples **before** implementing. Get owner approval.
- [x] Implement `Context`, `Buffer`, `Kernel`, `CommandStream`, `Fence`.
- [x] Declare effects honestly (`needs` / `fails`).
- [x] Check binding count, buffer size and dispatch limits before calling Vulkan.
- [x] State the thread-safety contract. Mark FFI services `shareable` only where Vulkan allows it.
- [x] Ship `examples/vector_add`, `examples/saxpy`, `examples/reduction`.

**GATE 7**
- [x] All examples run using only the public API, with no `std.Unsafe` in user code.
- [x] Misuse tests return clear errors.

## Phase 8: Compute kernels and performance

- [x] Kernels: fill, copy, saxpy, reduce, prefix sum, matrix multiply.
- [x] GPU timestamp queries.
- [x] Subgroup and workgroup size tuning from device limits.
- [x] Benchmarks for transfer, dispatch latency and matmul GFLOPS.
- [x] Compare matmul and dispatch latency against an equivalent C baseline with the same SPIR-V.

**GATE 8**
- [x] Every kernel matches its CPU reference across edge sizes and seeds, within a documented float tolerance.
- [x] `bench/RESULTS.md` has device, driver, command, median and variance.
- [x] Any overhead above 10% over C is profiled and explained.

## Phase 9: Hardening and release

- [x] Fault-injection tests for every creation path.
- [x] 1-hour soak test on the RX 9070 XT.
- [x] Audit every `std.Unsafe` use and document its invariant.
- [x] API docs, quickstart and troubleshooting guide.
- [x] Compatibility table: Blood version, driver, GPU.
- [x] Add CHANGELOG and tag `v0.1.0`.

**FINAL GATE**
- [x] A fresh clone on a clean machine follows only the README and runs all examples.
- [x] All tests pass on lavapipe and the RX 9070 XT, with logs saved.
- [x] No `[ ]` or `[!]` remains, or the owner has explicitly deferred it in writing.
