# Audit (2026-12-31)

## Unticked [x] items (no saved command output / not satisfied)
- Read every relevant guide card (no evidence file saved).
- Review obselate/vkblood prior art (note exists, but no command output saved in evidence).
- Layout requirement (dirs exist, not evidenced as required structure).
- CI running on lavapipe (workflow exists, no run output saved).
- GATE 1 build pass (evidence shows `blood build` fails for library package with no entry).
- Define handles/enums/flags/structs (code exists, no dedicated evidence).
- Map every VkResult to typed Blood error (code exists, no dedicated evidence).
- C helper emits sizeof/offsetof for every bound struct (partial harness only).

## Phase 4+ code already written (UNVERIFIED)
- lib.blood, ffi.blood, ai_ops.blood, tensor.blood, infra.blood, runtime_ext.blood, kernels.blood, bench.blood
- gpu_integration_tests.blood, unit_tests.blood
- examples/* (gguf_text_gen, llm_inference, llm_runner, vision_pipeline, multi_gpu_bench, vs_raw_vulkan_bench)
- src/vk_helpers.c, src/vk_kernels.c, tools/compile_shaders.py, scripts/ci.sh
Treat all as unverified until gate evidence is produced.
