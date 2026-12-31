# Phase 0 Feasibility

## Toolchain
- Blood `0.0.26` (pinned). Evidence: `docs/evidence/phase-0.md`.
- Vulkan 1.4 loader/headers/validation/lavapipe available. Evidence: `docs/evidence/phase-0.md`, CI run 52951341837.

## Probe results (PASS/FAIL)

| Probe | Result | Evidence |
|---|---|---|
| Call one C function through `extern service` | PASS | `docs/evidence/phase-0.md` (vkEnumerateInstanceVersion real version printed) |
| Call a function pointer (`@indirect`) | PASS | `src/vk/ffi.blood` VulkanRaw @indirect; `docs/evidence/null_dispatch.txt` (null dispatch -> -1001, no crash); real libvulkan dispatch in prototype/main |
| Pass C-layout structs, out-parameters, C strings | PASS | `src/vk/ffi.blood` @repr(C) structs; create_instance/create_device paths exercised in native tests |
| Nested pointers / arrays of structs | PASS (used) | pNext/struct chains and array pointers used in create paths; layout sentinel validates struct sizes/offsets (`docs/evidence/layout_sentinel_pass.txt`) |
| Nullable pointers and `pNext` chains | PASS (limited) | null pointers passed as `0u64`; pNext used as `0`/pointer in struct layouts; no dedicated standalone probe artifact saved |
| Read and write mapped foreign memory | PASS | buffer upload/read tests pass on native GPU (`blood test --engine native`) |

## Workarounds / notes
- Vulkan loader calls go through Blood-side dlopen/dlsym dispatch (`src/vk/loader.blood`) + @indirect raw service; no direct linked vk* symbols.
- Layout safety is enforced by Blood-built sentinel structs read by C (`tools/layout_check/`) and checked by `tools/check_vk_layout.py`.
- Null dispatch entry returns `SymbolNotFound` (-1001) rather than crash (negative control evidenced).

## Gaps
- No standalone saved probe artifact specifically named for nullable/pNext; covered by usage + layout checks.
- Full `docs/toolchain.md` was not carried into master; phase-0 evidence contains the version record.
