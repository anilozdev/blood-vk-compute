# Phase 0 Evidence

## Toolchain
```text
$ /home/anilo/.blood/toolchains/v0.0.26/blood --version
blood 0.0.26 (#9278c48e, store vintage #33f2e756)

$ vulkaninfo --summary (head)
Vulkan Instance Version: 1.4.370
WARNING: radv is not a conformant Vulkan implementation, testing use only.

$ glslc --version
shaderc v2026.5 / spirv-tools v2026.5 / glslang 16.2.0

$ spirv-val --version
SPIRV-Tools v2026.5
```

## Guides read
- `blood guide ffi` (saved/reviewed)
- `blood guide testing` (saved/reviewed)
- `blood guide list` reviewed (language/ownership/effects/bytes/packages/perf/traps available)

## GATE 0 probes

### vkEnumerateInstanceVersion (extern service)
```text
vkEnumerateInstanceVersion rc=0 version=4211058
```
Decoded: Vulkan 1.4.370.

### @indirect probe
```text
fp=4035247008
rc=0 ver=4211058
```
Note: required adding `@indirect` to package `ffi.symbols` for the probe run.

## Existing codebase sanity
```text
$ blood check
ok: check

$ blood test --engine native
passed=37 failed=0 skipped=0 refused=0
```

## Prior art
- `obselate/vkblood` noted as prior art (Vulkan loader in Blood). Not copied; license/limits to be reviewed in detail.

## Status
- GATE 0: probes PASS (including @indirect). Prior-art review note recorded (detail follow-up needed).

## Prior art
- Reviewed `obselate/vkblood` README (fetched). Notes in `docs/prior_art_vkblood.md`.
- License: dual MIT/Apache-2.0. No code copied.

## GATE 0
- PASS (probes + vkEnumerateInstanceVersion real version). Evidence recorded.
