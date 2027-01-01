# GATE 2 Progress (historical)

This file records an intermediate Gate 2 state from the dispatch-conversion work.
It is not the current project status.

## Historical note
- Earlier `gate2.sh` counted 4 negative-control checks individually. A rewrite collapsed them into 1 PASS line, then restored per-control reporting.
- At that time Gate 2 was treated as RED while Blood dispatch conversion was unfinished (`src/vk_loader.c`, direct `VulkanFFI.vk*` call sites, non-`@indirect` vk externs).

## Current state
- Dispatch conversion is complete. `src/vk/loader.blood` loads Vulkan at runtime.
- Living project status: Gates 2–9 have recorded PASS evidence under `docs/evidence/`.
- See `docs/evidence/phase-2.md` through `docs/evidence/phase-9.md` for frozen command output.
