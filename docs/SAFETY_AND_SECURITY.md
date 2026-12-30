# Safety and Security

## Untrusted Input Hardening
- **SPIR-V (`validate_spirv`, `reflect_spirv`)**: Enforces minimum size (`>= 20` bytes), 4-byte alignment, little-endian magic `0x07230203`, and instruction `word_count` bounds checks inside the reflection loop.
- **`safetensors` (`parse_safetensors_entries`)**: Rejects truncated headers, integer overflows, `data_begin > data_end`, offsets beyond `total_file_size - data_offset`, and overlapping tensor byte ranges.
- **`GGUF` (`parse_gguf_header`)**: Validates minimum 24-byte header, `"GGUF"` magic bytes, and supported versions (`2` or `3`).
- **`PipelineCache` (`validate_pipeline_cache_header`)**: Validates header length, `VK_PIPELINE_CACHE_HEADER_VERSION_ONE`, `vendorID`, and `deviceID` before passing disk cache bytes to the Vulkan driver.

## Memory & Concurrency Safety
- All typed buffer/slice transfer helpers check integer multiplication overflow via `checked_mul_u64` in Blood and `SIZE_MAX / sizeof(T)` in `src/vk_helpers.c`.
- Non-coherent `flush_mapped_range` / `invalidate_mapped_range` clamp rounded sizes to `allocation_size` (`VUID-VkMappedMemoryRange-size-01390`).
- `CommandBatch` tracks `recording`, `has_recorded`, and `in_flight` state (mirrored atomically in C) to prevent invalid command buffer resets and double submits.
- `StagingBelt` tracks fenced in-flight tail offsets to prevent ring-buffer wraparound overwrites.
- `src/vk_helpers.c` is verified with `clang -Wall -Wextra -Werror -fsanitize=address,undefined` via `tools/test_c_helpers.c`.
