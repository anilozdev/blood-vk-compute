# GATE 2 Progress

## Why PASS went 18 -> 15 (then restored)
- Earlier gate2.sh counted 4 negative-control checks individually (4 PASS lines). A previous rewrite collapsed them into 1 PASS line ("negative controls (all failed then reverted)"), dropping total from 18 to 15 while still running them.
- Restored: gate2.sh now runs `tools/run_negative_controls.sh` (temp copy) AND reports each of the 4 negative controls as its own PASS/FAIL.

## Current state
- gate2.sh is RED by design (new checks added for Blood dispatch conversion).
- New failing checks:
  - src/vk_loader.c still exists / package.blood references it
  - direct VulkanFFI.vk* call sites remain
  - extern vk* declarations still linked (non-@indirect)
  - (binary checks currently pass but will be re-validated after conversion)

## Next
- Convert all direct extern vk* calls to Blood dispatch table and delete src/vk_loader.c.
- Generate wrappers/mechanical transform where possible.
- Convert in batches, run blood test after each batch, commit each one.
- Keep VkResult error handling unchanged.
- Add null-dispatch-entry negative control (must return SymbolNotFound, not crash).
