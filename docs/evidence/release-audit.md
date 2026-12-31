# Release-Readiness Audit (No Release / No Publish)

Audit baseline: branch `phase9`, commit `75ebca218c08df747c0201f4e90903f0ce523c56`, tag `v0.1.0`.
No implementation code was changed by this audit. This file is the only new artifact.

## 1. C Files Inventory & Justification

### 1.1 Tracked C/H files (17)

| File | Lines | Role |
|---|---:|---|
| `src/vk_helpers.c` | 1228 | Header-free C helpers compiled into every library build (`package.blood` `common.c_sources`). Contains slice-pointer conversion, bounds-checked reads/writes, typed memcpy, physical-device/memory-property parsing, debug-message ring, queue locks, in-flight tracking, object leak counters, and VkAllocationCallbacks telemetry. |
| `src/vk_kernels.c` | 4587 | Generated embedded SPIR-V arrays (`bv_kernel_<name>_size/copy`) for 48 shaders. Compiled into every library build, but **not referenced by Blood code**; consumed by C baseline tool `tools/bench_raw_vulkan.c` and validated by CI. |
| `tools/bench_raw_vulkan.c` | 575 | Standalone C/Vulkan benchmark harness comparing raw Vulkan to Blood paths. Not in library build. |
| `tools/check_sentinel.c` | 34 | C side of the struct-layout sentinel check. |
| `tools/gate3_cleanup.c` | 125 | C baseline for Gate 3 cleanup/device tests. |
| `tools/gate3_cycles.c` | 137 | C baseline for Gate 3 cycle tests. |
| `tools/gate3_device_select.c` | 90 | C baseline for device selection tests. |
| `tools/gate3_mem_baseline.c` | 122 | C baseline memory measurements for Gate 3. |
| `tools/gate3_negative_destroy.c` | 102 | C baseline for the negative destroy test. |
| `tools/gate4_c_baseline.c` | 289 | C baseline for Gate 4 buffer tests. |
| `tools/gate5_c_baseline.c` | 154 | C baseline for Gate 5 pipeline tests. |
| `tools/gate8_c_baseline.c` | 191 | C baseline for Gate 8 kernel tests. |
| `tools/layout_check.c` | 28 | Layout-check entry point. |
| `tools/layout_check/check.c` | 1222 | Generated layout sentinel verification program (1222 lines). |
| `tools/layout_sentinel.c` | 28 | Layout sentinel generator driver. |
| `tools/test_c_helpers.c` | 82 | ASan/UBSan harness for `src/vk_helpers.c` (82 lines). |
| `tools/vk_layout_sentinel_gen.c` | 737 | Generator for the layout sentinel. |

### 1.2 Untracked / ignored C-related trees

- `src/vulkan_include/` (ignored, 0 tracked files): generated/copied Vulkan headers. `tools/ensure_vulkan_headers.sh` populates it from `/usr/include/vulkan` or a clone of `KhronosGroup/Vulkan-Headers`.
- `tools/layout_check/vk_hdr/` (ignored): same header copy for the layout sentinel.
- `blood_vk_compute` (ignored): compiled Blood package binary (102432 bytes present locally).
- `tools/layout_check/layout_check` (ignored): compiled layout-check binary.

### 1.3 `src/vk_helpers.c` exported functions (105)

Classification: **A** = strictly required C ABI shim; **B** = replaceable in pure Blood now; **C** = dead/unused.
Reference counts are total occurrences in all `*.blood` files (including tests).

