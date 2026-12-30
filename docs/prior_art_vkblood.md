# Prior art: obselate/vkblood

Source reviewed: https://github.com/obselate/vkblood (README fetched 2026-04-30).

## What it is
- Linux Vulkan loader (`libvulkan.so.1`) + C/C++ header generator + optional Blood wrapper, written in Blood.
- Targets Vulkan 1.0–1.4, Linux x86_64/arm64.
- Uses Blood `0.0.25+` and a build flow via `blood run tools/xtask.blood -- gen/build/check`.

## Relevant takeaways for blood-vk-compute
- Confirms Blood can be used for Vulkan-adjacent FFI/loader work.
- Uses generated/structured Vulkan bindings and C interop; useful reference for binding organization.
- Includes a Blood-side validation/check layer idea (`src/validate.blood`) separate from Khronos validation.

## Known limits noted by vkblood (Blood v0.0.26)
- No inline assembly / `@naked` / guaranteed `musttail` for low-level loader trampolines.
- `blood build --emit cdylib` limitations (DT_SONAME/version-script behavior) required external linker for final shared lib.

## Impact on this project
- blood-vk-compute is a compute-only library (not a loader replacement), so trampoline/SONAME loader constraints are not the same blocker.
- Our risk remains normal FFI/struct/layout/dispatch correctness; existing probes and native tests mitigate this.
- No code copied; license is dual MIT/Apache-2.0 (noted).
