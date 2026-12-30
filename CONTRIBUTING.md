# Contributing to blood-vk-compute

Thank you for contributing!

## Rules
1. **Language Policy**: All code, comments, shaders, scripts, tests, and documentation must be written in **English**.
2. **Header-Free C**: `src/vk_helpers.c` and `src/vk_kernels.c` must not `#include <vulkan/vulkan.h>` or OS-specific headers.
3. **FFI Lifetimes**: Always call `keep(...)` after Vulkan FFI calls that consume raw addresses extracted via `bv_slice_ptr`, `bv_mut_slice_ptr`, or `bv_u32_slice_ptr`.
4. **Effect Boundaries**: Never mix `extern service VulkanFFI` with regular services (such as `std.sys.SystemFs`) in the same `provide { ... }` block; nest them instead.
5. **Backward Compatibility**: Do not break existing `pub fn` signatures without a major version bump.

## Verification Checklist
Before submitting a pull request, verify:

```sh
python3 tools/compile_shaders.py
clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
clang -Wall -Wextra -Werror -fsanitize=address,undefined src/vk_helpers.c tools/test_c_helpers.c -o /tmp/test_vk_helpers && /tmp/test_vk_helpers
blood check
blood test --engine vm -k vk_
blood test --engine native
```