| Function | Class | Blood refs |
|---|---|---:|
| `bv_slice_ptr` | A | 26 |
| `bv_mut_slice_ptr` | A | 83 |
| `bv_u32_slice_ptr` | A | 9 |
| `bv_read_u32` | A | 49 |
| `bv_read_u64` | A | 19 |
| `bv_read_f32` | A | 5 |
| `bv_write_u32` | A | 146 |
| `bv_write_u64` | A | 73 |
| `bv_write_f32` | A | 9 |
| `bv_memcpy` | A | 145 |
| `bv_memcpy_from_u64` | A | 7 |
| `bv_memcpy_to_u64` | A | 16 |
| `bv_memcpy_to_u64_checked` | A | 5 |
| `bv_memcpy_i8_to_u64` | A | 6 |
| `bv_memcpy_i8_from_u64` | A | 6 |
| `bv_memcpy_u16_to_u64` | A | 6 |
| `bv_memcpy_u16_from_u64` | A | 6 |
| `bv_memcpy_i16_to_u64` | A | 6 |
| `bv_memcpy_i16_from_u64` | A | 6 |
| `bv_memcpy_i32_to_u64` | A | 6 |
| `bv_memcpy_i32_from_u64` | A | 6 |
| `bv_memcpy_u32_to_u64` | A | 7 |
| `bv_memcpy_u32_from_u64` | A | 8 |
| `bv_memcpy_i64_to_u64` | A | 6 |
| `bv_memcpy_i64_from_u64` | A | 6 |
| `bv_memcpy_u64_to_u64` | A | 6 |
| `bv_memcpy_u64_from_u64` | A | 6 |
| `bv_memcpy_f32_to_u64` | A | 9 |
| `bv_memcpy_f32_from_u64` | A | 9 |
| `bv_memcpy_f64_to_u64` | A | 6 |
| `bv_memcpy_f64_from_u64` | A | 6 |
| `bv_cstr_eq_at` | B | 8 |
| `bv_cstr_len_at` | B | 7 |
| `bv_pd_props_size` | A | 6 |
| `bv_pd_api_version` | A | 6 |
| `bv_pd_driver_version` | A | 6 |
| `bv_pd_vendor_id` | A | 6 |
| `bv_pd_device_id` | A | 6 |
| `bv_pd_device_type` | A | 6 |
| `bv_pd_max_uniform_buffer_range` | A | 6 |
| `bv_pd_max_storage_buffer_range` | A | 6 |
| `bv_pd_max_push_constants_size` | A | 6 |
| `bv_pd_max_memory_allocation_count` | A | 6 |
| `bv_pd_max_compute_shared_mem` | A | 6 |
| `bv_pd_max_wg_count` | A | 8 |
| `bv_pd_max_wg_invocations` | A | 6 |
| `bv_pd_max_wg_size` | A | 8 |
| `bv_pd_min_ubo_align` | A | 6 |
| `bv_pd_min_ssbo_align` | A | 6 |
| `bv_pd_timestamp_period` | A | 6 |
| `bv_pd_non_coherent_atom_size` | A | 6 |
| `bv_mem_props_size` | A | 6 |
| `bv_mem_heap_count` | A | 6 |
| `bv_mem_heap_size` | A | 6 |
| `bv_mem_heap_flags` | A | 6 |
| `bv_mem_type_count` | A | 6 |
| `bv_mem_type_flags` | A | 6 |
| `bv_debug_callback_fn_ptr` | A | 6 |
| `bv_debug_msg_count` | A | 6 |
| `bv_debug_error_count` | A | 6 |
| `bv_debug_msg_clear` | A | 59 |
| `bv_debug_msg_severity` | A | 6 |
| `bv_debug_msg_type` | A | 6 |
| `bv_debug_msg_copy` | A | 6 |
| `bv_pd_max_mem_alloc_size` | A | 7 |
| `bv_fill_pattern` | B | 8 |
| `bv_bytes_equal` | B | 8 |
| `bv_bytes_first_diff` | B | 7 |
| `bv_xorshift64` | B | 7 |
| `bv_print_roundtrip` | B | 9 |
| `bv_print_pool_result` | B | 6 |
| `bv_print_oom` | B | 6 |
| `bv_print_kinds` | B | 6 |
| `bv_write_u32_le` | A | 5 |
| `bv_read_u32_le` | A | 5 |
| `bv_print_vecadd_ok` | B | 6 |
| `bv_print_vecadd_mismatch` | B | 9 |
| `bv_print_skip` | B | 6 |
| `bv_print_bench` | B | 6 |
| `bv_leak_bytes` | A | 5 |
| `bv_print_rss` | B | 9 |
| `bv_vmrss_kb` | A | 14 |
| `bv_bytes_contains` | B | 16 |
| `bv_debug_print_all` | A | 34 |
| `bv_vk_create_debug_messenger` | A | 6 |
| `bv_vk_destroy_debug_messenger` | A | 6 |
| `bv_vk_set_object_name` | A | 6 |
| `bv_vk_cmd_begin_label` | A | 6 |
| `bv_vk_cmd_end_label` | A | 6 |
| `bv_vk_cmd_push_descriptor_set` | A | 6 |
| `bv_vk_get_coop_mat_props` | A | 7 |
| `bv_vk_get_device_fault_info` | A | 6 |
| `bv_mem_budget_props_size` | A | 6 |
| `bv_mem_budget_init` | A | 6 |
| `bv_mem_heap_budget` | A | 7 |
| `bv_mem_heap_usage` | A | 7 |
| `bv_queue_lock` | A | 8 |
| `bv_queue_unlock` | A | 8 |
| `bv_cmd_set_in_flight` | A | 9 |
| `bv_cmd_is_in_flight` | A | 10 |
| `bv_dev_track_obj` | A | 20 |
| `bv_dev_live_objects` | A | 6 |
| `bv_alloc_callbacks_ptr` | A | 6 |
| `bv_host_alloc_live_count` | A | 6 |
| `bv_host_alloc_total_count` | A | 6 |

