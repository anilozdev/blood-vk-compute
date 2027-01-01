# Compatibility Table

| Component | Supported / Tested |
|---|---|
| Blood | `0.0.26` (`#9278c48e`, store vintage `#33f2e756`) |
| Package version | `0.1.0` |
| Vulkan API | 1.3 baseline; 1.2/1.1 KHR fallbacks for timeline semaphores and synchronization2 where available |
| OS | Linux x86-64 |
| CI GPU | Mesa lavapipe (`llvmpipe (LLVM 23.1.7, 256 bits)`), Mesa `26.3.3-arch3.1`, Vulkan `1.4.363` |
| Primary GPU | AMD Radeon RX 9070 XT (`RADV GFX1201`), Mesa `26.3.3-arch3.1`, Vulkan `1.4.363` |
| Secondary GPU in test machine | AMD Ryzen 9 9950X integrated (`RADV RAPHAEL_MENDOCINO`), Mesa `26.3.3-arch3.1`, Vulkan `1.4.363` |
| C compiler | `clang` 23.1.7 |
| Shader tools | `glslangValidator`, `spirv-opt -O`, `spirv-val` |
| Headless compute | Yes (no swapchain, surface, or graphics pipeline support) |

## Notes

- The library is compute-only. Graphics, swapchain, video, and multi-GPU
  execution beyond enumeration are out of scope for v0.1.
- Device features are requested explicitly through `DeviceOptions.features`; the
  compatibility table records the tested default-feature configuration.
- Timeline semaphores are unsupported on lavapipe and are skipped there; they
  are tested on the RX 9070 XT.
