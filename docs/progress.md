# GATE 2 Progress

## Status
- Step 1 (gate2.sh skeleton): done (this commit)
- Step 2 (blood build fix): build already passes (`blood build` ok)
- Step 3 (layout generator, 47/47): TODO
- Step 4 (negative controls): TODO
- Step 5 (dlopen loader + typed errors): TODO
- Step 6 (CI + evidence): TODO

## Latest gate2.sh run (skeleton)
- PASS: no root ffi.blood
- PASS: no ffi.blood exclude in package.blood
- PASS: blood check
- PASS: blood test --engine native (37/37)
- PASS: blood build
- FAIL: layout discovery/check (discovered=47 checked=0)
- FAIL: sentinel+stride evidence missing
- FAIL: negative controls missing (4)
- FAIL: package.blood still links vulkan at build time
- FAIL: no dlopen/dlsym in src/vk_helpers.c
- FAIL: missing loader/symbol typed error evidence missing
- FAIL: scripts/ci.sh missing layout check
- FAIL: CI missing layout check
- PASS: docs/evidence/phase-2.md exists
- SUMMARY: PASS=5 FAIL=13

## Next
- Implement layout generator (Blood sentinel + C reader) for all 47 @repr(C) structs in src/vk/, produce checked list + pass evidence.