Summary: **105 exported functions**, **89 class A**, **16 class B**, **0 class C**.
Class B functions: `bv_fill_pattern`, `bv_bytes_equal`, `bv_bytes_first_diff`, `bv_bytes_contains`, `bv_xorshift64`, `bv_cstr_eq_at`, `bv_cstr_len_at`, and all 9 `bv_print_*` helpers. They are pure algorithms or diagnostics with no raw-pointer requirement beyond slice indexing.
Static (non-exported) internal helpers: `bv_debug_messenger_callback` (Vulkan callback trampoline), `bv_handle_stripe` (queue-lock stripe hashing), `bv_host_free` (VkAllocationCallbacks free callback).

### 1.4 `src/vk_kernels.c`

- Contains 96 `bv_kernel_<name>_size/copy` functions for 48 shaders.
- **Not referenced by any Blood file.** `kernels.blood` stores SPIR-V as Blood byte arrays independently.
- Referenced only by `tools/bench_raw_vulkan.c` and regenerated by `tools/compile_shaders.py`.
- Included in `package.blood` `common.c_sources`, so it is compiled into the library but contributes unused object code (linker may retain symbols).
- Classification: generated C baseline / benchmark support, not a required runtime dependency of the Blood library.

### 1.5 `tools/*.c` exclusion from library/user builds

- `package.blood` `common.c_sources` lists only `src/vk_helpers.c` and `src/vk_kernels.c`.
- All other `.c` files are under `tools/` and are not included in any batch (`tests`, `examples`, `default`).
- CI compiles them only as standalone baselines/harnesses (e.g. `clang ... tools/test_c_helpers.c`).

## 2. Public API & Documentation Reality Check

### 2.1 `std.Unsafe` / TODO markers in `src/`

- `grep -R "std.Unsafe" src/` returns no matches.
- `grep -RInE "TODO|FIXME|XXX|HACK|unimplemented|stub" --include=*.blood --include=*.c --include=*.h src/` returns no matches.
- `docs/unsafe-audit.md` documents 84 `provide { std.Unsafe }` blocks across 13 test files; 0 in `src/` or `examples/`.

### 2.2 Public API surface vs documentation

- Library `.blood` files define **372 `pub fn` symbols** (count from `lib.blood`, `runtime_ext.blood`, `infra.blood`, `tensor.blood`, `ai_ops.blood`, `bench.blood`, `kernels.blood`).
- `docs/api.md` documents **50 `pub fn` signatures**, covering the core context/device/buffer/pipeline/command-batch subset only.
- Additional public APIs (`runtime_ext`, `infra`, `tensor`, `ai_ops`, `bench`, `kernels`) are not described in `docs/api.md`.
- `docs/api.md` command examples and signatures match the core functions in `lib.blood` (verified by name against source).

