#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include <vulkan/vulkan.h>

typedef struct VkDispatch {
    uint64_t vkGetInstanceProcAddr;
    uint64_t vkGetDeviceProcAddr;
    uint64_t vkEnumerateInstanceVersion;
    uint64_t vkEnumerateInstanceLayerProperties;
    uint64_t vkEnumerateInstanceExtensionProperties;
    uint64_t vkCreateInstance;
    uint64_t vkDestroyInstance;
    uint64_t vkEnumeratePhysicalDevices;
    uint64_t vkGetPhysicalDeviceProperties;
    uint64_t vkGetPhysicalDeviceProperties2;
    uint64_t vkGetPhysicalDeviceFeatures2;
    uint64_t vkEnumerateDeviceExtensionProperties;
    uint64_t vkGetPhysicalDeviceQueueFamilyProperties;
    uint64_t vkGetPhysicalDeviceMemoryProperties;
    uint64_t vkGetPhysicalDeviceMemoryProperties2;
    uint64_t vkCreateDevice;
    uint64_t vkDestroyDevice;
    uint64_t vkGetDeviceQueue;
    uint64_t vkCreateBuffer;
    uint64_t vkDestroyBuffer;
    uint64_t vkGetBufferMemoryRequirements;
    uint64_t vkGetBufferMemoryRequirements2;
    uint64_t vkGetBufferDeviceAddress;
    uint64_t vkAllocateMemory;
    uint64_t vkFreeMemory;
    uint64_t vkBindBufferMemory;
    uint64_t vkMapMemory;
    uint64_t vkUnmapMemory;
    uint64_t vkFlushMappedMemoryRanges;
    uint64_t vkInvalidateMappedMemoryRanges;
    uint64_t vkCreateShaderModule;
    uint64_t vkDestroyShaderModule;
    uint64_t vkCreatePipelineCache;
    uint64_t vkDestroyPipelineCache;
    uint64_t vkGetPipelineCacheData;
    uint64_t vkMergePipelineCaches;
    uint64_t vkCreateDescriptorSetLayout;
    uint64_t vkDestroyDescriptorSetLayout;
    uint64_t vkCreatePipelineLayout;
    uint64_t vkDestroyPipelineLayout;
    uint64_t vkCreateComputePipelines;
    uint64_t vkDestroyPipeline;
    uint64_t vkCreateDescriptorPool;
    uint64_t vkDestroyDescriptorPool;
    uint64_t vkResetDescriptorPool;
    uint64_t vkAllocateDescriptorSets;
    uint64_t vkUpdateDescriptorSets;
    uint64_t vkCreateImage;
    uint64_t vkDestroyImage;
    uint64_t vkGetImageMemoryRequirements;
    uint64_t vkGetImageMemoryRequirements2;
    uint64_t vkBindImageMemory;
    uint64_t vkCreateImageView;
    uint64_t vkDestroyImageView;
    uint64_t vkCreateSampler;
    uint64_t vkDestroySampler;
    uint64_t vkCmdCopyBufferToImage;
    uint64_t vkCmdCopyImageToBuffer;
    uint64_t vkCreateCommandPool;
    uint64_t vkDestroyCommandPool;
    uint64_t vkAllocateCommandBuffers;
    uint64_t vkResetCommandBuffer;
    uint64_t vkBeginCommandBuffer;
    uint64_t vkEndCommandBuffer;
    uint64_t vkCmdBindPipeline;
    uint64_t vkCmdBindDescriptorSets;
    uint64_t vkCmdPushConstants;
    uint64_t vkCmdDispatch;
    uint64_t vkCmdDispatchIndirect;
    uint64_t vkCmdFillBuffer;
    uint64_t vkCmdUpdateBuffer;
    uint64_t vkCmdCopyBuffer;
    uint64_t vkCmdPipelineBarrier;
    uint64_t vkCmdPipelineBarrier2;
    uint64_t vkCreateQueryPool;
    uint64_t vkDestroyQueryPool;
    uint64_t vkCmdResetQueryPool;
    uint64_t vkCmdWriteTimestamp;
    uint64_t vkGetQueryPoolResults;
    uint64_t vkCreateFence;
    uint64_t vkDestroyFence;
    uint64_t vkGetFenceStatus;
    uint64_t vkWaitForFences;
    uint64_t vkResetFences;
    uint64_t vkCreateSemaphore;
    uint64_t vkDestroySemaphore;
    uint64_t vkGetSemaphoreCounterValue;
    uint64_t vkWaitSemaphores;
    uint64_t vkSignalSemaphore;
    uint64_t vkQueueSubmit;
    uint64_t vkDeviceWaitIdle;
} VkDispatch;

static int g_fail = 0;
static void bad(const char *m){ fprintf(stderr, "BAD: %s\n", m); g_fail = 1; }

int check_VkApplicationInfo(const VkApplicationInfo *arr){
  VkApplicationInfo a; VkApplicationInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkApplicationInfo) == 0) bad("VkApplicationInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkApplicationInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkApplicationInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkApplicationInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkApplicationInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pApplicationName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkApplicationInfo.p_application_name[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pApplicationName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkApplicationInfo.p_application_name[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.applicationVersion, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkApplicationInfo.application_version[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.applicationVersion, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkApplicationInfo.application_version[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pEngineName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkApplicationInfo.p_engine_name[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pEngineName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkApplicationInfo.p_engine_name[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.engineVersion, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkApplicationInfo.engine_version[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.engineVersion, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkApplicationInfo.engine_version[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.apiVersion, sizeof(v)); if(v != (uint32_t)(4102)) bad("VkApplicationInfo.api_version[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.apiVersion, sizeof(v)); if(v != (uint32_t)(4358)) bad("VkApplicationInfo.api_version[1]"); }
  if(!g_fail) printf("OK VkApplicationInfo size=%zu\n", sizeof(VkApplicationInfo));
  return g_fail ? 1 : 0;
}

int check_VkInstanceCreateInfo(const VkInstanceCreateInfo *arr){
  VkInstanceCreateInfo a; VkInstanceCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkInstanceCreateInfo) == 0) bad("VkInstanceCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkInstanceCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkInstanceCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkInstanceCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkInstanceCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkInstanceCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkInstanceCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pApplicationInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkInstanceCreateInfo.p_application_info[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pApplicationInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkInstanceCreateInfo.p_application_info[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.enabledLayerCount, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkInstanceCreateInfo.enabled_layer_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.enabledLayerCount, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkInstanceCreateInfo.enabled_layer_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.ppEnabledLayerNames, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkInstanceCreateInfo.pp_enabled_layer_names[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.ppEnabledLayerNames, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkInstanceCreateInfo.pp_enabled_layer_names[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.enabledExtensionCount, sizeof(v)); if(v != (uint32_t)(4102)) bad("VkInstanceCreateInfo.enabled_extension_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.enabledExtensionCount, sizeof(v)); if(v != (uint32_t)(4358)) bad("VkInstanceCreateInfo.enabled_extension_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.ppEnabledExtensionNames, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7ULL)) bad("VkInstanceCreateInfo.pp_enabled_extension_names[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.ppEnabledExtensionNames, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263ULL)) bad("VkInstanceCreateInfo.pp_enabled_extension_names[1]"); }
  if(!g_fail) printf("OK VkInstanceCreateInfo size=%zu\n", sizeof(VkInstanceCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkDeviceQueueCreateInfo(const VkDeviceQueueCreateInfo *arr){
  VkDeviceQueueCreateInfo a; VkDeviceQueueCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDeviceQueueCreateInfo) == 0) bad("VkDeviceQueueCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkDeviceQueueCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkDeviceQueueCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDeviceQueueCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDeviceQueueCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDeviceQueueCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDeviceQueueCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queueFamilyIndex, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDeviceQueueCreateInfo.queue_family_index[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queueFamilyIndex, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDeviceQueueCreateInfo.queue_family_index[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queueCount, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkDeviceQueueCreateInfo.queue_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queueCount, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkDeviceQueueCreateInfo.queue_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pQueuePriorities, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkDeviceQueueCreateInfo.p_queue_priorities[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pQueuePriorities, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkDeviceQueueCreateInfo.p_queue_priorities[1]"); }
  if(!g_fail) printf("OK VkDeviceQueueCreateInfo size=%zu\n", sizeof(VkDeviceQueueCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkDeviceCreateInfo(const VkDeviceCreateInfo *arr){
  VkDeviceCreateInfo a; VkDeviceCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDeviceCreateInfo) == 0) bad("VkDeviceCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkDeviceCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkDeviceCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDeviceCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDeviceCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDeviceCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDeviceCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queueCreateInfoCount, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDeviceCreateInfo.queue_create_info_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queueCreateInfoCount, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDeviceCreateInfo.queue_create_info_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pQueueCreateInfos, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkDeviceCreateInfo.p_queue_create_infos[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pQueueCreateInfos, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkDeviceCreateInfo.p_queue_create_infos[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.enabledLayerCount, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkDeviceCreateInfo.enabled_layer_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.enabledLayerCount, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkDeviceCreateInfo.enabled_layer_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.ppEnabledLayerNames, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6ULL)) bad("VkDeviceCreateInfo.pp_enabled_layer_names[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.ppEnabledLayerNames, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262ULL)) bad("VkDeviceCreateInfo.pp_enabled_layer_names[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.enabledExtensionCount, sizeof(v)); if(v != (uint32_t)(4103)) bad("VkDeviceCreateInfo.enabled_extension_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.enabledExtensionCount, sizeof(v)); if(v != (uint32_t)(4359)) bad("VkDeviceCreateInfo.enabled_extension_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.ppEnabledExtensionNames, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8ULL)) bad("VkDeviceCreateInfo.pp_enabled_extension_names[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.ppEnabledExtensionNames, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264ULL)) bad("VkDeviceCreateInfo.pp_enabled_extension_names[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pEnabledFeatures, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 9ULL)) bad("VkDeviceCreateInfo.p_enabled_features[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pEnabledFeatures, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 265ULL)) bad("VkDeviceCreateInfo.p_enabled_features[1]"); }
  if(!g_fail) printf("OK VkDeviceCreateInfo size=%zu\n", sizeof(VkDeviceCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkQueueFamilyProperties(const VkQueueFamilyProperties *arr){
  VkQueueFamilyProperties a; VkQueueFamilyProperties b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkQueueFamilyProperties) == 0) bad("VkQueueFamilyProperties.sizeof");
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queueFlags, sizeof(v)); if(v != (uint32_t)(4096)) bad("VkQueueFamilyProperties.queue_flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queueFlags, sizeof(v)); if(v != (uint32_t)(4352)) bad("VkQueueFamilyProperties.queue_flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queueCount, sizeof(v)); if(v != (uint32_t)(4097)) bad("VkQueueFamilyProperties.queue_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queueCount, sizeof(v)); if(v != (uint32_t)(4353)) bad("VkQueueFamilyProperties.queue_count[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.timestampValidBits, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkQueueFamilyProperties.timestamp_valid_bits[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.timestampValidBits, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkQueueFamilyProperties.timestamp_valid_bits[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.minImageTransferGranularity.width, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_width[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.minImageTransferGranularity.width, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_width[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.minImageTransferGranularity.height, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_height[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.minImageTransferGranularity.height, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_height[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.minImageTransferGranularity.depth, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_depth[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.minImageTransferGranularity.depth, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_depth[1]"); }
  if(!g_fail) printf("OK VkQueueFamilyProperties size=%zu\n", sizeof(VkQueueFamilyProperties));
  return g_fail ? 1 : 0;
}

int check_VkMemoryRequirements(const VkMemoryRequirements *arr){
  VkMemoryRequirements a; VkMemoryRequirements b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkMemoryRequirements) == 0) bad("VkMemoryRequirements.sizeof");
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0ULL)) bad("VkMemoryRequirements.size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256ULL)) bad("VkMemoryRequirements.size[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.alignment, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkMemoryRequirements.alignment[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.alignment, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkMemoryRequirements.alignment[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.memoryTypeBits, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkMemoryRequirements.memory_type_bits[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.memoryTypeBits, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkMemoryRequirements.memory_type_bits[1]"); }
  if(!g_fail) printf("OK VkMemoryRequirements size=%zu\n", sizeof(VkMemoryRequirements));
  return g_fail ? 1 : 0;
}

int check_VkBufferCreateInfo(const VkBufferCreateInfo *arr){
  VkBufferCreateInfo a; VkBufferCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkBufferCreateInfo) == 0) bad("VkBufferCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkBufferCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkBufferCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkBufferCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkBufferCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkBufferCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkBufferCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkBufferCreateInfo.size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkBufferCreateInfo.size[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.usage, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkBufferCreateInfo.usage[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.usage, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkBufferCreateInfo.usage[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.sharingMode, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkBufferCreateInfo.sharing_mode[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.sharingMode, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkBufferCreateInfo.sharing_mode[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queueFamilyIndexCount, sizeof(v)); if(v != (uint32_t)(4102)) bad("VkBufferCreateInfo.queue_family_index_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queueFamilyIndexCount, sizeof(v)); if(v != (uint32_t)(4358)) bad("VkBufferCreateInfo.queue_family_index_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pQueueFamilyIndices, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7ULL)) bad("VkBufferCreateInfo.p_queue_family_indices[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pQueueFamilyIndices, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263ULL)) bad("VkBufferCreateInfo.p_queue_family_indices[1]"); }
  if(!g_fail) printf("OK VkBufferCreateInfo size=%zu\n", sizeof(VkBufferCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkMemoryAllocateInfo(const VkMemoryAllocateInfo *arr){
  VkMemoryAllocateInfo a; VkMemoryAllocateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkMemoryAllocateInfo) == 0) bad("VkMemoryAllocateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkMemoryAllocateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkMemoryAllocateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkMemoryAllocateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkMemoryAllocateInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.allocationSize, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkMemoryAllocateInfo.allocation_size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.allocationSize, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkMemoryAllocateInfo.allocation_size[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.memoryTypeIndex, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkMemoryAllocateInfo.memory_type_index[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.memoryTypeIndex, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkMemoryAllocateInfo.memory_type_index[1]"); }
  if(!g_fail) printf("OK VkMemoryAllocateInfo size=%zu\n", sizeof(VkMemoryAllocateInfo));
  return g_fail ? 1 : 0;
}

int check_VkMemoryAllocateFlagsInfo(const VkMemoryAllocateFlagsInfo *arr){
  VkMemoryAllocateFlagsInfo a; VkMemoryAllocateFlagsInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkMemoryAllocateFlagsInfo) == 0) bad("VkMemoryAllocateFlagsInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkMemoryAllocateFlagsInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkMemoryAllocateFlagsInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkMemoryAllocateFlagsInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkMemoryAllocateFlagsInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkMemoryAllocateFlagsInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkMemoryAllocateFlagsInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.deviceMask, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkMemoryAllocateFlagsInfo.device_mask[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.deviceMask, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkMemoryAllocateFlagsInfo.device_mask[1]"); }
  if(!g_fail) printf("OK VkMemoryAllocateFlagsInfo size=%zu\n", sizeof(VkMemoryAllocateFlagsInfo));
  return g_fail ? 1 : 0;
}

int check_VkMappedMemoryRange(const VkMappedMemoryRange *arr){
  VkMappedMemoryRange a; VkMappedMemoryRange b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkMappedMemoryRange) == 0) bad("VkMappedMemoryRange.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkMappedMemoryRange.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkMappedMemoryRange.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkMappedMemoryRange.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkMappedMemoryRange.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.memory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkMappedMemoryRange.memory[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.memory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkMappedMemoryRange.memory[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.offset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkMappedMemoryRange.offset[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.offset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkMappedMemoryRange.offset[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkMappedMemoryRange.size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkMappedMemoryRange.size[1]"); }
  if(!g_fail) printf("OK VkMappedMemoryRange size=%zu\n", sizeof(VkMappedMemoryRange));
  return g_fail ? 1 : 0;
}

