# Toolchain (pinned)

## Blood
- Version: `blood 0.0.26 (#9278c48e, store vintage #33f2e756)`
- Installed path: `/home/anilo/.blood/toolchains/v0.0.26/blood`
- Install script: not re-run in this session (toolchain already present). Official install path inspected via existing installation; version pinned above.

## Vulkan / shader tools
- Vulkan loader: `libvulkan.so.1` (`/usr/lib/libvulkan.so.1`)
- Vulkan instance: `1.4.370` (from `vulkaninfo`)
- GPU/driver observed: AMD Radeon RX 9070 XT (RADV), RADV reports "not a conformant Vulkan implementation, testing use only" warning.
- `glslc`: `2026.5` / `1:1.4.370.0`
- `spirv-val`: `SPIRV-Tools v2026.5`
- `vulkaninfo`: present (`/usr/bin/vulkaninfo`)

## Verification commands
```sh
/home/anilo/.blood/toolchains/v0.0.26/blood --version
vulkaninfo --summary
glslc --version
spirv-val --version
```