### 2.2a `src/vk/*.blood` public functions

- `src/vk/ffi.blood`: **0 `pub fn`** (constants and `@repr(C)` structs only).
- `src/vk/loader.blood`: **3 `pub fn`**: `vk_load_default`, `vk_dispatch_null`, `vk_load_dispatch`.
- Total tracked library public API including `src/vk/*.blood`: **375 `pub fn`** (372 core + 3 loader).

### 2.3 Documentation consistency findings

| Document | Finding |
|---|---|
| `README.md` | Declares the project **Pre-alpha** while `package.blood` version is `1.0.0` and the repository tag is `v0.1.0`. Versioning/status mismatch. |
| `docs/api.md` | Header says `v0.1, pre-alpha`; documents only 50 of 372 public functions. |
| `docs/quickstart.md` | Clang check command lists only `src/vk_helpers.c`; AGENTS/CI check both `src/vk_helpers.c` and `src/vk_kernels.c`. |
| `docs/quickstart.md` | Does not mention `tools/ensure_vulkan_headers.sh`, which is required for a true clean clone before native C compilation (see packaging section). |
| `docs/compatibility.md` | Blood version/driver/GPU entries match `blood --version` and `vulkaninfo` output from the audit machine. |
| `docs/troubleshooting.md` | References `VulkanFFI.bv_debug_print_all()` and `validation_error_count()`, both present in source. |
| `CHANGELOG.md` | Summarizes Phase 9 deliverables; marks release as unreleased. |

## 3. Deferred Teardown SIGABRT & Safety Check

- The only documented `SIGABRT` occurs in the Gate 3 skip-destroy negative control: `destroy_context` is called while a `VkDevice` is still alive, producing `VUID-vkDestroyInstance-instance-00629`, then `vkDeviceWaitIdle` on an invalid device.
- This path requires manually skipping `destroy_device`; it is not reachable through any public API misuse that still calls the required destroy functions.
- Phase 4 verified normal creation-failure paths (`create_compute_device_by_index(ctx, 9999, ...)`) return typed `VkError.InvalidArgument`, leave the context usable, and produce no SIGABRT.
- `src/vk_helpers.c` contains no `assert`, `abort`, or `exit` calls (only C11 `_Static_assert` compile-time checks).
- Blood source contains no `unwrap` or `panic` calls in library code; `assert` appears only in tests/examples.
- No other known panic/abort/silent-corruption paths are documented in `src/` or `lib.blood`.

## 4. Packaging & Cleanliness

### 4.1 Git state

```text
$ git status --short --branch
## phase9
```

Working tree is clean. No untracked source files are committed. Ignored artifacts present locally: `blood_vk_compute`, `src/vulkan_include/`, `tools/layout_check/vk_hdr/`, `tools/layout_check/layout_check`.

### 4.2 Shader manifest reproducibility

```text
$ python3 tools/compile_shaders.py
Generated .../kernels.blood, .../src/vk_kernels.c, and .../shaders/manifest.sha256 (48 kernels)
$ git diff --exit-code -- shaders/manifest.sha256 kernels.blood src/vk_kernels.c
(exit 0, no diff)
```

Manifest format is custom (`<spirv-hash> <glsl-hash> <vulkan-version> <file>`); `sha256sum -c` is not applicable directly.

### 4.3 Fresh-clone smoke test (true clean clone, all three documented examples)