int check_VkShaderModuleCreateInfo(const VkShaderModuleCreateInfo *arr){
  VkShaderModuleCreateInfo a; VkShaderModuleCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkShaderModuleCreateInfo) == 0) bad("VkShaderModuleCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkShaderModuleCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkShaderModuleCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkShaderModuleCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkShaderModuleCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkShaderModuleCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkShaderModuleCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.codeSize, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkShaderModuleCreateInfo.code_size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.codeSize, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkShaderModuleCreateInfo.code_size[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pCode, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkShaderModuleCreateInfo.p_code[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pCode, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkShaderModuleCreateInfo.p_code[1]"); }
  if(!g_fail) printf("OK VkShaderModuleCreateInfo size=%zu\n", sizeof(VkShaderModuleCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkPipelineCacheCreateInfo(const VkPipelineCacheCreateInfo *arr){
  VkPipelineCacheCreateInfo a; VkPipelineCacheCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkPipelineCacheCreateInfo) == 0) bad("VkPipelineCacheCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkPipelineCacheCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkPipelineCacheCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkPipelineCacheCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkPipelineCacheCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkPipelineCacheCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkPipelineCacheCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.initialDataSize, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkPipelineCacheCreateInfo.initial_data_size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.initialDataSize, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkPipelineCacheCreateInfo.initial_data_size[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pInitialData, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkPipelineCacheCreateInfo.p_initial_data[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pInitialData, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkPipelineCacheCreateInfo.p_initial_data[1]"); }
  if(!g_fail) printf("OK VkPipelineCacheCreateInfo size=%zu\n", sizeof(VkPipelineCacheCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkDescriptorSetLayoutBinding(const VkDescriptorSetLayoutBinding *arr){
  VkDescriptorSetLayoutBinding a; VkDescriptorSetLayoutBinding b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDescriptorSetLayoutBinding) == 0) bad("VkDescriptorSetLayoutBinding.sizeof");
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.binding, sizeof(v)); if(v != (uint32_t)(4096)) bad("VkDescriptorSetLayoutBinding.binding[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.binding, sizeof(v)); if(v != (uint32_t)(4352)) bad("VkDescriptorSetLayoutBinding.binding[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.descriptorType, sizeof(v)); if(v != (uint32_t)(4097)) bad("VkDescriptorSetLayoutBinding.descriptor_type[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.descriptorType, sizeof(v)); if(v != (uint32_t)(4353)) bad("VkDescriptorSetLayoutBinding.descriptor_type[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.descriptorCount, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDescriptorSetLayoutBinding.descriptor_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.descriptorCount, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDescriptorSetLayoutBinding.descriptor_count[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.stageFlags, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDescriptorSetLayoutBinding.stage_flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.stageFlags, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDescriptorSetLayoutBinding.stage_flags[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pImmutableSamplers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkDescriptorSetLayoutBinding.p_immutable_samplers[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pImmutableSamplers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkDescriptorSetLayoutBinding.p_immutable_samplers[1]"); }
  if(!g_fail) printf("OK VkDescriptorSetLayoutBinding size=%zu\n", sizeof(VkDescriptorSetLayoutBinding));
  return g_fail ? 1 : 0;
}

int check_VkDescriptorSetLayoutCreateInfo(const VkDescriptorSetLayoutCreateInfo *arr){
  VkDescriptorSetLayoutCreateInfo a; VkDescriptorSetLayoutCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDescriptorSetLayoutCreateInfo) == 0) bad("VkDescriptorSetLayoutCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkDescriptorSetLayoutCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkDescriptorSetLayoutCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDescriptorSetLayoutCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDescriptorSetLayoutCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDescriptorSetLayoutCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDescriptorSetLayoutCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.bindingCount, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDescriptorSetLayoutCreateInfo.binding_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.bindingCount, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDescriptorSetLayoutCreateInfo.binding_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pBindings, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkDescriptorSetLayoutCreateInfo.p_bindings[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pBindings, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkDescriptorSetLayoutCreateInfo.p_bindings[1]"); }
  if(!g_fail) printf("OK VkDescriptorSetLayoutCreateInfo size=%zu\n", sizeof(VkDescriptorSetLayoutCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkDescriptorPoolSize(const VkDescriptorPoolSize *arr){
  VkDescriptorPoolSize a; VkDescriptorPoolSize b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDescriptorPoolSize) == 0) bad("VkDescriptorPoolSize.sizeof");
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.type, sizeof(v)); if(v != (uint32_t)(4096)) bad("VkDescriptorPoolSize.type_[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.type, sizeof(v)); if(v != (uint32_t)(4352)) bad("VkDescriptorPoolSize.type_[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.descriptorCount, sizeof(v)); if(v != (uint32_t)(4097)) bad("VkDescriptorPoolSize.descriptor_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.descriptorCount, sizeof(v)); if(v != (uint32_t)(4353)) bad("VkDescriptorPoolSize.descriptor_count[1]"); }
  if(!g_fail) printf("OK VkDescriptorPoolSize size=%zu\n", sizeof(VkDescriptorPoolSize));
  return g_fail ? 1 : 0;
}

int check_VkDescriptorPoolCreateInfo(const VkDescriptorPoolCreateInfo *arr){
  VkDescriptorPoolCreateInfo a; VkDescriptorPoolCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDescriptorPoolCreateInfo) == 0) bad("VkDescriptorPoolCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkDescriptorPoolCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkDescriptorPoolCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDescriptorPoolCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDescriptorPoolCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDescriptorPoolCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDescriptorPoolCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.maxSets, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDescriptorPoolCreateInfo.max_sets[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.maxSets, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDescriptorPoolCreateInfo.max_sets[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.poolSizeCount, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkDescriptorPoolCreateInfo.pool_size_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.poolSizeCount, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkDescriptorPoolCreateInfo.pool_size_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pPoolSizes, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkDescriptorPoolCreateInfo.p_pool_sizes[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pPoolSizes, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkDescriptorPoolCreateInfo.p_pool_sizes[1]"); }
  if(!g_fail) printf("OK VkDescriptorPoolCreateInfo size=%zu\n", sizeof(VkDescriptorPoolCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkDescriptorSetAllocateInfo(const VkDescriptorSetAllocateInfo *arr){
  VkDescriptorSetAllocateInfo a; VkDescriptorSetAllocateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDescriptorSetAllocateInfo) == 0) bad("VkDescriptorSetAllocateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkDescriptorSetAllocateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkDescriptorSetAllocateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDescriptorSetAllocateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDescriptorSetAllocateInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.descriptorPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkDescriptorSetAllocateInfo.descriptor_pool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.descriptorPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkDescriptorSetAllocateInfo.descriptor_pool[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.descriptorSetCount, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDescriptorSetAllocateInfo.descriptor_set_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.descriptorSetCount, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDescriptorSetAllocateInfo.descriptor_set_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pSetLayouts, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkDescriptorSetAllocateInfo.p_set_layouts[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pSetLayouts, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkDescriptorSetAllocateInfo.p_set_layouts[1]"); }
  if(!g_fail) printf("OK VkDescriptorSetAllocateInfo size=%zu\n", sizeof(VkDescriptorSetAllocateInfo));
  return g_fail ? 1 : 0;
}

int check_VkDescriptorBufferInfo(const VkDescriptorBufferInfo *arr){
  VkDescriptorBufferInfo a; VkDescriptorBufferInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDescriptorBufferInfo) == 0) bad("VkDescriptorBufferInfo.sizeof");
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.buffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0ULL)) bad("VkDescriptorBufferInfo.buffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.buffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256ULL)) bad("VkDescriptorBufferInfo.buffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.offset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDescriptorBufferInfo.offset[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.offset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDescriptorBufferInfo.offset[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.range, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkDescriptorBufferInfo.range[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.range, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkDescriptorBufferInfo.range[1]"); }
  if(!g_fail) printf("OK VkDescriptorBufferInfo size=%zu\n", sizeof(VkDescriptorBufferInfo));
  return g_fail ? 1 : 0;
}

int check_VkWriteDescriptorSet(const VkWriteDescriptorSet *arr){
  VkWriteDescriptorSet a; VkWriteDescriptorSet b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkWriteDescriptorSet) == 0) bad("VkWriteDescriptorSet.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkWriteDescriptorSet.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkWriteDescriptorSet.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkWriteDescriptorSet.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkWriteDescriptorSet.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.dstSet, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkWriteDescriptorSet.dst_set[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.dstSet, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkWriteDescriptorSet.dst_set[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.dstBinding, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkWriteDescriptorSet.dst_binding[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.dstBinding, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkWriteDescriptorSet.dst_binding[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.dstArrayElement, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkWriteDescriptorSet.dst_array_element[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.dstArrayElement, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkWriteDescriptorSet.dst_array_element[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.descriptorCount, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkWriteDescriptorSet.descriptor_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.descriptorCount, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkWriteDescriptorSet.descriptor_count[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.descriptorType, sizeof(v)); if(v != (uint32_t)(4102)) bad("VkWriteDescriptorSet.descriptor_type[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.descriptorType, sizeof(v)); if(v != (uint32_t)(4358)) bad("VkWriteDescriptorSet.descriptor_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pImageInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7ULL)) bad("VkWriteDescriptorSet.p_image_info[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pImageInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263ULL)) bad("VkWriteDescriptorSet.p_image_info[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pBufferInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8ULL)) bad("VkWriteDescriptorSet.p_buffer_info[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pBufferInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264ULL)) bad("VkWriteDescriptorSet.p_buffer_info[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pTexelBufferView, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 9ULL)) bad("VkWriteDescriptorSet.p_texel_buffer_view[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pTexelBufferView, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 265ULL)) bad("VkWriteDescriptorSet.p_texel_buffer_view[1]"); }
  if(!g_fail) printf("OK VkWriteDescriptorSet size=%zu\n", sizeof(VkWriteDescriptorSet));
  return g_fail ? 1 : 0;
}

int check_VkPushConstantRange(const VkPushConstantRange *arr){
  VkPushConstantRange a; VkPushConstantRange b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkPushConstantRange) == 0) bad("VkPushConstantRange.sizeof");
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.stageFlags, sizeof(v)); if(v != (uint32_t)(4096)) bad("VkPushConstantRange.stage_flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.stageFlags, sizeof(v)); if(v != (uint32_t)(4352)) bad("VkPushConstantRange.stage_flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.offset, sizeof(v)); if(v != (uint32_t)(4097)) bad("VkPushConstantRange.offset[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.offset, sizeof(v)); if(v != (uint32_t)(4353)) bad("VkPushConstantRange.offset[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.size, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkPushConstantRange.size[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.size, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkPushConstantRange.size[1]"); }
  if(!g_fail) printf("OK VkPushConstantRange size=%zu\n", sizeof(VkPushConstantRange));
  return g_fail ? 1 : 0;
}

int check_VkPipelineLayoutCreateInfo(const VkPipelineLayoutCreateInfo *arr){
  VkPipelineLayoutCreateInfo a; VkPipelineLayoutCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkPipelineLayoutCreateInfo) == 0) bad("VkPipelineLayoutCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkPipelineLayoutCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkPipelineLayoutCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkPipelineLayoutCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkPipelineLayoutCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkPipelineLayoutCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkPipelineLayoutCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.setLayoutCount, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkPipelineLayoutCreateInfo.set_layout_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.setLayoutCount, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkPipelineLayoutCreateInfo.set_layout_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pSetLayouts, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkPipelineLayoutCreateInfo.p_set_layouts[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pSetLayouts, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkPipelineLayoutCreateInfo.p_set_layouts[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.pushConstantRangeCount, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkPipelineLayoutCreateInfo.push_constant_range_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.pushConstantRangeCount, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkPipelineLayoutCreateInfo.push_constant_range_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pPushConstantRanges, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6ULL)) bad("VkPipelineLayoutCreateInfo.p_push_constant_ranges[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pPushConstantRanges, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262ULL)) bad("VkPipelineLayoutCreateInfo.p_push_constant_ranges[1]"); }
  if(!g_fail) printf("OK VkPipelineLayoutCreateInfo size=%zu\n", sizeof(VkPipelineLayoutCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkSpecializationInfo(const VkSpecializationInfo *arr){
  VkSpecializationInfo a; VkSpecializationInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkSpecializationInfo) == 0) bad("VkSpecializationInfo.sizeof");
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.mapEntryCount, sizeof(v)); if(v != (uint32_t)(4096)) bad("VkSpecializationInfo.map_entry_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.mapEntryCount, sizeof(v)); if(v != (uint32_t)(4352)) bad("VkSpecializationInfo.map_entry_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pMapEntries, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkSpecializationInfo.p_map_entries[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pMapEntries, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkSpecializationInfo.p_map_entries[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.dataSize, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkSpecializationInfo.data_size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.dataSize, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkSpecializationInfo.data_size[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pData, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkSpecializationInfo.p_data[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pData, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkSpecializationInfo.p_data[1]"); }
  if(!g_fail) printf("OK VkSpecializationInfo size=%zu\n", sizeof(VkSpecializationInfo));
  return g_fail ? 1 : 0;
}

int check_VkPipelineShaderStageCreateInfo(const VkPipelineShaderStageCreateInfo *arr){
  VkPipelineShaderStageCreateInfo a; VkPipelineShaderStageCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkPipelineShaderStageCreateInfo) == 0) bad("VkPipelineShaderStageCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkPipelineShaderStageCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkPipelineShaderStageCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkPipelineShaderStageCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkPipelineShaderStageCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkPipelineShaderStageCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkPipelineShaderStageCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.stage, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkPipelineShaderStageCreateInfo.stage[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.stage, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkPipelineShaderStageCreateInfo.stage[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.module, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkPipelineShaderStageCreateInfo.module[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.module, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkPipelineShaderStageCreateInfo.module[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkPipelineShaderStageCreateInfo.p_name[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkPipelineShaderStageCreateInfo.p_name[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pSpecializationInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6ULL)) bad("VkPipelineShaderStageCreateInfo.p_specialization_info[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pSpecializationInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262ULL)) bad("VkPipelineShaderStageCreateInfo.p_specialization_info[1]"); }
  if(!g_fail) printf("OK VkPipelineShaderStageCreateInfo size=%zu\n", sizeof(VkPipelineShaderStageCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkComputePipelineCreateInfo(const VkComputePipelineCreateInfo *arr){
  VkComputePipelineCreateInfo a; VkComputePipelineCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkComputePipelineCreateInfo) == 0) bad("VkComputePipelineCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkComputePipelineCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkComputePipelineCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkComputePipelineCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkComputePipelineCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkComputePipelineCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkComputePipelineCreateInfo.flags[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.stage.sType, sizeof(v)); if(v != (int32_t)(8492)) bad("VkComputePipelineCreateInfo.stage.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.stage.sType, sizeof(v)); if(v != (int32_t)(-8748)) bad("VkComputePipelineCreateInfo.stage.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.stage.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 301ULL)) bad("VkComputePipelineCreateInfo.stage.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.stage.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 557ULL)) bad("VkComputePipelineCreateInfo.stage.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.stage.flags, sizeof(v)); if(v != (uint32_t)(4398)) bad("VkComputePipelineCreateInfo.stage.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.stage.flags, sizeof(v)); if(v != (uint32_t)(4654)) bad("VkComputePipelineCreateInfo.stage.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.stage.stage, sizeof(v)); if(v != (uint32_t)(4399)) bad("VkComputePipelineCreateInfo.stage.stage[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.stage.stage, sizeof(v)); if(v != (uint32_t)(4655)) bad("VkComputePipelineCreateInfo.stage.stage[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.stage.module, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 304ULL)) bad("VkComputePipelineCreateInfo.stage.module[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.stage.module, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 560ULL)) bad("VkComputePipelineCreateInfo.stage.module[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.stage.pName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 305ULL)) bad("VkComputePipelineCreateInfo.stage.p_name[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.stage.pName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 561ULL)) bad("VkComputePipelineCreateInfo.stage.p_name[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.stage.pSpecializationInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 306ULL)) bad("VkComputePipelineCreateInfo.stage.p_specialization_info[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.stage.pSpecializationInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 562ULL)) bad("VkComputePipelineCreateInfo.stage.p_specialization_info[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.layout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkComputePipelineCreateInfo.layout[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.layout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkComputePipelineCreateInfo.layout[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.basePipelineHandle, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkComputePipelineCreateInfo.base_pipeline_handle[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.basePipelineHandle, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkComputePipelineCreateInfo.base_pipeline_handle[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.basePipelineIndex, sizeof(v)); if(v != (int32_t)(8198)) bad("VkComputePipelineCreateInfo.base_pipeline_index[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.basePipelineIndex, sizeof(v)); if(v != (int32_t)(-8454)) bad("VkComputePipelineCreateInfo.base_pipeline_index[1]"); }
  if(!g_fail) printf("OK VkComputePipelineCreateInfo size=%zu\n", sizeof(VkComputePipelineCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkCommandPoolCreateInfo(const VkCommandPoolCreateInfo *arr){
  VkCommandPoolCreateInfo a; VkCommandPoolCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkCommandPoolCreateInfo) == 0) bad("VkCommandPoolCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkCommandPoolCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkCommandPoolCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkCommandPoolCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkCommandPoolCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkCommandPoolCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkCommandPoolCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queueFamilyIndex, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkCommandPoolCreateInfo.queue_family_index[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queueFamilyIndex, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkCommandPoolCreateInfo.queue_family_index[1]"); }
  if(!g_fail) printf("OK VkCommandPoolCreateInfo size=%zu\n", sizeof(VkCommandPoolCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkCommandBufferAllocateInfo(const VkCommandBufferAllocateInfo *arr){
  VkCommandBufferAllocateInfo a; VkCommandBufferAllocateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkCommandBufferAllocateInfo) == 0) bad("VkCommandBufferAllocateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkCommandBufferAllocateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkCommandBufferAllocateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkCommandBufferAllocateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkCommandBufferAllocateInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.commandPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkCommandBufferAllocateInfo.command_pool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.commandPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkCommandBufferAllocateInfo.command_pool[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.level, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkCommandBufferAllocateInfo.level[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.level, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkCommandBufferAllocateInfo.level[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.commandBufferCount, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkCommandBufferAllocateInfo.command_buffer_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.commandBufferCount, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkCommandBufferAllocateInfo.command_buffer_count[1]"); }
  if(!g_fail) printf("OK VkCommandBufferAllocateInfo size=%zu\n", sizeof(VkCommandBufferAllocateInfo));
  return g_fail ? 1 : 0;
}

int check_VkCommandBufferBeginInfo(const VkCommandBufferBeginInfo *arr){
  VkCommandBufferBeginInfo a; VkCommandBufferBeginInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkCommandBufferBeginInfo) == 0) bad("VkCommandBufferBeginInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkCommandBufferBeginInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkCommandBufferBeginInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkCommandBufferBeginInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkCommandBufferBeginInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkCommandBufferBeginInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkCommandBufferBeginInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pInheritanceInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkCommandBufferBeginInfo.p_inheritance_info[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pInheritanceInfo, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkCommandBufferBeginInfo.p_inheritance_info[1]"); }
  if(!g_fail) printf("OK VkCommandBufferBeginInfo size=%zu\n", sizeof(VkCommandBufferBeginInfo));
  return g_fail ? 1 : 0;
}

