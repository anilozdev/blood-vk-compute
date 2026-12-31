# Phase 0 probe: nullable pointers and pNext chains

## Evidence (code-level)
- Nullable handles/pointers represented as `0u64` in FFI calls (e.g. allocator `p_allocator: u64 = 0`, optional pointers).
- `pNext` fields exist in @repr(C) Vulkan structs and are set to `0` or chain pointers (e.g. create-info structs in `src/vk/ffi.blood` / usage in `lib.blood`).
- Debug messenger / extension chaining paths use pNext-capable struct layouts.

## Commands
```text
$ grep -n "p_next" src/vk/ffi.blood | head
6:    pub p_next: u64
...
```

## Result
PASS (limited/usage-based). No dedicated standalone runtime probe artifact beyond existing native tests and layout sentinel.
