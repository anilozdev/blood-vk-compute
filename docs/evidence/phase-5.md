# Phase 5 Evidence (planning — awaiting approval)

Branch: `phase5` created from frozen `phase4` (`316ab87`). No Phase 5 implementation code written yet.

## Defect Isolation Check (pre-existing finding)

The pre-existing `VUID-VkDeviceCreateInfo-pNext-pNext` finding (`VK_STRUCTURE_TYPE_SUBMIT_INFO_2` in device `pNext` when requesting `synchronization2` + cooperative matrix) has a verified single-constant root cause:
- `src/vk/ffi.blood:87`: `VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES: i32 = 1000314004` — but `1000314004` is `VK_STRUCTURE_TYPE_SUBMIT_INFO_2`; the correct value in `src/vulkan_include/vulkan/vulkan_core.h:380` is **1000314007**.

**Scope decision: IN SCOPE for Phase 5** (one-constant fix in `src/vk/ffi.blood`, plus a Gate 5 test asserting all-features device creation yields zero validation errors). Rationale: Phase 5 exercises pipeline/command submission and synchronization2 feature setup; leaving an invalid `VkDeviceCreateInfo.pNext` structure type in place would violate the Phase 5 "zero Vulkan validation errors" requirement when features are enabled. Gate 3 and Gate 4 tests and thresholds remain unchanged. The teardown `SIGABRT` finding on intentional skip-destroy leak remains documented and deferred (no normal path reproduces it).

## 1. Objectives (from `todo.md` Phase 5: Pipelines and first dispatch)

1. Load SPIR-V, checking size, alignment and magic number.
2. Descriptor set layouts, pools and sets for storage buffers.
3. Push constants and specialization constants.
4. Pipeline layout, compute pipeline and pipeline cache.
5. Command pool, command buffer, submit and fence wait with timeout.
6. Write `add.comp`.

**GATE 5 (from `todo.md`):**
- Vector add of 1,000,000 elements matches the CPU reference on both devices.
- Validation and synchronization validation report zero errors.
- Negative control: a deliberately broken shader makes the test **fail**.

## 2. Gate 5 criteria (defined BEFORE running)

| # | Criterion | Blood-based test (exact path) | C baseline | Negative control (temp copy; must fail for its own reason, not build/crash) |
|---|---|---|---|---|
| 1 | SPIR-V loader checks size multiple of 4, non-empty, magic `0x07230203`; valid embedded shader accepted | `gate5_pipeline_tests.blood`: `validate_spirv` on empty, 3-byte misaligned, bad magic, and `kernel_vector_add_u32_spirv()` | `tools/gate5_c_baseline.c` reads same SPIR-V bytes and checks length%4 + magic | NC1: remove the magic check in `validate_spirv` in a temp copy -> bad-magic case must FAIL (right reason: invalid SPIR-V accepted, no typed error) |
| 2 | Descriptor set layouts, pools and sets for storage buffers; push constants and specialization constants | Blood `create_compute_pipeline`, `create_bind_group`, `bind_group_set_buffer`, `pipeline_push_constants_size`, `create_compute_pipeline_with_spec` (using existing `lib.blood` entry points) | C baseline creates `VkDescriptorSetLayout`/`VkDescriptorPool`/`VkDescriptorSet`, `VkPushConstantRange`, specialization constants | NC2: bind out-of-range binding index in Blood -> must FAIL with typed `VkErrorKind.BindingOutOfRange` (not crash) |
| 3 | Pipeline layout, compute pipeline and pipeline cache | Blood `create_pipeline_cache`, `create_compute_pipeline`, `create_compute_pipeline_with_cache`, `pipeline_cache_merge`, `destroy_pipeline_cache` | C baseline `VkPipelineLayout`/`VkComputePipelineCreate`/`VkPipelineCache` | NC3: pass corrupted SPIR-V to `create_compute_pipeline` -> must FAIL with `VkErrorKind.InvalidSpirv` |
| 4 | Command pool, command buffer, submit and fence wait with timeout | Blood `create_command_batch`, `batch_begin`/`batch_copy_buffer`/`batch_end`/`batch_submit`, `batch_wait` with short timeout while in flight -> typed `VkErrorKind.Timeout`, then full wait succeeds | C baseline `VkCommandPool`/`VkCommandBuffer`/`vkQueueSubmit`/`vkWaitForFences` with timeout | NC4: submit a batch without `batch_end` -> must FAIL with `VkErrorKind.InvalidState` |
| 5 | `add.comp` present in `shaders/` (compiled to SPIR-V with manifest hash) and vector add of **1,000,000 elements** matches CPU reference on both lavapipe and RX 9070 XT; validation + synchronization validation zero errors | `gate5_vector_add_tests.blood` (Blood library: `create_storage_buffer`, `buffer_upload_u32`, `create_compute_pipeline`, `create_bind_group`, `dispatch` with 1,000,000-element pattern, `buffer_read_u32`, element-by-element CPU reference compare, `validation_error_count()==0`, `device_live_object_count()==0`); explicit `--timeout 600` | `tools/gate5_c_baseline.c`: same SPIR-V + `vkCmdDispatch` on 1,000,000 elements + CPU reference check + zero validation errors | NC5: temp copy of shader/SPIR-V with a deliberately broken add (e.g. `value + value` instead of `a + b`, recompiled via `tools/compile_shaders.py`) -> Blood vector-add test MUST FAIL with element mismatch (right reason: wrong GPU result, not build/crash) |
| 6 | Sync2 constant defect fixed: all-features device creation has zero validation errors | `gate5_sync2_tests.blood`: `create_compute_device_with_options` requesting `synchronization2` + `cooperative_matrix`, `validation_error_count()==0`, clean destroy | C baseline `tools/gate5_c_baseline.c` optional features + validation callback | NC6: temp copy restoring constant `1000314004` -> must FAIL with `VUID-VkDeviceCreateInfo-pNext-pNext` (right reason: validation error) |
| 7 | Regression protection: Gate 3 & Gate 4 still green | `bash tools/gate3.sh local`, `bash tools/gate4.sh local` | — | — |

## 3. Execution discipline & evidence

- Headless compute-only, sequential runs, explicit `--timeout 600` for the 1,000,000-element dispatch and `--timeout 300` for others; no memory-pressure loops.
- `blood check` and `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c` must stay clean; zero Vulkan validation errors on all new green runs.
- All raw outputs (RED first if anything fails, then GREEN) saved verbatim to `docs/evidence/phase-5.md`.
- Final report uses the Gate 3/4 table format (`#`, `Criterion`, `Result`, `Exact code path executed`, `Measurement / evidence`), negative-controls summary, Gate 3 & Gate 4 regression results, and final `git commit` hash.

**Awaiting plan approval before writing implementation code.**