int check_VkSubmitInfo(const VkSubmitInfo *arr){
  VkSubmitInfo a; VkSubmitInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkSubmitInfo) == 0) bad("VkSubmitInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkSubmitInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkSubmitInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkSubmitInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkSubmitInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.waitSemaphoreCount, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSubmitInfo.wait_semaphore_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.waitSemaphoreCount, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSubmitInfo.wait_semaphore_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pWaitSemaphores, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkSubmitInfo.p_wait_semaphores[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pWaitSemaphores, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkSubmitInfo.p_wait_semaphores[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pWaitDstStageMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkSubmitInfo.p_wait_dst_stage_mask[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pWaitDstStageMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkSubmitInfo.p_wait_dst_stage_mask[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.commandBufferCount, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkSubmitInfo.command_buffer_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.commandBufferCount, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkSubmitInfo.command_buffer_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pCommandBuffers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6ULL)) bad("VkSubmitInfo.p_command_buffers[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pCommandBuffers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262ULL)) bad("VkSubmitInfo.p_command_buffers[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.signalSemaphoreCount, sizeof(v)); if(v != (uint32_t)(4103)) bad("VkSubmitInfo.signal_semaphore_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.signalSemaphoreCount, sizeof(v)); if(v != (uint32_t)(4359)) bad("VkSubmitInfo.signal_semaphore_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pSignalSemaphores, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8ULL)) bad("VkSubmitInfo.p_signal_semaphores[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pSignalSemaphores, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264ULL)) bad("VkSubmitInfo.p_signal_semaphores[1]"); }
  if(!g_fail) printf("OK VkSubmitInfo size=%zu\n", sizeof(VkSubmitInfo));
  return g_fail ? 1 : 0;
}

