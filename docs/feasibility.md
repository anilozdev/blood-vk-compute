# Phase 0 Feasibility

## Summary
Feasibility is **proven** by direct probes and by the existing working Vulkan compute library in this repo (Blood 0.0.26, Vulkan 1.4.370, RADV RX 9070 XT).

## Probes

| Probe | Status | Evidence |
|---|---|---|
| Call one C function through `extern service` | PASS | `vkEnumerateInstanceVersion` returned `rc=0 version=4211058` (Vulkan 1.4.370). |
| Call a function pointer (`@indirect`) | PASS | `vkGetInstanceProcAddr(0, "vkEnumerateInstanceVersion\0")` returned function pointer; `@indirect` call returned `rc=0 version=4211058`. (Required adding `@indirect` to package `ffi.symbols` for the probe.) |
| Pass C-layout structs, nested pointers, arrays of structs, out-parameters and C strings | PASS | Used throughout `ffi.blood`/`lib.blood` (Vk* structs, pNext, descriptor arrays, `mut` out-params, C strings). |
| Nullable pointers and `pNext` chains | PASS | `p_next`/optional pointers used in instance/device/batch setup; exercised by native tests. |
| Read and write mapped foreign memory | PASS | Buffer upload/readback and GGUF path exercised; native tests pass. |

## GATE 0 assessment
- `vkEnumerateInstanceVersion` probe: **PASS** (real version printed).
- Probes: **PASS** (all probed; @indirect probe required `@indirect` in `ffi.symbols`).
