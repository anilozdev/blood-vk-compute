# Changelog

## Unreleased

### Added

- Workspace apps `apps/vector_add` and `apps/gguf_generate` that consume `blood_vk_compute` as a separate package.
- Library GGUF runner in `llm_runner.blood`, including sentencepiece tokenization and greedy token generation.
- Tiny llama GGUF fixture at `tests/fixtures/tiny_llama_q8_0.gguf` for parse, tokenize, and one forward pass.

### Fixed

- Stopped the GPU kernel parity test from calling `query_device_fault_info` on a healthy device. `vkGetDeviceFaultInfoEXT` is valid only after `VK_ERROR_DEVICE_LOST`.
- Made lavapipe CI run the native tests that do not require an RX 9070 XT. Gate 2 now prints the full native-test log when that step fails.

### Changed

- Ported selected C helpers toward Blood and kept remaining ABI shims in `src/vk_helpers.c`.
- Dropped `src/vk_kernels.c` from the Blood library build; it remains for C baseline tools and CI.
- Added Vulkan 1.1/1.2 fallbacks for timeline semaphores and synchronization2.
- Moved test files into `tests/` and updated package batches.
- Published the public README, contributing guide, issue templates, and expanded `docs/api.md`.

### Documentation

- Living docs now describe package version `0.1.0`, `src/vk/` FFI paths, 48 shaders, and the `tests/` layout.
- Consumer docs describe the Vulkan session bootstrap, including the root-program `std.Unsafe` requirement.
- CI and local scripts run the VM-capable unit-test suite instead of a single VM test.

## v0.1.0

### Added

- Phase 9 hardening deliverables: fault-injection tests, one-hour soak test,
  `std.Unsafe` audit, quickstart, troubleshooting guide, compatibility table,
  and this changelog.
- Gate 9 runner and negative controls.

### Changed

- Documented all `std.Unsafe` use sites and their invariants.

### Known deferred items

- Teardown `SIGABRT` on an intentional skip-destroy leak remains documented and
  deferred; it is not reproducible in normal creation-failure paths.