int check_VkTimelineSemaphoreSubmitInfo(const VkTimelineSemaphoreSubmitInfo *arr){
  VkTimelineSemaphoreSubmitInfo a; VkTimelineSemaphoreSubmitInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkTimelineSemaphoreSubmitInfo) == 0) bad("VkTimelineSemaphoreSubmitInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkTimelineSemaphoreSubmitInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkTimelineSemaphoreSubmitInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkTimelineSemaphoreSubmitInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkTimelineSemaphoreSubmitInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.waitSemaphoreValueCount, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkTimelineSemaphoreSubmitInfo.wait_semaphore_value_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.waitSemaphoreValueCount, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkTimelineSemaphoreSubmitInfo.wait_semaphore_value_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pWaitSemaphoreValues, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkTimelineSemaphoreSubmitInfo.p_wait_semaphore_values[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pWaitSemaphoreValues, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkTimelineSemaphoreSubmitInfo.p_wait_semaphore_values[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.signalSemaphoreValueCount, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkTimelineSemaphoreSubmitInfo.signal_semaphore_value_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.signalSemaphoreValueCount, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkTimelineSemaphoreSubmitInfo.signal_semaphore_value_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pSignalSemaphoreValues, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkTimelineSemaphoreSubmitInfo.p_signal_semaphore_values[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pSignalSemaphoreValues, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkTimelineSemaphoreSubmitInfo.p_signal_semaphore_values[1]"); }
  if(!g_fail) printf("OK VkTimelineSemaphoreSubmitInfo size=%zu\n", sizeof(VkTimelineSemaphoreSubmitInfo));
  return g_fail ? 1 : 0;
}

int check_VkBufferCopy(const VkBufferCopy *arr){
  VkBufferCopy a; VkBufferCopy b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkBufferCopy) == 0) bad("VkBufferCopy.sizeof");
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.srcOffset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0ULL)) bad("VkBufferCopy.src_offset[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.srcOffset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256ULL)) bad("VkBufferCopy.src_offset[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.dstOffset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkBufferCopy.dst_offset[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.dstOffset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkBufferCopy.dst_offset[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkBufferCopy.size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkBufferCopy.size[1]"); }
  if(!g_fail) printf("OK VkBufferCopy size=%zu\n", sizeof(VkBufferCopy));
  return g_fail ? 1 : 0;
}

int check_VkMemoryBarrier(const VkMemoryBarrier *arr){
  VkMemoryBarrier a; VkMemoryBarrier b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkMemoryBarrier) == 0) bad("VkMemoryBarrier.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkMemoryBarrier.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkMemoryBarrier.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkMemoryBarrier.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkMemoryBarrier.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.srcAccessMask, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkMemoryBarrier.src_access_mask[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.srcAccessMask, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkMemoryBarrier.src_access_mask[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.dstAccessMask, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkMemoryBarrier.dst_access_mask[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.dstAccessMask, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkMemoryBarrier.dst_access_mask[1]"); }
  if(!g_fail) printf("OK VkMemoryBarrier size=%zu\n", sizeof(VkMemoryBarrier));
  return g_fail ? 1 : 0;
}

int check_VkBufferMemoryBarrier(const VkBufferMemoryBarrier *arr){
  VkBufferMemoryBarrier a; VkBufferMemoryBarrier b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkBufferMemoryBarrier) == 0) bad("VkBufferMemoryBarrier.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkBufferMemoryBarrier.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkBufferMemoryBarrier.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkBufferMemoryBarrier.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkBufferMemoryBarrier.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.srcAccessMask, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkBufferMemoryBarrier.src_access_mask[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.srcAccessMask, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkBufferMemoryBarrier.src_access_mask[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.dstAccessMask, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkBufferMemoryBarrier.dst_access_mask[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.dstAccessMask, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkBufferMemoryBarrier.dst_access_mask[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.srcQueueFamilyIndex, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkBufferMemoryBarrier.src_queue_family_index[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.srcQueueFamilyIndex, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkBufferMemoryBarrier.src_queue_family_index[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.dstQueueFamilyIndex, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkBufferMemoryBarrier.dst_queue_family_index[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.dstQueueFamilyIndex, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkBufferMemoryBarrier.dst_queue_family_index[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.buffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6ULL)) bad("VkBufferMemoryBarrier.buffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.buffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262ULL)) bad("VkBufferMemoryBarrier.buffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.offset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7ULL)) bad("VkBufferMemoryBarrier.offset[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.offset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263ULL)) bad("VkBufferMemoryBarrier.offset[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8ULL)) bad("VkBufferMemoryBarrier.size[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.size, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264ULL)) bad("VkBufferMemoryBarrier.size[1]"); }
  if(!g_fail) printf("OK VkBufferMemoryBarrier size=%zu\n", sizeof(VkBufferMemoryBarrier));
  return g_fail ? 1 : 0;
}

int check_VkFenceCreateInfo(const VkFenceCreateInfo *arr){
  VkFenceCreateInfo a; VkFenceCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkFenceCreateInfo) == 0) bad("VkFenceCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkFenceCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkFenceCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkFenceCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkFenceCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkFenceCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkFenceCreateInfo.flags[1]"); }
  if(!g_fail) printf("OK VkFenceCreateInfo size=%zu\n", sizeof(VkFenceCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkSemaphoreTypeCreateInfo(const VkSemaphoreTypeCreateInfo *arr){
  VkSemaphoreTypeCreateInfo a; VkSemaphoreTypeCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkSemaphoreTypeCreateInfo) == 0) bad("VkSemaphoreTypeCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkSemaphoreTypeCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkSemaphoreTypeCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkSemaphoreTypeCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkSemaphoreTypeCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.semaphoreType, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSemaphoreTypeCreateInfo.semaphore_type[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.semaphoreType, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSemaphoreTypeCreateInfo.semaphore_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.initialValue, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkSemaphoreTypeCreateInfo.initial_value[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.initialValue, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkSemaphoreTypeCreateInfo.initial_value[1]"); }
  if(!g_fail) printf("OK VkSemaphoreTypeCreateInfo size=%zu\n", sizeof(VkSemaphoreTypeCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkSemaphoreCreateInfo(const VkSemaphoreCreateInfo *arr){
  VkSemaphoreCreateInfo a; VkSemaphoreCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkSemaphoreCreateInfo) == 0) bad("VkSemaphoreCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkSemaphoreCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkSemaphoreCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkSemaphoreCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkSemaphoreCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSemaphoreCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSemaphoreCreateInfo.flags[1]"); }
  if(!g_fail) printf("OK VkSemaphoreCreateInfo size=%zu\n", sizeof(VkSemaphoreCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkSemaphoreWaitInfo(const VkSemaphoreWaitInfo *arr){
  VkSemaphoreWaitInfo a; VkSemaphoreWaitInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkSemaphoreWaitInfo) == 0) bad("VkSemaphoreWaitInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkSemaphoreWaitInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkSemaphoreWaitInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkSemaphoreWaitInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkSemaphoreWaitInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSemaphoreWaitInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSemaphoreWaitInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.semaphoreCount, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkSemaphoreWaitInfo.semaphore_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.semaphoreCount, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkSemaphoreWaitInfo.semaphore_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pSemaphores, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkSemaphoreWaitInfo.p_semaphores[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pSemaphores, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkSemaphoreWaitInfo.p_semaphores[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pValues, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkSemaphoreWaitInfo.p_values[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pValues, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkSemaphoreWaitInfo.p_values[1]"); }
  if(!g_fail) printf("OK VkSemaphoreWaitInfo size=%zu\n", sizeof(VkSemaphoreWaitInfo));
  return g_fail ? 1 : 0;
}

