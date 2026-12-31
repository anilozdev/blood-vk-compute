# Phase 2 blocker: full dispatch conversion not green

## Status
- gate2.sh RED: PASS=22 FAIL=5.
- Baseline reverted: `blood check` passes.
- Required unmet: delete src/vk_loader.c + remove from package.blood, convert all VulkanFFI.vk* call sites to Blood dispatch table (@indirect), no non-@indirect vk extern declarations, null-dispatch SymbolNotFound negative control/evidence.

## What exists
- `tools/ffi_indirect.blood.generated` (vk externs as @indirect)
- `tools/dispatch_wrappers.blood.generated` (null-check returns -1001 for i32)
- `tools/convert_to_dispatch.py` (mechanical migration script)
- `src/vk/loader.blood` (Blood dlopen/dlsym loader, typed errors)

## Evidence
- Repeated apply attempts: `blood check` -> 83 definition(s) refused (Unsafe/Dl wiring + dispatch/caller arity cascade across tests/examples/ai_ops/tensor/bench/infra/runtime_ext). Reverted each time to keep baseline green.

## Needed
Sustained multi-file refactor: apply indirect ffi/wrappers, fix Unsafe/Dl provide wiring in all tests/examples, thread VkDispatch through raw-handle functions and update callers, compile/test per batch, then delete C loader and add null-dispatch gate2 evidence.