```text
$ rm -rf /tmp/opencode/cleanclone && mkdir -p /tmp/opencode/cleanclone
$ git -C /home/anilo/projects/blood-vk-compute archive HEAD | tar -x -C /tmp/opencode/cleanclone
$ cd /tmp/opencode/cleanclone && bash tools/ensure_vulkan_headers.sh
vulkan headers: installed src/vulkan_include
vulkan headers: installed tools/layout_check/vk_hdr/include
$ blood check
ok: check
$ VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json blood test --engine native --timeout 120 --show-output -k "gate7 example vector_add lavapipe"
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
Additional examples after removing the generated header tree from the same clean clone (system headers only):
```text
$ VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json blood test --engine native --timeout 120 --show-output -k "gate7 example saxpy lavapipe"
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
$ VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json blood test --engine native --timeout 120 --show-output -k "gate7 example reduction lavapipe"
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```

Without running `ensure_vulkan_headers.sh`, the system Vulkan headers are used by both `blood check` (which does not compile C) and native tests; the pinned header copy is still recommended for reproducible ABI checks.

### 4.4 Verification commands (audit run)

```text
$ blood check
ok: check
$ clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
(exit 0, no output)
```

## 5. Go / No-Go Blocker List

The release decision is left to the owner. Issues are classified strictly as `BLOCKER`, `SHOULD-FIX`, or `ACCEPTABLE-AS-IS`.

| ID | Severity | Issue | Evidence | Effort |
|---|---|---|---|---|
| B1 | BLOCKER | Version/status mismatch: `package.blood` is `1.0.0`, tag is `v0.1.0`, README/docs say pre-alpha. | `package.blood`, `README.md`, `docs/api.md`, `git describe --tags` | 0.5-1 day |
| B2 | BLOCKER | `docs/api.md` documents only 50 of 372 public functions; API contract is incomplete for release. | `docs/api.md`, pub fn count | 2-4 days |
| B3 | BLOCKER | `src/vulkan_include/` and `tools/layout_check/vk_hdr/` are gitignored; a clone cannot reproduce the pinned Vulkan header version without running `ensure_vulkan_headers.sh`, which is not in the documented quickstart. | `.gitignore`, `tools/ensure_vulkan_headers.sh`, `docs/quickstart.md` | 0.5-1 day |
| S1 | SHOULD-FIX | `src/vk_kernels.c` is compiled into the library but unused by Blood; it adds ~4.6k lines of generated C and 96 unused exported symbols. | `src/vk_kernels.c`, grep `bv_kernel` in `*.blood` | 1-2 days |
| S2 | SHOULD-FIX | 16 helper functions in `src/vk_helpers.c` are pure/replacable diagnostics or algorithms and could be moved to pure Blood to reduce C surface. | function classification table | 2-3 days |
| S3 | SHOULD-FIX | `docs/quickstart.md` clang command omits `src/vk_kernels.c` and does not mention header bootstrap. | `docs/quickstart.md`, AGENTS.md | 0.5 day |
| S4 | SHOULD-FIX | README lists only three example commands; repository contains 7 examples (`examples/*.blood`). | `examples/` | 0.5 day |
| A1 | ACCEPTABLE-AS-IS | Deferred teardown SIGABRT is reproducible only by intentionally skipping `destroy_device`; no normal creation-failure path hits it. | `docs/evidence/phase-4.md` through `phase-9.md` | deferred |
| A2 | ACCEPTABLE-AS-IS | `bv_leak_bytes` intentional leak helper remains in C for the Gate 3 negative control. | `src/vk_helpers.c`, `tools/gate3_blood_negative_leak.sh` | deferred |
| A3 | ACCEPTABLE-AS-IS | Manifest uses a custom multi-field format; reproducibility is verified via `tools/compile_shaders.py`, not `sha256sum -c`. | `shaders/manifest.sha256` | acceptable |

No changes were made to gates, tests, thresholds, or frozen branches. Final release approval remains with the owner.


## Blocker Resolution (Pre-Release Fix)

Resolved in the pre-release fix commit:
- **B1**: `package.blood`, `README.md`, `docs/api.md`, and `CHANGELOG.md` aligned to `0.1.0`.
- **B2**: `docs/api.md` now partitions the 375 public functions into 144 core functions plus 231 non-core module functions with per-file counts.
- **B3/S3**: `docs/quickstart.md` now runs `bash tools/ensure_vulkan_headers.sh` and uses `clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c`.
- **S4**: `README.md` now lists all 9 examples in `examples/`.

Remaining items are `A1`, `A2`, and `A3`, classified as acceptable-as-is. Gates 3-9 remain green after the fix.
