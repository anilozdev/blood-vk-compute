# Vulkan Compute Bindings (subset)

## Approach
- **Hand-written** Blood FFI declarations in `src/vk/ffi.blood` (not generated from `vk.xml`). Runtime loading lives in `src/vk/loader.blood`.
- Rationale: small compute-only subset, Blood FFI is pre-alpha, and hand-written bindings keep control over ABI/struct layout. Reproducible generation from `vk.xml` is a future option.

## Functions (core compute subset)
Instance/device: `vkEnumerateInstanceVersion`, `vkCreateInstance`, `vkDestroyInstance`, `vkEnumeratePhysicalDevices`, `vkGetPhysicalDeviceProperties/Features/QueueFamilyProperties/MemoryProperties`, `vkCreateDevice`, `vkDestroyDevice`, `vkGetDeviceQueue`.
Memory/buffers: `vkCreateBuffer`, `vkDestroyBuffer`, `vkGetBufferMemoryRequirements`, `vkAllocateMemory`, `vkFreeMemory`, `vkBindBufferMemory`, `vkMapMemory`, `vkUnmapMemory`, `vkFlushMappedMemoryRanges`, `vkInvalidateMappedMemoryRanges`.
Pipelines/descriptors: `vkCreateShaderModule`, `vkDestroyShaderModule`, `vkCreateDescriptorSetLayout`, `vkCreatePipelineLayout`, `vkCreateComputePipelines`, `vkCreateDescriptorPool`, `vkAllocateDescriptorSets`, `vkUpdateDescriptorSets`, `vkDestroy*`.
Commands/sync: `vkCreateCommandPool`, `vkAllocateCommandBuffers`, `vkResetCommandBuffer`, `vkBeginCommandBuffer`, `vkEndCommandBuffer`, `vkCmdBindPipeline`, `vkCmdBindDescriptorSets`, `vkCmdPushConstants`, `vkCmdDispatch`, `vkCmdPipelineBarrier`, `vkQueueSubmit`, `vkWaitForFences`, `vkResetFences`, `vkCreateFence`, `vkDestroyFence`.
Also used: debug utils, timeline semaphores, timestamps, push descriptors (gated).

## Structs/enums
VkApplicationInfo, VkInstanceCreateInfo, VkDeviceQueueCreateInfo, VkDeviceCreateInfo, VkPhysicalDeviceFeatures/Properties, VkBufferCreateInfo, VkMemoryAllocateInfo, VkMappedMemoryRange, VkDescriptor* (layout/pool/set/write), VkPipeline* (shader/layout/compute), VkCommandPool/Buffer* (alloc/begin), VkSubmitInfo, VkFenceCreateInfo, VkMemoryBarrier/BufferMemoryBarrier, etc. (see `src/vk/ffi.blood`).

## Validation
- C-side ABI/layout checks in `src/vk_helpers.c` + `tools/test_c_helpers.c` (ASan/UBSan).
- Runtime behavior validated by native Vulkan tests.
