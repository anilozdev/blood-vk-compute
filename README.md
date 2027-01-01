# blood-vk-compute

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Version](https://img.shields.io/badge/version-0.1.0-blue.svg)](CHANGELOG.md)
[![Blood](https://img.shields.io/badge/Blood-0.0.26-orange.svg)](https://github.com/blood-lang/blood)
[![Vulkan](https://img.shields.io/badge/Vulkan-1.3%20baseline%2C%201.2%2F1.1%20KHR%20fallbacks-green.svg)](docs/compatibility.md)
[![Status](https://img.shields.io/badge/status-main%20ready-brightgreen.svg)](https://github.com/anilozdev/blood-vk-compute)

> Headless Vulkan compute (GPGPU / AI / Vision / Signal) library for **Blood** (`0.0.26`).
> Compute-only: no graphics, no windowing, no swapchain. `0` `std.Unsafe` blocks in library sources and `examples/`. A consumer `main` provides the Vulkan session.

## What it is

`blood-vk-compute` wraps the Vulkan compute API behind a typed Blood API with no raw
pointers in public signatures. It covers buffer/pipeline/command-batch workflows:
staging uploads, SSBO storage, push constants, barriers, fences, timeline semaphores,
timestamp pools, and 48 ready-to-dispatch SPIR-V compute kernels.

## What it is NOT

- **Not a graphics library.** No render passes, framebuffers, swapchains, or windowing.
- **Not a zero-C library.** A thin `src/vk_helpers.c` C ABI shim (~1.2k lines) remains
  for slice/struct conversion, physical-device parsing, queue locks, and telemetry.
  `src/vk_kernels.c` is compiled only for C baseline tools, not the Blood library build.
- **Not fully API-stable.** Version `0.1.0`; APIs may change until a stable release.

## Key features

- **Device & memory:** instance/device selection, memory pools with 3-way coalescing,
  `VK_EXT_memory_budget`, `pool_trim`, staging belt, descriptor arena.
- **Pipelines:** SPIR-V compute pipelines, push descriptors, cooperative matrix shapes,
  pipeline cache validation/merge.
- **Sync & profiling:** Sync2 (with 1.3/1.2/1.1 KHR fallback), timeline semaphores,
  fences, `TimestampPool`.
- **Kernels (48):** `fill`, `copy`, `saxpy`, `reduce`, `prefix_sum`, `matmul` (16x16 tiled),
  quantization packers (Q8_0, Q4_0, BitNet b1.58), GGUF/SafeTensors loaders, and more.
- **Multi-GPU:** `MultiGpuContext` all-reduce.
- **Safety:** zero `std.Unsafe` in library sources and `examples/`; consumer programs
  provide the Vulkan session in `main`; all public paths return typed
  `VkError`; `checked_mul_u64` overflow guards.

## Verified status

- **Gates 3–9: PASS** (device lifecycle, buffers, pipelines, sync, API, bench, kernels,
  fault injection).
- **1-hour soak on RX 9070 XT:** 3600 s, 0 validation errors, bounded RSS.
- **C-baseline parity:** <10% overhead vs raw Vulkan.
- **`clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c`:** clean.
- **`blood check`:** `ok: check`.

## Quickstart

```sh
git clone https://github.com/anilozdev/blood-vk-compute.git
cd blood-vk-compute
bash tools/ensure_vulkan_headers.sh
~/.blood/toolchains/v0.0.26/blood check
clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
```

Run the standalone vector-add program:

```sh
VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json \
  ~/.blood/toolchains/v0.0.26/blood run vector_add.main
```

Generate text from a local GGUF model:

```sh
~/.blood/toolchains/v0.0.26/blood run gguf_generate.main -- /path/to/model.gguf "Once upon a time" 16
```

Other examples in `examples/`: `saxpy`, `reduction`, `vision_pipeline`, `llm_inference`,
`gguf_text_gen`, `multi_gpu_bench`, `vs_raw_vulkan_bench`.

## Compatibility

Verified hardware: **AMD RX 9070 XT (RADV)** and **lavapipe (LLVMpipe)**.
Untested: NVIDIA, Intel, Windows, macOS/MoltenVK.

See [docs/compatibility.md](docs/compatibility.md) for driver/GPU/Vulkan version details.

## Documentation map

- [docs/api.md](docs/api.md) — public API (144 core + 247 non-core functions)
- [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) — module layout and loader design
- [docs/KERNELS.md](docs/KERNELS.md) — 48 compute kernels
- [docs/quickstart.md](docs/quickstart.md) — setup and first run
- [docs/troubleshooting.md](docs/troubleshooting.md) — common issues
- [docs/compatibility.md](docs/compatibility.md) — verified hardware/drivers
- [docs/unsafe-audit.md](docs/unsafe-audit.md) — `std.Unsafe` audit (85 test blocks, 0 in src/examples)
- [docs/SAFETY_AND_SECURITY.md](docs/SAFETY_AND_SECURITY.md) — input hardening and memory safety
- [bench/RESULTS.md](bench/RESULTS.md) — benchmark results
- [CHANGELOG.md](CHANGELOG.md) — release history
- Tests live under `tests/` (unit, loader, GPU integration, and Gate 3–9).

## Known limitations & deferred items

- Deferred teardown `SIGABRT` on intentional skip-destroy leak (not reachable through
  normal public API usage; documented and deferred).
- `bv_leak_bytes` intentional leak helper retained for Gate 3 negative control.
- Custom shader manifest format (reproducibility verified by `tools/compile_shaders.py`).

## Help wanted / community gaps

Contributions welcome:
- Test on **NVIDIA** and **Intel** GPUs; report `gate7`/`gate8` results.
- Test on **Vulkan 1.1/1.2** hardware (fallback paths).
- Test on **non-Linux** OSes (Windows, macOS/MoltenVK).
- Expand `docs/api.md` coverage beyond the 144 core functions.
- Port remaining C ABI helpers in `src/vk_helpers.c` where feasible.

See [CONTRIBUTING.md](CONTRIBUTING.md) for how to run checks and submit reports.

## License

MIT — see [LICENSE](LICENSE).