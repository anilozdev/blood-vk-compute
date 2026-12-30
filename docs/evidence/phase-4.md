# Phase 4 Evidence (partial)

## Buffer/dispatch round trip
```text
$ blood test --engine native -k "vector add end-to-end"
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```

## Notes
- Existing library implements buffer alloc/map/upload/readback and compute dispatch.
- Full randomized allocate/free + OOM + size-edge matrix not explicitly recorded in this session.

## Staged compute roundtrip
```text
$ blood test --engine native -k "staged compute roundtrip"
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```

## P5 memory/buffer/staging
```text
$ blood test --engine native -k "p5 memory budget"
ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0
```
