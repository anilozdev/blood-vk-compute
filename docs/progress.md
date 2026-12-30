# GATE 2 Progress

## Status
- [x] Step 1 (gate2.sh skeleton): done
- [x] Step 2 (blood build fix): done
- [x] Step 3 (layout generator, 47/47): done
- [x] Step 4 (negative controls): done
- [x] Step 5 (dlopen loader + typed errors): done
- [x] Step 6 (CI + evidence): done

## Evidence
- `blood check`: ok
- `blood test --engine native`: 37/37 pass
- `blood build`: ok
- Layout sentinel: `SENTINEL_OK checked=47` (all 47 @repr(C) structs, every field, 2-element stride)
- Discovery enforcement: discovered=47 checked=47 unchecked=0
- Negative controls: unchecked_struct, swapped_fields, shifted_type, extra_trailing_field (all FAIL_DETECTED then reverted)
- libvulkan: dlopen/dlsym loader (`src/vk_loader.c`), no vulkan libs in package.blood
- Missing loader: rc=-1000 => VkErrorKind.LoaderNotFound (typed)
- Missing symbol: rc=-1001 => VkErrorKind.SymbolNotFound (typed)
- CI: scripts/ci.sh + .github/workflows/ci.yml run layout sentinel

## Next
- GATE 2 complete; do not start Phase 3.