int check_VkSemaphoreSignalInfo(const VkSemaphoreSignalInfo *arr){
  VkSemaphoreSignalInfo a; VkSemaphoreSignalInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkSemaphoreSignalInfo) == 0) bad("VkSemaphoreSignalInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkSemaphoreSignalInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkSemaphoreSignalInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkSemaphoreSignalInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkSemaphoreSignalInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.semaphore, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkSemaphoreSignalInfo.semaphore[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.semaphore, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkSemaphoreSignalInfo.semaphore[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.value, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkSemaphoreSignalInfo.value[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.value, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkSemaphoreSignalInfo.value[1]"); }
  if(!g_fail) printf("OK VkSemaphoreSignalInfo size=%zu\n", sizeof(VkSemaphoreSignalInfo));
  return g_fail ? 1 : 0;
}

int check_VkQueryPoolCreateInfo(const VkQueryPoolCreateInfo *arr){
  VkQueryPoolCreateInfo a; VkQueryPoolCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkQueryPoolCreateInfo) == 0) bad("VkQueryPoolCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkQueryPoolCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkQueryPoolCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkQueryPoolCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkQueryPoolCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkQueryPoolCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkQueryPoolCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queryType, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkQueryPoolCreateInfo.query_type[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queryType, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkQueryPoolCreateInfo.query_type[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queryCount, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkQueryPoolCreateInfo.query_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queryCount, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkQueryPoolCreateInfo.query_count[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.pipelineStatistics, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkQueryPoolCreateInfo.pipeline_statistics[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.pipelineStatistics, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkQueryPoolCreateInfo.pipeline_statistics[1]"); }
  if(!g_fail) printf("OK VkQueryPoolCreateInfo size=%zu\n", sizeof(VkQueryPoolCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkBufferDeviceAddressInfo(const VkBufferDeviceAddressInfo *arr){
  VkBufferDeviceAddressInfo a; VkBufferDeviceAddressInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkBufferDeviceAddressInfo) == 0) bad("VkBufferDeviceAddressInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkBufferDeviceAddressInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkBufferDeviceAddressInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkBufferDeviceAddressInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkBufferDeviceAddressInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.buffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkBufferDeviceAddressInfo.buffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.buffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkBufferDeviceAddressInfo.buffer[1]"); }
  if(!g_fail) printf("OK VkBufferDeviceAddressInfo size=%zu\n", sizeof(VkBufferDeviceAddressInfo));
  return g_fail ? 1 : 0;
}

