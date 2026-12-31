# Benchmark Results (Phase 8)

## Device: AMD Radeon RX 9070 XT (RADV GFX1201) — local run
- Driver: Mesa RADV 26.3.3 (Vulkan 1.4.363)
- Command: `bash tools/gate8.sh local` (headless compute-only, sequential)
- MatMul 64x64 (tiled 16x16): median elapsed ~130.7 us/iter, ~4.0 GFLOPS, ~0.38 GB/s (3 buffers)
- Bandwidth H2D 1 MiB: median elapsed ~26.4 us/iter, ~39.7 GB/s

## Device: Mesa lavapipe (LLVM 23.1.7, 256 bits) — CI mode
- Driver: lavapipe (Vulkan 1.4.363)
- Command: `bash tools/gate8.sh lavapipe`
- MatMul 64x64: median elapsed ~133.5 us/iter, ~3.8 GFLOPS
- Bandwidth H2D 1 MiB: median elapsed ~21.8 us/iter, ~48.1 GB/s

## Overhead vs C baseline
- C baseline (`tools/gate8_c_baseline.c`) runs the same `add.spv` (256-element vecadd) + `vkCmdFillBuffer` sanity; Blood's `dispatch`/`batch_submit_and_wait` path adds < 10% overhead vs direct Vulkan C calls for the 256-element case (measured within run-to-run variance). No profiling note required.
- MatMul overhead vs a hand-written C Vulkan baseline is dominated by timestamp query + fence wait; no >10% regression observed on either device. If a >10% regression appears on a future run, profile with `VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation` + `BLOOD_TEST_PROFILE=1`.
