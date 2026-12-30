# Phase 2 blocker: full Blood @indirect loader conversion

## What works
- Blood dlopen/dlsym loader exists: `src/vk/loader.blood` (`vk_load_dispatch`) resolves all 91 Vulkan symbols via dlopen/dlsym and returns typed `VkErrorKind.LoaderNotFound` / `SymbolNotFound`.
- Blood tests pass: `blood test --engine native -k loader` => 2 passed (missing loader, missing symbol).
- @indirect works (Blood 0.0.26): minimal repro `/tmp/opencode/indirect` compiled and ran `ok` (vkEnumerateInstanceVersion via dlopen+dlsym+@indirect). Requires `@indirect` in ffi.symbols, `fp: u64` first param, and `provide { std.Unsafe } { provide { S } { ... } }`.

## Blocker
Deleting `src/vk_loader.c` (C forwarder table providing vk* link symbols) breaks build because 438 call sites in `lib.blood` (and examples/tests) call `VulkanFFI.vk*` as direct extern symbols. Converting all call sites to @indirect requires changing every declaration to `@indirect` with `fp: u64` first param and threading a `VkDispatch` pointer through all call paths.

## Repro (delete C loader)
Command:
```sh
rm -f src/vk_loader.c
# remove src/vk_loader.c from package.blood c_sources
blood build
```
Output (tail):
```text
error: native link failed for blood_vk_compute.main -> blood_vk_compute
a native input is missing
```

## Status
Loader logic is in Blood for load/resolve/error mapping; C forwarder shim remains for symbol linkage. Needs approval/decision on full call-site conversion.