int check_VkDescriptorImageInfo(const VkDescriptorImageInfo *arr){
  VkDescriptorImageInfo a; VkDescriptorImageInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDescriptorImageInfo) == 0) bad("VkDescriptorImageInfo.sizeof");
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.sampler, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0ULL)) bad("VkDescriptorImageInfo.sampler[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.sampler, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256ULL)) bad("VkDescriptorImageInfo.sampler[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.imageView, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDescriptorImageInfo.image_view[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.imageView, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDescriptorImageInfo.image_view[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.imageLayout, sizeof(v)); if(v != (int32_t)(8194)) bad("VkDescriptorImageInfo.image_layout[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.imageLayout, sizeof(v)); if(v != (int32_t)(-8450)) bad("VkDescriptorImageInfo.image_layout[1]"); }
  if(!g_fail) printf("OK VkDescriptorImageInfo size=%zu\n", sizeof(VkDescriptorImageInfo));
  return g_fail ? 1 : 0;
}

int check_VkImageCreateInfo(const VkImageCreateInfo *arr){
  VkImageCreateInfo a; VkImageCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkImageCreateInfo) == 0) bad("VkImageCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkImageCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkImageCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkImageCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkImageCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkImageCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkImageCreateInfo.flags[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.imageType, sizeof(v)); if(v != (int32_t)(8195)) bad("VkImageCreateInfo.image_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.imageType, sizeof(v)); if(v != (int32_t)(-8451)) bad("VkImageCreateInfo.image_type[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.format, sizeof(v)); if(v != (int32_t)(8196)) bad("VkImageCreateInfo.format[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.format, sizeof(v)); if(v != (int32_t)(-8452)) bad("VkImageCreateInfo.format[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.extent.width, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkImageCreateInfo.extent_width[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.extent.width, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkImageCreateInfo.extent_width[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.extent.height, sizeof(v)); if(v != (uint32_t)(4102)) bad("VkImageCreateInfo.extent_height[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.extent.height, sizeof(v)); if(v != (uint32_t)(4358)) bad("VkImageCreateInfo.extent_height[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.extent.depth, sizeof(v)); if(v != (uint32_t)(4103)) bad("VkImageCreateInfo.extent_depth[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.extent.depth, sizeof(v)); if(v != (uint32_t)(4359)) bad("VkImageCreateInfo.extent_depth[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.mipLevels, sizeof(v)); if(v != (uint32_t)(4104)) bad("VkImageCreateInfo.mip_levels[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.mipLevels, sizeof(v)); if(v != (uint32_t)(4360)) bad("VkImageCreateInfo.mip_levels[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.arrayLayers, sizeof(v)); if(v != (uint32_t)(4105)) bad("VkImageCreateInfo.array_layers[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.arrayLayers, sizeof(v)); if(v != (uint32_t)(4361)) bad("VkImageCreateInfo.array_layers[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.samples, sizeof(v)); if(v != (uint32_t)(4106)) bad("VkImageCreateInfo.samples[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.samples, sizeof(v)); if(v != (uint32_t)(4362)) bad("VkImageCreateInfo.samples[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.tiling, sizeof(v)); if(v != (int32_t)(8203)) bad("VkImageCreateInfo.tiling[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.tiling, sizeof(v)); if(v != (int32_t)(-8459)) bad("VkImageCreateInfo.tiling[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.usage, sizeof(v)); if(v != (uint32_t)(4108)) bad("VkImageCreateInfo.usage[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.usage, sizeof(v)); if(v != (uint32_t)(4364)) bad("VkImageCreateInfo.usage[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.sharingMode, sizeof(v)); if(v != (uint32_t)(4109)) bad("VkImageCreateInfo.sharing_mode[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.sharingMode, sizeof(v)); if(v != (uint32_t)(4365)) bad("VkImageCreateInfo.sharing_mode[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.queueFamilyIndexCount, sizeof(v)); if(v != (uint32_t)(4110)) bad("VkImageCreateInfo.queue_family_index_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.queueFamilyIndexCount, sizeof(v)); if(v != (uint32_t)(4366)) bad("VkImageCreateInfo.queue_family_index_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pQueueFamilyIndices, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 15ULL)) bad("VkImageCreateInfo.p_queue_family_indices[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pQueueFamilyIndices, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 271ULL)) bad("VkImageCreateInfo.p_queue_family_indices[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.initialLayout, sizeof(v)); if(v != (int32_t)(8208)) bad("VkImageCreateInfo.initial_layout[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.initialLayout, sizeof(v)); if(v != (int32_t)(-8464)) bad("VkImageCreateInfo.initial_layout[1]"); }
  if(!g_fail) printf("OK VkImageCreateInfo size=%zu\n", sizeof(VkImageCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkImageViewCreateInfo(const VkImageViewCreateInfo *arr){
  VkImageViewCreateInfo a; VkImageViewCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkImageViewCreateInfo) == 0) bad("VkImageViewCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkImageViewCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkImageViewCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkImageViewCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkImageViewCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkImageViewCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkImageViewCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.image, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkImageViewCreateInfo.image[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.image, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkImageViewCreateInfo.image[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.viewType, sizeof(v)); if(v != (int32_t)(8196)) bad("VkImageViewCreateInfo.view_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.viewType, sizeof(v)); if(v != (int32_t)(-8452)) bad("VkImageViewCreateInfo.view_type[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.format, sizeof(v)); if(v != (int32_t)(8197)) bad("VkImageViewCreateInfo.format[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.format, sizeof(v)); if(v != (int32_t)(-8453)) bad("VkImageViewCreateInfo.format[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.components.r, sizeof(v)); if(v != (int32_t)(8198)) bad("VkImageViewCreateInfo.comp_r[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.components.r, sizeof(v)); if(v != (int32_t)(-8454)) bad("VkImageViewCreateInfo.comp_r[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.components.g, sizeof(v)); if(v != (int32_t)(8199)) bad("VkImageViewCreateInfo.comp_g[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.components.g, sizeof(v)); if(v != (int32_t)(-8455)) bad("VkImageViewCreateInfo.comp_g[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.components.b, sizeof(v)); if(v != (int32_t)(8200)) bad("VkImageViewCreateInfo.comp_b[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.components.b, sizeof(v)); if(v != (int32_t)(-8456)) bad("VkImageViewCreateInfo.comp_b[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.components.a, sizeof(v)); if(v != (int32_t)(8201)) bad("VkImageViewCreateInfo.comp_a[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.components.a, sizeof(v)); if(v != (int32_t)(-8457)) bad("VkImageViewCreateInfo.comp_a[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.subresourceRange.aspectMask, sizeof(v)); if(v != (uint32_t)(4106)) bad("VkImageViewCreateInfo.aspect_mask[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.subresourceRange.aspectMask, sizeof(v)); if(v != (uint32_t)(4362)) bad("VkImageViewCreateInfo.aspect_mask[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.subresourceRange.baseMipLevel, sizeof(v)); if(v != (uint32_t)(4107)) bad("VkImageViewCreateInfo.base_mip_level[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.subresourceRange.baseMipLevel, sizeof(v)); if(v != (uint32_t)(4363)) bad("VkImageViewCreateInfo.base_mip_level[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.subresourceRange.levelCount, sizeof(v)); if(v != (uint32_t)(4108)) bad("VkImageViewCreateInfo.level_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.subresourceRange.levelCount, sizeof(v)); if(v != (uint32_t)(4364)) bad("VkImageViewCreateInfo.level_count[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.subresourceRange.baseArrayLayer, sizeof(v)); if(v != (uint32_t)(4109)) bad("VkImageViewCreateInfo.base_array_layer[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.subresourceRange.baseArrayLayer, sizeof(v)); if(v != (uint32_t)(4365)) bad("VkImageViewCreateInfo.base_array_layer[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.subresourceRange.layerCount, sizeof(v)); if(v != (uint32_t)(4110)) bad("VkImageViewCreateInfo.layer_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.subresourceRange.layerCount, sizeof(v)); if(v != (uint32_t)(4366)) bad("VkImageViewCreateInfo.layer_count[1]"); }
  if(!g_fail) printf("OK VkImageViewCreateInfo size=%zu\n", sizeof(VkImageViewCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkBufferImageCopy(const VkBufferImageCopy *arr){
  VkBufferImageCopy a; VkBufferImageCopy b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkBufferImageCopy) == 0) bad("VkBufferImageCopy.sizeof");
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.bufferOffset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0ULL)) bad("VkBufferImageCopy.buffer_offset[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.bufferOffset, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256ULL)) bad("VkBufferImageCopy.buffer_offset[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.bufferRowLength, sizeof(v)); if(v != (uint32_t)(4097)) bad("VkBufferImageCopy.buffer_row_length[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.bufferRowLength, sizeof(v)); if(v != (uint32_t)(4353)) bad("VkBufferImageCopy.buffer_row_length[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.bufferImageHeight, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkBufferImageCopy.buffer_image_height[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.bufferImageHeight, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkBufferImageCopy.buffer_image_height[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.imageSubresource.aspectMask, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkBufferImageCopy.aspect_mask[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.imageSubresource.aspectMask, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkBufferImageCopy.aspect_mask[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.imageSubresource.mipLevel, sizeof(v)); if(v != (uint32_t)(4100)) bad("VkBufferImageCopy.mip_level[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.imageSubresource.mipLevel, sizeof(v)); if(v != (uint32_t)(4356)) bad("VkBufferImageCopy.mip_level[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.imageSubresource.baseArrayLayer, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkBufferImageCopy.base_array_layer[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.imageSubresource.baseArrayLayer, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkBufferImageCopy.base_array_layer[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.imageSubresource.layerCount, sizeof(v)); if(v != (uint32_t)(4102)) bad("VkBufferImageCopy.layer_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.imageSubresource.layerCount, sizeof(v)); if(v != (uint32_t)(4358)) bad("VkBufferImageCopy.layer_count[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.imageOffset.x, sizeof(v)); if(v != (int32_t)(8199)) bad("VkBufferImageCopy.offset_x[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.imageOffset.x, sizeof(v)); if(v != (int32_t)(-8455)) bad("VkBufferImageCopy.offset_x[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.imageOffset.y, sizeof(v)); if(v != (int32_t)(8200)) bad("VkBufferImageCopy.offset_y[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.imageOffset.y, sizeof(v)); if(v != (int32_t)(-8456)) bad("VkBufferImageCopy.offset_y[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.imageOffset.z, sizeof(v)); if(v != (int32_t)(8201)) bad("VkBufferImageCopy.offset_z[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.imageOffset.z, sizeof(v)); if(v != (int32_t)(-8457)) bad("VkBufferImageCopy.offset_z[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.imageExtent.width, sizeof(v)); if(v != (uint32_t)(4106)) bad("VkBufferImageCopy.extent_width[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.imageExtent.width, sizeof(v)); if(v != (uint32_t)(4362)) bad("VkBufferImageCopy.extent_width[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.imageExtent.height, sizeof(v)); if(v != (uint32_t)(4107)) bad("VkBufferImageCopy.extent_height[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.imageExtent.height, sizeof(v)); if(v != (uint32_t)(4363)) bad("VkBufferImageCopy.extent_height[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.imageExtent.depth, sizeof(v)); if(v != (uint32_t)(4108)) bad("VkBufferImageCopy.extent_depth[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.imageExtent.depth, sizeof(v)); if(v != (uint32_t)(4364)) bad("VkBufferImageCopy.extent_depth[1]"); }
  if(!g_fail) printf("OK VkBufferImageCopy size=%zu\n", sizeof(VkBufferImageCopy));
  return g_fail ? 1 : 0;
}

int check_VkMemoryBarrier2(const VkMemoryBarrier2 *arr){
  VkMemoryBarrier2 a; VkMemoryBarrier2 b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkMemoryBarrier2) == 0) bad("VkMemoryBarrier2.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkMemoryBarrier2.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkMemoryBarrier2.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkMemoryBarrier2.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkMemoryBarrier2.p_next[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.srcStageMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkMemoryBarrier2.src_stage_mask[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.srcStageMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkMemoryBarrier2.src_stage_mask[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.srcAccessMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkMemoryBarrier2.src_access_mask[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.srcAccessMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkMemoryBarrier2.src_access_mask[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.dstStageMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkMemoryBarrier2.dst_stage_mask[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.dstStageMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkMemoryBarrier2.dst_stage_mask[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.dstAccessMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkMemoryBarrier2.dst_access_mask[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.dstAccessMask, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkMemoryBarrier2.dst_access_mask[1]"); }
  if(!g_fail) printf("OK VkMemoryBarrier2 size=%zu\n", sizeof(VkMemoryBarrier2));
  return g_fail ? 1 : 0;
}

int check_VkDependencyInfo(const VkDependencyInfo *arr){
  VkDependencyInfo a; VkDependencyInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDependencyInfo) == 0) bad("VkDependencyInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkDependencyInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkDependencyInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDependencyInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDependencyInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.dependencyFlags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDependencyInfo.dependency_flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.dependencyFlags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDependencyInfo.dependency_flags[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.memoryBarrierCount, sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDependencyInfo.memory_barrier_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.memoryBarrierCount, sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDependencyInfo.memory_barrier_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pMemoryBarriers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkDependencyInfo.p_memory_barriers[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pMemoryBarriers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkDependencyInfo.p_memory_barriers[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.bufferMemoryBarrierCount, sizeof(v)); if(v != (uint32_t)(4101)) bad("VkDependencyInfo.buffer_memory_barrier_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.bufferMemoryBarrierCount, sizeof(v)); if(v != (uint32_t)(4357)) bad("VkDependencyInfo.buffer_memory_barrier_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pBufferMemoryBarriers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6ULL)) bad("VkDependencyInfo.p_buffer_memory_barriers[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pBufferMemoryBarriers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262ULL)) bad("VkDependencyInfo.p_buffer_memory_barriers[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.imageMemoryBarrierCount, sizeof(v)); if(v != (uint32_t)(4103)) bad("VkDependencyInfo.image_memory_barrier_count[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.imageMemoryBarrierCount, sizeof(v)); if(v != (uint32_t)(4359)) bad("VkDependencyInfo.image_memory_barrier_count[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pImageMemoryBarriers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8ULL)) bad("VkDependencyInfo.p_image_memory_barriers[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pImageMemoryBarriers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264ULL)) bad("VkDependencyInfo.p_image_memory_barriers[1]"); }
  if(!g_fail) printf("OK VkDependencyInfo size=%zu\n", sizeof(VkDependencyInfo));
  return g_fail ? 1 : 0;
}

int check_VkSamplerCreateInfo(const VkSamplerCreateInfo *arr){
  VkSamplerCreateInfo a; VkSamplerCreateInfo b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkSamplerCreateInfo) == 0) bad("VkSamplerCreateInfo.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkSamplerCreateInfo.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkSamplerCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkSamplerCreateInfo.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkSamplerCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.flags, sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSamplerCreateInfo.flags[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.flags, sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSamplerCreateInfo.flags[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.magFilter, sizeof(v)); if(v != (int32_t)(8195)) bad("VkSamplerCreateInfo.mag_filter[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.magFilter, sizeof(v)); if(v != (int32_t)(-8451)) bad("VkSamplerCreateInfo.mag_filter[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.minFilter, sizeof(v)); if(v != (int32_t)(8196)) bad("VkSamplerCreateInfo.min_filter[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.minFilter, sizeof(v)); if(v != (int32_t)(-8452)) bad("VkSamplerCreateInfo.min_filter[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.mipmapMode, sizeof(v)); if(v != (int32_t)(8197)) bad("VkSamplerCreateInfo.mipmap_mode[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.mipmapMode, sizeof(v)); if(v != (int32_t)(-8453)) bad("VkSamplerCreateInfo.mipmap_mode[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.addressModeU, sizeof(v)); if(v != (int32_t)(8198)) bad("VkSamplerCreateInfo.address_mode_u[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.addressModeU, sizeof(v)); if(v != (int32_t)(-8454)) bad("VkSamplerCreateInfo.address_mode_u[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.addressModeV, sizeof(v)); if(v != (int32_t)(8199)) bad("VkSamplerCreateInfo.address_mode_v[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.addressModeV, sizeof(v)); if(v != (int32_t)(-8455)) bad("VkSamplerCreateInfo.address_mode_v[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.addressModeW, sizeof(v)); if(v != (int32_t)(8200)) bad("VkSamplerCreateInfo.address_mode_w[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.addressModeW, sizeof(v)); if(v != (int32_t)(-8456)) bad("VkSamplerCreateInfo.address_mode_w[1]"); }
  { float v; memcpy(&v, (const uint8_t*)&a.mipLodBias, sizeof(v)); if(!(v > 9.99f && v < 10.01f)) bad("VkSamplerCreateInfo.mip_lod_bias[0]"); }
  { float v; memcpy(&v, (const uint8_t*)&b.mipLodBias, sizeof(v)); if(!(v > 10.99f && v < 11.01f)) bad("VkSamplerCreateInfo.mip_lod_bias[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.anisotropyEnable, sizeof(v)); if(v != (uint32_t)(4106)) bad("VkSamplerCreateInfo.anisotropy_enable[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.anisotropyEnable, sizeof(v)); if(v != (uint32_t)(4362)) bad("VkSamplerCreateInfo.anisotropy_enable[1]"); }
  { float v; memcpy(&v, (const uint8_t*)&a.maxAnisotropy, sizeof(v)); if(!(v > 11.99f && v < 12.01f)) bad("VkSamplerCreateInfo.max_anisotropy[0]"); }
  { float v; memcpy(&v, (const uint8_t*)&b.maxAnisotropy, sizeof(v)); if(!(v > 12.99f && v < 13.01f)) bad("VkSamplerCreateInfo.max_anisotropy[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.compareEnable, sizeof(v)); if(v != (uint32_t)(4108)) bad("VkSamplerCreateInfo.compare_enable[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.compareEnable, sizeof(v)); if(v != (uint32_t)(4364)) bad("VkSamplerCreateInfo.compare_enable[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.compareOp, sizeof(v)); if(v != (int32_t)(8205)) bad("VkSamplerCreateInfo.compare_op[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.compareOp, sizeof(v)); if(v != (int32_t)(-8461)) bad("VkSamplerCreateInfo.compare_op[1]"); }
  { float v; memcpy(&v, (const uint8_t*)&a.minLod, sizeof(v)); if(!(v > 14.99f && v < 15.01f)) bad("VkSamplerCreateInfo.min_lod[0]"); }
  { float v; memcpy(&v, (const uint8_t*)&b.minLod, sizeof(v)); if(!(v > 15.99f && v < 16.01f)) bad("VkSamplerCreateInfo.min_lod[1]"); }
  { float v; memcpy(&v, (const uint8_t*)&a.maxLod, sizeof(v)); if(!(v > 15.99f && v < 16.01f)) bad("VkSamplerCreateInfo.max_lod[0]"); }
  { float v; memcpy(&v, (const uint8_t*)&b.maxLod, sizeof(v)); if(!(v > 16.99f && v < 17.01f)) bad("VkSamplerCreateInfo.max_lod[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.borderColor, sizeof(v)); if(v != (int32_t)(8208)) bad("VkSamplerCreateInfo.border_color[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.borderColor, sizeof(v)); if(v != (int32_t)(-8464)) bad("VkSamplerCreateInfo.border_color[1]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&a.unnormalizedCoordinates, sizeof(v)); if(v != (uint32_t)(4113)) bad("VkSamplerCreateInfo.unnormalized_coordinates[0]"); }
  { uint32_t v; memcpy(&v, (const uint8_t*)&b.unnormalizedCoordinates, sizeof(v)); if(v != (uint32_t)(4369)) bad("VkSamplerCreateInfo.unnormalized_coordinates[1]"); }
  if(!g_fail) printf("OK VkSamplerCreateInfo size=%zu\n", sizeof(VkSamplerCreateInfo));
  return g_fail ? 1 : 0;
}

int check_VkDebugUtilsObjectNameInfoEXT(const VkDebugUtilsObjectNameInfoEXT *arr){
  VkDebugUtilsObjectNameInfoEXT a; VkDebugUtilsObjectNameInfoEXT b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDebugUtilsObjectNameInfoEXT) == 0) bad("VkDebugUtilsObjectNameInfoEXT.sizeof");
  { int32_t v; memcpy(&v, (const uint8_t*)&a.sType, sizeof(v)); if(v != (int32_t)(8192)) bad("VkDebugUtilsObjectNameInfoEXT.s_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.sType, sizeof(v)); if(v != (int32_t)(-8448)) bad("VkDebugUtilsObjectNameInfoEXT.s_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDebugUtilsObjectNameInfoEXT.p_next[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pNext, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDebugUtilsObjectNameInfoEXT.p_next[1]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&a.objectType, sizeof(v)); if(v != (int32_t)(8194)) bad("VkDebugUtilsObjectNameInfoEXT.object_type[0]"); }
  { int32_t v; memcpy(&v, (const uint8_t*)&b.objectType, sizeof(v)); if(v != (int32_t)(-8450)) bad("VkDebugUtilsObjectNameInfoEXT.object_type[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.objectHandle, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkDebugUtilsObjectNameInfoEXT.object_handle[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.objectHandle, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkDebugUtilsObjectNameInfoEXT.object_handle[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.pObjectName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkDebugUtilsObjectNameInfoEXT.p_object_name[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.pObjectName, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkDebugUtilsObjectNameInfoEXT.p_object_name[1]"); }
  if(!g_fail) printf("OK VkDebugUtilsObjectNameInfoEXT size=%zu\n", sizeof(VkDebugUtilsObjectNameInfoEXT));
  return g_fail ? 1 : 0;
}

int check_VkDispatch(const VkDispatch *arr){
  VkDispatch a; VkDispatch b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));
  if(sizeof(VkDispatch) == 0) bad("VkDispatch.sizeof");
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetInstanceProcAddr, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0ULL)) bad("VkDispatch.vkGetInstanceProcAddr[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetInstanceProcAddr, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256ULL)) bad("VkDispatch.vkGetInstanceProcAddr[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetDeviceProcAddr, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1ULL)) bad("VkDispatch.vkGetDeviceProcAddr[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetDeviceProcAddr, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257ULL)) bad("VkDispatch.vkGetDeviceProcAddr[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkEnumerateInstanceVersion, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2ULL)) bad("VkDispatch.vkEnumerateInstanceVersion[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkEnumerateInstanceVersion, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258ULL)) bad("VkDispatch.vkEnumerateInstanceVersion[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkEnumerateInstanceLayerProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3ULL)) bad("VkDispatch.vkEnumerateInstanceLayerProperties[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkEnumerateInstanceLayerProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259ULL)) bad("VkDispatch.vkEnumerateInstanceLayerProperties[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkEnumerateInstanceExtensionProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4ULL)) bad("VkDispatch.vkEnumerateInstanceExtensionProperties[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkEnumerateInstanceExtensionProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260ULL)) bad("VkDispatch.vkEnumerateInstanceExtensionProperties[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateInstance, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5ULL)) bad("VkDispatch.vkCreateInstance[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateInstance, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261ULL)) bad("VkDispatch.vkCreateInstance[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyInstance, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6ULL)) bad("VkDispatch.vkDestroyInstance[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyInstance, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262ULL)) bad("VkDispatch.vkDestroyInstance[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkEnumeratePhysicalDevices, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7ULL)) bad("VkDispatch.vkEnumeratePhysicalDevices[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkEnumeratePhysicalDevices, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263ULL)) bad("VkDispatch.vkEnumeratePhysicalDevices[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetPhysicalDeviceProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8ULL)) bad("VkDispatch.vkGetPhysicalDeviceProperties[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetPhysicalDeviceProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264ULL)) bad("VkDispatch.vkGetPhysicalDeviceProperties[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetPhysicalDeviceProperties2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 9ULL)) bad("VkDispatch.vkGetPhysicalDeviceProperties2[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetPhysicalDeviceProperties2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 265ULL)) bad("VkDispatch.vkGetPhysicalDeviceProperties2[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetPhysicalDeviceFeatures2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 10ULL)) bad("VkDispatch.vkGetPhysicalDeviceFeatures2[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetPhysicalDeviceFeatures2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 266ULL)) bad("VkDispatch.vkGetPhysicalDeviceFeatures2[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkEnumerateDeviceExtensionProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 11ULL)) bad("VkDispatch.vkEnumerateDeviceExtensionProperties[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkEnumerateDeviceExtensionProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 267ULL)) bad("VkDispatch.vkEnumerateDeviceExtensionProperties[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetPhysicalDeviceQueueFamilyProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 12ULL)) bad("VkDispatch.vkGetPhysicalDeviceQueueFamilyProperties[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetPhysicalDeviceQueueFamilyProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 268ULL)) bad("VkDispatch.vkGetPhysicalDeviceQueueFamilyProperties[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetPhysicalDeviceMemoryProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 13ULL)) bad("VkDispatch.vkGetPhysicalDeviceMemoryProperties[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetPhysicalDeviceMemoryProperties, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 269ULL)) bad("VkDispatch.vkGetPhysicalDeviceMemoryProperties[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetPhysicalDeviceMemoryProperties2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 14ULL)) bad("VkDispatch.vkGetPhysicalDeviceMemoryProperties2[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetPhysicalDeviceMemoryProperties2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 270ULL)) bad("VkDispatch.vkGetPhysicalDeviceMemoryProperties2[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateDevice, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 15ULL)) bad("VkDispatch.vkCreateDevice[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateDevice, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 271ULL)) bad("VkDispatch.vkCreateDevice[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyDevice, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 16ULL)) bad("VkDispatch.vkDestroyDevice[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyDevice, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 272ULL)) bad("VkDispatch.vkDestroyDevice[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetDeviceQueue, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 17ULL)) bad("VkDispatch.vkGetDeviceQueue[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetDeviceQueue, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 273ULL)) bad("VkDispatch.vkGetDeviceQueue[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 18ULL)) bad("VkDispatch.vkCreateBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 274ULL)) bad("VkDispatch.vkCreateBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 19ULL)) bad("VkDispatch.vkDestroyBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 275ULL)) bad("VkDispatch.vkDestroyBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetBufferMemoryRequirements, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 20ULL)) bad("VkDispatch.vkGetBufferMemoryRequirements[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetBufferMemoryRequirements, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 276ULL)) bad("VkDispatch.vkGetBufferMemoryRequirements[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetBufferMemoryRequirements2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 21ULL)) bad("VkDispatch.vkGetBufferMemoryRequirements2[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetBufferMemoryRequirements2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 277ULL)) bad("VkDispatch.vkGetBufferMemoryRequirements2[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetBufferDeviceAddress, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 22ULL)) bad("VkDispatch.vkGetBufferDeviceAddress[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetBufferDeviceAddress, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 278ULL)) bad("VkDispatch.vkGetBufferDeviceAddress[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkAllocateMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 23ULL)) bad("VkDispatch.vkAllocateMemory[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkAllocateMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 279ULL)) bad("VkDispatch.vkAllocateMemory[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkFreeMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 24ULL)) bad("VkDispatch.vkFreeMemory[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkFreeMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 280ULL)) bad("VkDispatch.vkFreeMemory[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkBindBufferMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 25ULL)) bad("VkDispatch.vkBindBufferMemory[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkBindBufferMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 281ULL)) bad("VkDispatch.vkBindBufferMemory[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkMapMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 26ULL)) bad("VkDispatch.vkMapMemory[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkMapMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 282ULL)) bad("VkDispatch.vkMapMemory[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkUnmapMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 27ULL)) bad("VkDispatch.vkUnmapMemory[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkUnmapMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 283ULL)) bad("VkDispatch.vkUnmapMemory[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkFlushMappedMemoryRanges, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 28ULL)) bad("VkDispatch.vkFlushMappedMemoryRanges[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkFlushMappedMemoryRanges, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 284ULL)) bad("VkDispatch.vkFlushMappedMemoryRanges[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkInvalidateMappedMemoryRanges, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 29ULL)) bad("VkDispatch.vkInvalidateMappedMemoryRanges[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkInvalidateMappedMemoryRanges, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 285ULL)) bad("VkDispatch.vkInvalidateMappedMemoryRanges[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateShaderModule, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 30ULL)) bad("VkDispatch.vkCreateShaderModule[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateShaderModule, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 286ULL)) bad("VkDispatch.vkCreateShaderModule[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyShaderModule, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 31ULL)) bad("VkDispatch.vkDestroyShaderModule[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyShaderModule, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 287ULL)) bad("VkDispatch.vkDestroyShaderModule[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreatePipelineCache, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 32ULL)) bad("VkDispatch.vkCreatePipelineCache[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreatePipelineCache, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 288ULL)) bad("VkDispatch.vkCreatePipelineCache[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyPipelineCache, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 33ULL)) bad("VkDispatch.vkDestroyPipelineCache[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyPipelineCache, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 289ULL)) bad("VkDispatch.vkDestroyPipelineCache[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetPipelineCacheData, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 34ULL)) bad("VkDispatch.vkGetPipelineCacheData[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetPipelineCacheData, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 290ULL)) bad("VkDispatch.vkGetPipelineCacheData[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkMergePipelineCaches, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 35ULL)) bad("VkDispatch.vkMergePipelineCaches[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkMergePipelineCaches, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 291ULL)) bad("VkDispatch.vkMergePipelineCaches[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateDescriptorSetLayout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 36ULL)) bad("VkDispatch.vkCreateDescriptorSetLayout[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateDescriptorSetLayout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 292ULL)) bad("VkDispatch.vkCreateDescriptorSetLayout[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyDescriptorSetLayout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 37ULL)) bad("VkDispatch.vkDestroyDescriptorSetLayout[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyDescriptorSetLayout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 293ULL)) bad("VkDispatch.vkDestroyDescriptorSetLayout[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreatePipelineLayout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 38ULL)) bad("VkDispatch.vkCreatePipelineLayout[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreatePipelineLayout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 294ULL)) bad("VkDispatch.vkCreatePipelineLayout[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyPipelineLayout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 39ULL)) bad("VkDispatch.vkDestroyPipelineLayout[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyPipelineLayout, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 295ULL)) bad("VkDispatch.vkDestroyPipelineLayout[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateComputePipelines, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 40ULL)) bad("VkDispatch.vkCreateComputePipelines[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateComputePipelines, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 296ULL)) bad("VkDispatch.vkCreateComputePipelines[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyPipeline, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 41ULL)) bad("VkDispatch.vkDestroyPipeline[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyPipeline, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 297ULL)) bad("VkDispatch.vkDestroyPipeline[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateDescriptorPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 42ULL)) bad("VkDispatch.vkCreateDescriptorPool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateDescriptorPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 298ULL)) bad("VkDispatch.vkCreateDescriptorPool[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyDescriptorPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 43ULL)) bad("VkDispatch.vkDestroyDescriptorPool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyDescriptorPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 299ULL)) bad("VkDispatch.vkDestroyDescriptorPool[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkResetDescriptorPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 44ULL)) bad("VkDispatch.vkResetDescriptorPool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkResetDescriptorPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 300ULL)) bad("VkDispatch.vkResetDescriptorPool[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkAllocateDescriptorSets, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 45ULL)) bad("VkDispatch.vkAllocateDescriptorSets[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkAllocateDescriptorSets, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 301ULL)) bad("VkDispatch.vkAllocateDescriptorSets[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkUpdateDescriptorSets, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 46ULL)) bad("VkDispatch.vkUpdateDescriptorSets[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkUpdateDescriptorSets, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 302ULL)) bad("VkDispatch.vkUpdateDescriptorSets[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateImage, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 47ULL)) bad("VkDispatch.vkCreateImage[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateImage, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 303ULL)) bad("VkDispatch.vkCreateImage[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyImage, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 48ULL)) bad("VkDispatch.vkDestroyImage[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyImage, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 304ULL)) bad("VkDispatch.vkDestroyImage[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetImageMemoryRequirements, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 49ULL)) bad("VkDispatch.vkGetImageMemoryRequirements[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetImageMemoryRequirements, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 305ULL)) bad("VkDispatch.vkGetImageMemoryRequirements[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetImageMemoryRequirements2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 50ULL)) bad("VkDispatch.vkGetImageMemoryRequirements2[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetImageMemoryRequirements2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 306ULL)) bad("VkDispatch.vkGetImageMemoryRequirements2[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkBindImageMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 51ULL)) bad("VkDispatch.vkBindImageMemory[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkBindImageMemory, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 307ULL)) bad("VkDispatch.vkBindImageMemory[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateImageView, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 52ULL)) bad("VkDispatch.vkCreateImageView[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateImageView, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 308ULL)) bad("VkDispatch.vkCreateImageView[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyImageView, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 53ULL)) bad("VkDispatch.vkDestroyImageView[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyImageView, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 309ULL)) bad("VkDispatch.vkDestroyImageView[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateSampler, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 54ULL)) bad("VkDispatch.vkCreateSampler[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateSampler, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 310ULL)) bad("VkDispatch.vkCreateSampler[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroySampler, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 55ULL)) bad("VkDispatch.vkDestroySampler[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroySampler, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 311ULL)) bad("VkDispatch.vkDestroySampler[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdCopyBufferToImage, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 56ULL)) bad("VkDispatch.vkCmdCopyBufferToImage[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdCopyBufferToImage, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 312ULL)) bad("VkDispatch.vkCmdCopyBufferToImage[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdCopyImageToBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 57ULL)) bad("VkDispatch.vkCmdCopyImageToBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdCopyImageToBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 313ULL)) bad("VkDispatch.vkCmdCopyImageToBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateCommandPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 58ULL)) bad("VkDispatch.vkCreateCommandPool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateCommandPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 314ULL)) bad("VkDispatch.vkCreateCommandPool[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyCommandPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 59ULL)) bad("VkDispatch.vkDestroyCommandPool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyCommandPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 315ULL)) bad("VkDispatch.vkDestroyCommandPool[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkAllocateCommandBuffers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 60ULL)) bad("VkDispatch.vkAllocateCommandBuffers[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkAllocateCommandBuffers, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 316ULL)) bad("VkDispatch.vkAllocateCommandBuffers[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkResetCommandBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 61ULL)) bad("VkDispatch.vkResetCommandBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkResetCommandBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 317ULL)) bad("VkDispatch.vkResetCommandBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkBeginCommandBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 62ULL)) bad("VkDispatch.vkBeginCommandBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkBeginCommandBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 318ULL)) bad("VkDispatch.vkBeginCommandBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkEndCommandBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 63ULL)) bad("VkDispatch.vkEndCommandBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkEndCommandBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 319ULL)) bad("VkDispatch.vkEndCommandBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdBindPipeline, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 64ULL)) bad("VkDispatch.vkCmdBindPipeline[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdBindPipeline, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 320ULL)) bad("VkDispatch.vkCmdBindPipeline[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdBindDescriptorSets, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 65ULL)) bad("VkDispatch.vkCmdBindDescriptorSets[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdBindDescriptorSets, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 321ULL)) bad("VkDispatch.vkCmdBindDescriptorSets[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdPushConstants, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 66ULL)) bad("VkDispatch.vkCmdPushConstants[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdPushConstants, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 322ULL)) bad("VkDispatch.vkCmdPushConstants[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdDispatch, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 67ULL)) bad("VkDispatch.vkCmdDispatch[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdDispatch, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 323ULL)) bad("VkDispatch.vkCmdDispatch[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdDispatchIndirect, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 68ULL)) bad("VkDispatch.vkCmdDispatchIndirect[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdDispatchIndirect, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 324ULL)) bad("VkDispatch.vkCmdDispatchIndirect[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdFillBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 69ULL)) bad("VkDispatch.vkCmdFillBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdFillBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 325ULL)) bad("VkDispatch.vkCmdFillBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdUpdateBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 70ULL)) bad("VkDispatch.vkCmdUpdateBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdUpdateBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 326ULL)) bad("VkDispatch.vkCmdUpdateBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdCopyBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 71ULL)) bad("VkDispatch.vkCmdCopyBuffer[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdCopyBuffer, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 327ULL)) bad("VkDispatch.vkCmdCopyBuffer[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdPipelineBarrier, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 72ULL)) bad("VkDispatch.vkCmdPipelineBarrier[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdPipelineBarrier, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 328ULL)) bad("VkDispatch.vkCmdPipelineBarrier[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdPipelineBarrier2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 73ULL)) bad("VkDispatch.vkCmdPipelineBarrier2[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdPipelineBarrier2, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 329ULL)) bad("VkDispatch.vkCmdPipelineBarrier2[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateQueryPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 74ULL)) bad("VkDispatch.vkCreateQueryPool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateQueryPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 330ULL)) bad("VkDispatch.vkCreateQueryPool[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyQueryPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 75ULL)) bad("VkDispatch.vkDestroyQueryPool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyQueryPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 331ULL)) bad("VkDispatch.vkDestroyQueryPool[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdResetQueryPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 76ULL)) bad("VkDispatch.vkCmdResetQueryPool[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdResetQueryPool, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 332ULL)) bad("VkDispatch.vkCmdResetQueryPool[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCmdWriteTimestamp, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 77ULL)) bad("VkDispatch.vkCmdWriteTimestamp[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCmdWriteTimestamp, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 333ULL)) bad("VkDispatch.vkCmdWriteTimestamp[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetQueryPoolResults, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 78ULL)) bad("VkDispatch.vkGetQueryPoolResults[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetQueryPoolResults, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 334ULL)) bad("VkDispatch.vkGetQueryPoolResults[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateFence, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 79ULL)) bad("VkDispatch.vkCreateFence[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateFence, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 335ULL)) bad("VkDispatch.vkCreateFence[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroyFence, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 80ULL)) bad("VkDispatch.vkDestroyFence[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroyFence, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 336ULL)) bad("VkDispatch.vkDestroyFence[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetFenceStatus, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 81ULL)) bad("VkDispatch.vkGetFenceStatus[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetFenceStatus, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 337ULL)) bad("VkDispatch.vkGetFenceStatus[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkWaitForFences, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 82ULL)) bad("VkDispatch.vkWaitForFences[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkWaitForFences, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 338ULL)) bad("VkDispatch.vkWaitForFences[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkResetFences, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 83ULL)) bad("VkDispatch.vkResetFences[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkResetFences, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 339ULL)) bad("VkDispatch.vkResetFences[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkCreateSemaphore, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 84ULL)) bad("VkDispatch.vkCreateSemaphore[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkCreateSemaphore, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 340ULL)) bad("VkDispatch.vkCreateSemaphore[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDestroySemaphore, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 85ULL)) bad("VkDispatch.vkDestroySemaphore[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDestroySemaphore, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 341ULL)) bad("VkDispatch.vkDestroySemaphore[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkGetSemaphoreCounterValue, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 86ULL)) bad("VkDispatch.vkGetSemaphoreCounterValue[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkGetSemaphoreCounterValue, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 342ULL)) bad("VkDispatch.vkGetSemaphoreCounterValue[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkWaitSemaphores, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 87ULL)) bad("VkDispatch.vkWaitSemaphores[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkWaitSemaphores, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 343ULL)) bad("VkDispatch.vkWaitSemaphores[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkSignalSemaphore, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 88ULL)) bad("VkDispatch.vkSignalSemaphore[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkSignalSemaphore, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 344ULL)) bad("VkDispatch.vkSignalSemaphore[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkQueueSubmit, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 89ULL)) bad("VkDispatch.vkQueueSubmit[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkQueueSubmit, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 345ULL)) bad("VkDispatch.vkQueueSubmit[1]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&a.vkDeviceWaitIdle, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 90ULL)) bad("VkDispatch.vkDeviceWaitIdle[0]"); }
  { uint64_t v; memcpy(&v, (const uint8_t*)&b.vkDeviceWaitIdle, sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 346ULL)) bad("VkDispatch.vkDeviceWaitIdle[1]"); }
  if(!g_fail) printf("OK VkDispatch size=%zu\n", sizeof(VkDispatch));
  return g_fail ? 1 : 0;
}

int sentinel_dummy(void){ return 0; }
