# `std.Unsafe` Audit (Phase 9)

Scope: every `std.Unsafe` capability use in the repository. The audit was performed with:

```sh
grep -R "std.Unsafe" -n . --include=*.blood
```

## Result

- Library source (`lib.blood`, `runtime_ext.blood`, `infra.blood`, `tensor.blood`,
  `ai_ops.blood`, `bench.blood`, `kernels.blood`, `llm_runner.blood`, `src/vk/ffi.blood`,
  `src/vk/loader.blood`):
  **0 uses**.
- Examples (`examples/*.blood`): **0 uses**.
- Standalone apps (`apps/*/main.blood`) provide `std.Unsafe` in `main`, because Blood
  allows that capability only in the root program entry or in tests.
- All other `std.Unsafe` uses occur in `tests/*_tests.blood` harnesses, where they are
  required to provide the dynamically loaded `Dl`, `VulkanRaw`, `VulkanHelpers`, and
  `VulkanFFI` services.

Total test-harness `provide { std.Unsafe }` blocks: **85**.

| File | Blocks | Purpose of the unsafe capability |
|---|---:|---|
| `tests/unit_tests.blood` | 1 | VM-level unit tests that exercise FFI-shaped helpers. |
| `tests/gpu_integration_tests.blood` | 22 | GPU integration tests using the Vulkan FFI. |
| `tests/gate3_blood_tests.blood` | 5 | Instance/device creation and cleanup tests. |
| `tests/gate4_buffer_tests.blood` | 10 | Buffer allocation, mapping, upload, and readback tests. |
| `tests/gate5_vector_add_tests.blood` | 2 | Vector-add pipeline and dispatch tests. |
| `tests/gate5_sync2_tests.blood` | 2 | Synchronization2 feature tests. |
| `tests/gate5_pipeline_tests.blood` | 6 | Pipeline, descriptor, and command-batch tests. |
| `tests/gate6_sync_tests.blood` | 10 | Barriers, timeline semaphores, and retirement tests. |
| `tests/gate7_api_tests.blood` | 8 | Public API and misuse tests. |
| `tests/gate8_kernel_tests.blood` | 14 | Kernel correctness and timestamp tests. |
| `tests/gate8_bench_tests.blood` | 2 | Benchmark tests. |
| `tests/gate9_fault_injection_tests.blood` | 2 | Fault-injection creation tests. |
| `tests/gate9_soak_tests.blood` | 1 | One-hour soak test. |

## Invariants

1. Library sources and `examples/` contain no `std.Unsafe`. Examples are checked
   by `grep -rn "Unsafe" examples/` in the gate scripts. A standalone consumer
   `main` under `apps/` provides `std.Unsafe` because Blood allows that
   capability only in the root program entry or in tests.
2. The only dynamic loading path is `src/vk/loader.blood` (`extern service Dl`).
   It is not itself a `std.Unsafe` use; it declares `dlopen`, `dlsym`, and
   `dlclose` through Blood's extern-service mechanism.
3. Every function-pointer slot in `VkDispatch` is initialized by `vk_load_default`
   and checked for nonzero before use by higher-level code.
4. C helpers in `src/vk_helpers.c` and `src/vk_kernels.c` are the only code that
   performs raw pointer arithmetic and foreign-memory access. They are compiled
   with `-Wall -Wextra -Werror` and covered by `tools/test_c_helpers.c`.
5. Mapped-memory copies use bounds-checked Blood slices and `nonCoherentAtomSize`
   handling; out-of-bounds access returns `VkErrorKind.BufferTooSmall`.
6. Handles are treated as opaque `u64` values and are never dereferenced in Blood.

## Negative control

Injecting `std.Unsafe` into `examples/vector_add.blood` in a temporary copy is
detected by `grep -rn "Unsafe" examples/` and fails the gate. This is exercised
by Gate 7/9 negative controls.
