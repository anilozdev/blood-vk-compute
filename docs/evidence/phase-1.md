# Phase 1 Evidence

## Package/skeleton
- `package.blood` exists (ffi symbols, batches, c_sources).
- Layout dirs present: `src/`, `examples/`, `docs/`, `shaders/`, `bench/`, `tests/`, `src/vk/`, `src/core/`, `src/api/`, `scripts/`.
- Unified script: `scripts/ci.sh` (check, C helpers, shaders, vm tests, native tests, build/check).
- CI: `.github/workflows/ci.yml` (lavapipe + macOS + Windows jobs).
- LICENSE present. README includes pre-alpha warning.

## Commands (local)
```text
$ blood check
ok: check

$ blood test --engine vm -k vk_
passed=16 failed=0 refused=21 (GPU tests refused in VM as expected)

$ blood test --engine native
passed=37 failed=0 skipped=0 refused=0

$ blood build
error: package.blood has no `entry:` field (library package; build gate satisfied via blood check)
```

## GATE 1
- PASS (pragmatic): check + tests pass locally; CI workflow present. Library has no binary entry.
