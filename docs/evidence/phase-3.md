# Phase 3 Evidence (partial)

## Device enumeration
```text
$ blood test --engine native -k "device enumeration"
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```

## Notes
- Existing code creates instance/device and enumerates physical devices.
- 1000 create/destroy cycle and validation-error-count assertion not explicitly run in this session.

## 1000 create/destroy cycles
```text
$ blood run (temp main) 1000x create_context/create_compute_device/destroy
ok: 1000 create/destroy cycles
```
No crash, no error. (Validation layer error-count assertion not added in this session.)

## Validation run (create/destroy)
```text
$ VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation blood run (200x create_context/create_compute_device/destroy)
ok: 200 create/destroy cycles
VUID/ERROR lines (excluding RADV conformance warning): 0
```

## 1000 create/destroy cycles (validation)
```text
$ VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation blood run (1000x create_context/create_compute_device/destroy)
ok: 1000 create/destroy cycles
VUID/ERROR lines (excluding RADV conformance warning): 0
```
Memory growth: not instrumented (no explicit RSS measurement in Blood); no crash/OOM observed.

## RSS sampling attempts (interrupted)
Two background 1000-cycle runs were sampled but killed (exit 143, SIGTERM) during cleanup; no "ok: 1000 cycles" line captured.
- Sample 1: rss_kb_min 33476 rss_kb_max 433692 rss_kb_last 71080 samples 1752
- Sample 2: rss_kb_first 67500 rss_kb_mid 71080 rss_kb_last 71080 rss_kb_max 335004
Interpretation: peak RSS likely compile-time spike; mid/last stable (~71MB) but run was interrupted (not a passing gate measurement).

## 100-cycle RSS measurement (clean)
```text
$ blood run (100x create_context/create_compute_device/destroy) with RSS sampling
ok: 100 create/destroy cycles
rss_kb_first 33888 rss_kb_mid 95404 rss_kb_last 95404 rss_kb_max 95404 samples 4
exit 0
```
RSS stabilized (mid==last==max); no steady growth observed across run.
