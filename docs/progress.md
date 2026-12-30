# GATE 2 Progress

## Status
- Step 1 (gate2.sh skeleton): done
- Step 2 (blood build fix): done (build passes)
- Step 3 (layout generator, 47/47): done (Blood sentinel + C reader, 47/47, stride checked)
- Step 4 (negative controls): done (unchecked struct, swapped fields, shifted type, extra trailing field) - all failed then reverted
- Step 5 (dlopen loader + typed errors): TODO
- Step 6 (CI + evidence): TODO

## Latest evidence
- `blood check`: ok
- `blood test --engine native`: 37/37 pass
- `blood build`: ok
- Layout sentinel: `SENTINEL_OK checked=47` (all 47 @repr(C) structs in src/vk/, every field, 2-element stride)
- Discovery enforcement: `discovered=47 checked=47 unchecked=0`
- Negative controls: all 4 produced FAIL_DETECTED then reverted

## Next
- Step 5: switch libvulkan to dlopen/dlsym (not linked at build time), return typed Blood errors for missing loader and missing symbol.
