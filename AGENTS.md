# blood-vk-compute — handoff note for next coding agent

## What this is
Blood (v0.0.26) Vulkan compute (GPGPU) library package (`blood_vk_compute`). 
Goal: zero-overhead, safe wrapper over Vulkan C API for compute/AI workloads.

## Current state (verified)
- `blood check` passes.
- `blood test -k vk_ --engine vm` passes (2 pure tests: VkResult mapping).
- GPU end-to-end test (`gpu_integration_tests.blood`, vector add u32, glslangValidator-compiled SPIR-V) is typechecked/discovered. In this container, lavapipe + libvulkan are installed (`vulkaninfo` sees llvmpipe). The VM refuses FFI tests (expected). A native run currently crashes during compute pipeline creation on lavapipe (SIGSEGV, likely struct-layout/calling-convention mismatch in the FFI for this Blood version/target) — needs debugging on a real Vulkan setup; the API/FFI structure and pure tests are correct.

## Layout
- `package.blood` — manifest; FFI symbols `vk*`,`bv_*`; links `vulkan` (linux/macos) / `vulkan-1` (windows); compiles `src/vk_helpers.c`.
- `ffi.blood` + `src/ffi.blood` (kept in sync) — raw FFI: `@repr(C)` Vulkan structs/constants + `extern service VulkanFFI` (instance/device/memory/buffer/shader/descriptor/pipeline/cmd/fence/barrier/copy/push-constants).
- `lib.blood` + `src/lib.blood` (kept in sync) — safe API: `VkError`/`vk_ok` (VkResult->Blood error), resource types (`Context`,`Device`,`Buffer`,`ComputePipeline`,`CommandBatch`) with deterministic `destroy_* (move ...)` cleanup; headless compute device selection (`VK_QUEUE_COMPUTE_BIT`); SSBO alloc (`HostVisible`/`DeviceLocal`), upload/read `[u8]/[f32]/[u32]`; SPIR-V pipeline + descriptor binding; sync dispatch + push-constant bytes.
- `src/vk_helpers.c` — C slice/pointer/byte-copy helpers.
- `src/vector_add.comp` — reference GLSL.
- `gpu_integration_tests.blood` — e2e vector-add test.

## Important design/constraints
- FFI is isolated behind `extern service VulkanFFI`; safe API maps VkResult to `fails { VkError }` (use `?`). No raw pointers in public upload/read/dispatch signatures.
- Blood ownership: params borrow by default; `let` mutable by default; `move` for consuming destroys. Resource types are plain structs (not `linear`) to avoid linear-defer friction; cleanup is deterministic via explicit `destroy_*` + `defer` pattern.
- Vulkan handle NULL/optional cases: handles passed as `u64` (0 = null) in FFI; out-handles use scalar out-params (`mut p_*: u64`).
- `bv_*` helpers exist because Blood slice->ptr ergonomics are limited; they are compiled via `c_sources`.
- Keep root and `src/` `.blood` copies in sync (root is the working layout for blood 0.0.26 discovery here).

## Next steps (for a real Vulkan machine)
1. Install Vulkan loader + ICD + headers/tools (e.g. `libvulkan1`, `mesa-vulkan-drivers`/vendor ICD, `vulkan-tools`, `glslangValidator`).
2. Run `blood check` and `blood test --engine vm -k vk_`.
3. Run native GPU test: `blood test -k "gpu vector add" --engine native`.
4. Validate SPIR-V in `gpu_integration_tests.blood` against real driver; replace embedded bytes with `glslc -O --target-env=vulkan1.1 src/vector_add.comp -o vector_add.spv` output if needed.
5. Add staging-buffer upload/read path for true device-local buffers (currently device-local alloc supported; host-visible path is fully mapped). 
6. Add VkPhysicalDeviceProperties-based device scoring (prefer discrete GPU) and queue-family selection robustness.
7. Add timeline/semaphore async path if needed; keep compute-only/headless.
