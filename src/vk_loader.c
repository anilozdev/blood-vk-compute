#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <vulkan/vulkan.h>

#if defined(_WIN32)
#include <windows.h>
static HMODULE g_vk_lib = NULL;
static void *bv_dlsym(const char *name){ return (void*)GetProcAddress(g_vk_lib, name); }
static int bv_dlopen_path(const char *path){ g_vk_lib = LoadLibraryA(path); return g_vk_lib != NULL; }
static void bv_dlclose_lib(void){ if(g_vk_lib){ FreeLibrary(g_vk_lib); g_vk_lib=NULL; } }
#else
#include <dlfcn.h>
static void *g_vk_lib = NULL;
static void *bv_dlsym(const char *name){ return dlsym(g_vk_lib, name); }
static int bv_dlopen_path(const char *path){ g_vk_lib = dlopen(path, RTLD_NOW | RTLD_LOCAL); return g_vk_lib != NULL; }
static void bv_dlclose_lib(void){ if(g_vk_lib){ dlclose(g_vk_lib); g_vk_lib=NULL; } }
#endif

static char g_missing_symbol[256];
static int32_t g_load_status = 0; /* 0=not loaded, 1=loaded, -1000=loader missing, -1001=symbol missing */
static char g_load_path[1024];

const char *bv_vk_last_missing_symbol(void){ return g_missing_symbol; }
int32_t bv_vk_load_status(void){ return g_load_status; }


static PFN_vkAllocateCommandBuffers pfn_vkAllocateCommandBuffers = NULL;
static PFN_vkAllocateDescriptorSets pfn_vkAllocateDescriptorSets = NULL;
static PFN_vkAllocateMemory pfn_vkAllocateMemory = NULL;
static PFN_vkBeginCommandBuffer pfn_vkBeginCommandBuffer = NULL;
static PFN_vkBindBufferMemory pfn_vkBindBufferMemory = NULL;
static PFN_vkBindImageMemory pfn_vkBindImageMemory = NULL;
static PFN_vkCmdBindDescriptorSets pfn_vkCmdBindDescriptorSets = NULL;
static PFN_vkCmdBindPipeline pfn_vkCmdBindPipeline = NULL;
static PFN_vkCmdCopyBuffer pfn_vkCmdCopyBuffer = NULL;
static PFN_vkCmdCopyBufferToImage pfn_vkCmdCopyBufferToImage = NULL;
static PFN_vkCmdCopyImageToBuffer pfn_vkCmdCopyImageToBuffer = NULL;
static PFN_vkCmdDispatch pfn_vkCmdDispatch = NULL;
static PFN_vkCmdDispatchIndirect pfn_vkCmdDispatchIndirect = NULL;
static PFN_vkCmdFillBuffer pfn_vkCmdFillBuffer = NULL;
static PFN_vkCmdPipelineBarrier pfn_vkCmdPipelineBarrier = NULL;
static PFN_vkCmdPipelineBarrier2 pfn_vkCmdPipelineBarrier2 = NULL;
static PFN_vkCmdPushConstants pfn_vkCmdPushConstants = NULL;
static PFN_vkCmdResetQueryPool pfn_vkCmdResetQueryPool = NULL;
static PFN_vkCmdUpdateBuffer pfn_vkCmdUpdateBuffer = NULL;
static PFN_vkCmdWriteTimestamp pfn_vkCmdWriteTimestamp = NULL;
static PFN_vkCreateBuffer pfn_vkCreateBuffer = NULL;
static PFN_vkCreateCommandPool pfn_vkCreateCommandPool = NULL;
static PFN_vkCreateComputePipelines pfn_vkCreateComputePipelines = NULL;
static PFN_vkCreateDescriptorPool pfn_vkCreateDescriptorPool = NULL;
static PFN_vkCreateDescriptorSetLayout pfn_vkCreateDescriptorSetLayout = NULL;
static PFN_vkCreateDevice pfn_vkCreateDevice = NULL;
static PFN_vkCreateFence pfn_vkCreateFence = NULL;
static PFN_vkCreateImage pfn_vkCreateImage = NULL;
static PFN_vkCreateImageView pfn_vkCreateImageView = NULL;
static PFN_vkCreateInstance pfn_vkCreateInstance = NULL;
static PFN_vkCreatePipelineCache pfn_vkCreatePipelineCache = NULL;
static PFN_vkCreatePipelineLayout pfn_vkCreatePipelineLayout = NULL;
static PFN_vkCreateQueryPool pfn_vkCreateQueryPool = NULL;
static PFN_vkCreateSampler pfn_vkCreateSampler = NULL;
static PFN_vkCreateSemaphore pfn_vkCreateSemaphore = NULL;
static PFN_vkCreateShaderModule pfn_vkCreateShaderModule = NULL;
static PFN_vkDestroyBuffer pfn_vkDestroyBuffer = NULL;
static PFN_vkDestroyCommandPool pfn_vkDestroyCommandPool = NULL;
static PFN_vkDestroyDescriptorPool pfn_vkDestroyDescriptorPool = NULL;
static PFN_vkDestroyDescriptorSetLayout pfn_vkDestroyDescriptorSetLayout = NULL;
static PFN_vkDestroyDevice pfn_vkDestroyDevice = NULL;
static PFN_vkDestroyFence pfn_vkDestroyFence = NULL;
static PFN_vkDestroyImage pfn_vkDestroyImage = NULL;
static PFN_vkDestroyImageView pfn_vkDestroyImageView = NULL;
static PFN_vkDestroyInstance pfn_vkDestroyInstance = NULL;
static PFN_vkDestroyPipeline pfn_vkDestroyPipeline = NULL;
static PFN_vkDestroyPipelineCache pfn_vkDestroyPipelineCache = NULL;
static PFN_vkDestroyPipelineLayout pfn_vkDestroyPipelineLayout = NULL;
static PFN_vkDestroyQueryPool pfn_vkDestroyQueryPool = NULL;
static PFN_vkDestroySampler pfn_vkDestroySampler = NULL;
static PFN_vkDestroySemaphore pfn_vkDestroySemaphore = NULL;
static PFN_vkDestroyShaderModule pfn_vkDestroyShaderModule = NULL;
static PFN_vkDeviceWaitIdle pfn_vkDeviceWaitIdle = NULL;
static PFN_vkEndCommandBuffer pfn_vkEndCommandBuffer = NULL;
static PFN_vkEnumerateDeviceExtensionProperties pfn_vkEnumerateDeviceExtensionProperties = NULL;
static PFN_vkEnumerateInstanceExtensionProperties pfn_vkEnumerateInstanceExtensionProperties = NULL;
static PFN_vkEnumerateInstanceLayerProperties pfn_vkEnumerateInstanceLayerProperties = NULL;
static PFN_vkEnumerateInstanceVersion pfn_vkEnumerateInstanceVersion = NULL;
static PFN_vkEnumeratePhysicalDevices pfn_vkEnumeratePhysicalDevices = NULL;
static PFN_vkFlushMappedMemoryRanges pfn_vkFlushMappedMemoryRanges = NULL;
static PFN_vkFreeMemory pfn_vkFreeMemory = NULL;
static PFN_vkGetBufferDeviceAddress pfn_vkGetBufferDeviceAddress = NULL;
static PFN_vkGetBufferMemoryRequirements pfn_vkGetBufferMemoryRequirements = NULL;
static PFN_vkGetBufferMemoryRequirements2 pfn_vkGetBufferMemoryRequirements2 = NULL;
static PFN_vkGetDeviceProcAddr pfn_vkGetDeviceProcAddr = NULL;
static PFN_vkGetDeviceQueue pfn_vkGetDeviceQueue = NULL;
static PFN_vkGetFenceStatus pfn_vkGetFenceStatus = NULL;
static PFN_vkGetImageMemoryRequirements pfn_vkGetImageMemoryRequirements = NULL;
static PFN_vkGetImageMemoryRequirements2 pfn_vkGetImageMemoryRequirements2 = NULL;
static PFN_vkGetInstanceProcAddr pfn_vkGetInstanceProcAddr = NULL;
static PFN_vkGetPhysicalDeviceFeatures2 pfn_vkGetPhysicalDeviceFeatures2 = NULL;
static PFN_vkGetPhysicalDeviceMemoryProperties pfn_vkGetPhysicalDeviceMemoryProperties = NULL;
static PFN_vkGetPhysicalDeviceMemoryProperties2 pfn_vkGetPhysicalDeviceMemoryProperties2 = NULL;
static PFN_vkGetPhysicalDeviceProperties pfn_vkGetPhysicalDeviceProperties = NULL;
static PFN_vkGetPhysicalDeviceProperties2 pfn_vkGetPhysicalDeviceProperties2 = NULL;
static PFN_vkGetPhysicalDeviceQueueFamilyProperties pfn_vkGetPhysicalDeviceQueueFamilyProperties = NULL;
static PFN_vkGetPipelineCacheData pfn_vkGetPipelineCacheData = NULL;
static PFN_vkGetQueryPoolResults pfn_vkGetQueryPoolResults = NULL;
static PFN_vkGetSemaphoreCounterValue pfn_vkGetSemaphoreCounterValue = NULL;
static PFN_vkInvalidateMappedMemoryRanges pfn_vkInvalidateMappedMemoryRanges = NULL;
static PFN_vkMapMemory pfn_vkMapMemory = NULL;
static PFN_vkMergePipelineCaches pfn_vkMergePipelineCaches = NULL;
static PFN_vkQueueSubmit pfn_vkQueueSubmit = NULL;
static PFN_vkResetCommandBuffer pfn_vkResetCommandBuffer = NULL;
static PFN_vkResetDescriptorPool pfn_vkResetDescriptorPool = NULL;
static PFN_vkResetFences pfn_vkResetFences = NULL;
static PFN_vkSignalSemaphore pfn_vkSignalSemaphore = NULL;
static PFN_vkUnmapMemory pfn_vkUnmapMemory = NULL;
static PFN_vkUpdateDescriptorSets pfn_vkUpdateDescriptorSets = NULL;
static PFN_vkWaitForFences pfn_vkWaitForFences = NULL;
static PFN_vkWaitSemaphores pfn_vkWaitSemaphores = NULL;


static void bv_vk_clear(void){

    pfn_vkAllocateCommandBuffers = NULL;
    pfn_vkAllocateDescriptorSets = NULL;
    pfn_vkAllocateMemory = NULL;
    pfn_vkBeginCommandBuffer = NULL;
    pfn_vkBindBufferMemory = NULL;
    pfn_vkBindImageMemory = NULL;
    pfn_vkCmdBindDescriptorSets = NULL;
    pfn_vkCmdBindPipeline = NULL;
    pfn_vkCmdCopyBuffer = NULL;
    pfn_vkCmdCopyBufferToImage = NULL;
    pfn_vkCmdCopyImageToBuffer = NULL;
    pfn_vkCmdDispatch = NULL;
    pfn_vkCmdDispatchIndirect = NULL;
    pfn_vkCmdFillBuffer = NULL;
    pfn_vkCmdPipelineBarrier = NULL;
    pfn_vkCmdPipelineBarrier2 = NULL;
    pfn_vkCmdPushConstants = NULL;
    pfn_vkCmdResetQueryPool = NULL;
    pfn_vkCmdUpdateBuffer = NULL;
    pfn_vkCmdWriteTimestamp = NULL;
    pfn_vkCreateBuffer = NULL;
    pfn_vkCreateCommandPool = NULL;
    pfn_vkCreateComputePipelines = NULL;
    pfn_vkCreateDescriptorPool = NULL;
    pfn_vkCreateDescriptorSetLayout = NULL;
    pfn_vkCreateDevice = NULL;
    pfn_vkCreateFence = NULL;
    pfn_vkCreateImage = NULL;
    pfn_vkCreateImageView = NULL;
    pfn_vkCreateInstance = NULL;
    pfn_vkCreatePipelineCache = NULL;
    pfn_vkCreatePipelineLayout = NULL;
    pfn_vkCreateQueryPool = NULL;
    pfn_vkCreateSampler = NULL;
    pfn_vkCreateSemaphore = NULL;
    pfn_vkCreateShaderModule = NULL;
    pfn_vkDestroyBuffer = NULL;
    pfn_vkDestroyCommandPool = NULL;
    pfn_vkDestroyDescriptorPool = NULL;
    pfn_vkDestroyDescriptorSetLayout = NULL;
    pfn_vkDestroyDevice = NULL;
    pfn_vkDestroyFence = NULL;
    pfn_vkDestroyImage = NULL;
    pfn_vkDestroyImageView = NULL;
    pfn_vkDestroyInstance = NULL;
    pfn_vkDestroyPipeline = NULL;
    pfn_vkDestroyPipelineCache = NULL;
    pfn_vkDestroyPipelineLayout = NULL;
    pfn_vkDestroyQueryPool = NULL;
    pfn_vkDestroySampler = NULL;
    pfn_vkDestroySemaphore = NULL;
    pfn_vkDestroyShaderModule = NULL;
    pfn_vkDeviceWaitIdle = NULL;
    pfn_vkEndCommandBuffer = NULL;
    pfn_vkEnumerateDeviceExtensionProperties = NULL;
    pfn_vkEnumerateInstanceExtensionProperties = NULL;
    pfn_vkEnumerateInstanceLayerProperties = NULL;
    pfn_vkEnumerateInstanceVersion = NULL;
    pfn_vkEnumeratePhysicalDevices = NULL;
    pfn_vkFlushMappedMemoryRanges = NULL;
    pfn_vkFreeMemory = NULL;
    pfn_vkGetBufferDeviceAddress = NULL;
    pfn_vkGetBufferMemoryRequirements = NULL;
    pfn_vkGetBufferMemoryRequirements2 = NULL;
    pfn_vkGetDeviceProcAddr = NULL;
    pfn_vkGetDeviceQueue = NULL;
    pfn_vkGetFenceStatus = NULL;
    pfn_vkGetImageMemoryRequirements = NULL;
    pfn_vkGetImageMemoryRequirements2 = NULL;
    pfn_vkGetInstanceProcAddr = NULL;
    pfn_vkGetPhysicalDeviceFeatures2 = NULL;
    pfn_vkGetPhysicalDeviceMemoryProperties = NULL;
    pfn_vkGetPhysicalDeviceMemoryProperties2 = NULL;
    pfn_vkGetPhysicalDeviceProperties = NULL;
    pfn_vkGetPhysicalDeviceProperties2 = NULL;
    pfn_vkGetPhysicalDeviceQueueFamilyProperties = NULL;
    pfn_vkGetPipelineCacheData = NULL;
    pfn_vkGetQueryPoolResults = NULL;
    pfn_vkGetSemaphoreCounterValue = NULL;
    pfn_vkInvalidateMappedMemoryRanges = NULL;
    pfn_vkMapMemory = NULL;
    pfn_vkMergePipelineCaches = NULL;
    pfn_vkQueueSubmit = NULL;
    pfn_vkResetCommandBuffer = NULL;
    pfn_vkResetDescriptorPool = NULL;
    pfn_vkResetFences = NULL;
    pfn_vkSignalSemaphore = NULL;
    pfn_vkUnmapMemory = NULL;
    pfn_vkUpdateDescriptorSets = NULL;
    pfn_vkWaitForFences = NULL;
    pfn_vkWaitSemaphores = NULL;
}


int32_t bv_vk_load(const char *path){
    const char *p = path;
    if(p == NULL || p[0] == '\0'){
#if defined(_WIN32)
        p = "vulkan-1.dll";
#elif defined(__APPLE__)
        p = "libvulkan.1.dylib";
#else
        p = "libvulkan.so.1";
#endif
    }
    strncpy(g_load_path, p, sizeof(g_load_path)-1);
    g_load_path[sizeof(g_load_path)-1] = '\0';
    bv_vk_clear();
    g_missing_symbol[0] = '\0';
    if(!bv_dlopen_path(g_load_path)){
        g_load_status = -1000;
        return -1000;
    }

    pfn_vkAllocateCommandBuffers = (PFN_vkAllocateCommandBuffers)bv_dlsym("vkAllocateCommandBuffers");
    if(!pfn_vkAllocateCommandBuffers){ strncpy(g_missing_symbol, "vkAllocateCommandBuffers", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkAllocateDescriptorSets = (PFN_vkAllocateDescriptorSets)bv_dlsym("vkAllocateDescriptorSets");
    if(!pfn_vkAllocateDescriptorSets){ strncpy(g_missing_symbol, "vkAllocateDescriptorSets", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkAllocateMemory = (PFN_vkAllocateMemory)bv_dlsym("vkAllocateMemory");
    if(!pfn_vkAllocateMemory){ strncpy(g_missing_symbol, "vkAllocateMemory", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkBeginCommandBuffer = (PFN_vkBeginCommandBuffer)bv_dlsym("vkBeginCommandBuffer");
    if(!pfn_vkBeginCommandBuffer){ strncpy(g_missing_symbol, "vkBeginCommandBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkBindBufferMemory = (PFN_vkBindBufferMemory)bv_dlsym("vkBindBufferMemory");
    if(!pfn_vkBindBufferMemory){ strncpy(g_missing_symbol, "vkBindBufferMemory", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkBindImageMemory = (PFN_vkBindImageMemory)bv_dlsym("vkBindImageMemory");
    if(!pfn_vkBindImageMemory){ strncpy(g_missing_symbol, "vkBindImageMemory", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdBindDescriptorSets = (PFN_vkCmdBindDescriptorSets)bv_dlsym("vkCmdBindDescriptorSets");
    if(!pfn_vkCmdBindDescriptorSets){ strncpy(g_missing_symbol, "vkCmdBindDescriptorSets", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdBindPipeline = (PFN_vkCmdBindPipeline)bv_dlsym("vkCmdBindPipeline");
    if(!pfn_vkCmdBindPipeline){ strncpy(g_missing_symbol, "vkCmdBindPipeline", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdCopyBuffer = (PFN_vkCmdCopyBuffer)bv_dlsym("vkCmdCopyBuffer");
    if(!pfn_vkCmdCopyBuffer){ strncpy(g_missing_symbol, "vkCmdCopyBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdCopyBufferToImage = (PFN_vkCmdCopyBufferToImage)bv_dlsym("vkCmdCopyBufferToImage");
    if(!pfn_vkCmdCopyBufferToImage){ strncpy(g_missing_symbol, "vkCmdCopyBufferToImage", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdCopyImageToBuffer = (PFN_vkCmdCopyImageToBuffer)bv_dlsym("vkCmdCopyImageToBuffer");
    if(!pfn_vkCmdCopyImageToBuffer){ strncpy(g_missing_symbol, "vkCmdCopyImageToBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdDispatch = (PFN_vkCmdDispatch)bv_dlsym("vkCmdDispatch");
    if(!pfn_vkCmdDispatch){ strncpy(g_missing_symbol, "vkCmdDispatch", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdDispatchIndirect = (PFN_vkCmdDispatchIndirect)bv_dlsym("vkCmdDispatchIndirect");
    if(!pfn_vkCmdDispatchIndirect){ strncpy(g_missing_symbol, "vkCmdDispatchIndirect", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdFillBuffer = (PFN_vkCmdFillBuffer)bv_dlsym("vkCmdFillBuffer");
    if(!pfn_vkCmdFillBuffer){ strncpy(g_missing_symbol, "vkCmdFillBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdPipelineBarrier = (PFN_vkCmdPipelineBarrier)bv_dlsym("vkCmdPipelineBarrier");
    if(!pfn_vkCmdPipelineBarrier){ strncpy(g_missing_symbol, "vkCmdPipelineBarrier", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdPipelineBarrier2 = (PFN_vkCmdPipelineBarrier2)bv_dlsym("vkCmdPipelineBarrier2");
    if(!pfn_vkCmdPipelineBarrier2){ strncpy(g_missing_symbol, "vkCmdPipelineBarrier2", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdPushConstants = (PFN_vkCmdPushConstants)bv_dlsym("vkCmdPushConstants");
    if(!pfn_vkCmdPushConstants){ strncpy(g_missing_symbol, "vkCmdPushConstants", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdResetQueryPool = (PFN_vkCmdResetQueryPool)bv_dlsym("vkCmdResetQueryPool");
    if(!pfn_vkCmdResetQueryPool){ strncpy(g_missing_symbol, "vkCmdResetQueryPool", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdUpdateBuffer = (PFN_vkCmdUpdateBuffer)bv_dlsym("vkCmdUpdateBuffer");
    if(!pfn_vkCmdUpdateBuffer){ strncpy(g_missing_symbol, "vkCmdUpdateBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCmdWriteTimestamp = (PFN_vkCmdWriteTimestamp)bv_dlsym("vkCmdWriteTimestamp");
    if(!pfn_vkCmdWriteTimestamp){ strncpy(g_missing_symbol, "vkCmdWriteTimestamp", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateBuffer = (PFN_vkCreateBuffer)bv_dlsym("vkCreateBuffer");
    if(!pfn_vkCreateBuffer){ strncpy(g_missing_symbol, "vkCreateBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateCommandPool = (PFN_vkCreateCommandPool)bv_dlsym("vkCreateCommandPool");
    if(!pfn_vkCreateCommandPool){ strncpy(g_missing_symbol, "vkCreateCommandPool", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateComputePipelines = (PFN_vkCreateComputePipelines)bv_dlsym("vkCreateComputePipelines");
    if(!pfn_vkCreateComputePipelines){ strncpy(g_missing_symbol, "vkCreateComputePipelines", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateDescriptorPool = (PFN_vkCreateDescriptorPool)bv_dlsym("vkCreateDescriptorPool");
    if(!pfn_vkCreateDescriptorPool){ strncpy(g_missing_symbol, "vkCreateDescriptorPool", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateDescriptorSetLayout = (PFN_vkCreateDescriptorSetLayout)bv_dlsym("vkCreateDescriptorSetLayout");
    if(!pfn_vkCreateDescriptorSetLayout){ strncpy(g_missing_symbol, "vkCreateDescriptorSetLayout", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateDevice = (PFN_vkCreateDevice)bv_dlsym("vkCreateDevice");
    if(!pfn_vkCreateDevice){ strncpy(g_missing_symbol, "vkCreateDevice", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateFence = (PFN_vkCreateFence)bv_dlsym("vkCreateFence");
    if(!pfn_vkCreateFence){ strncpy(g_missing_symbol, "vkCreateFence", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateImage = (PFN_vkCreateImage)bv_dlsym("vkCreateImage");
    if(!pfn_vkCreateImage){ strncpy(g_missing_symbol, "vkCreateImage", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateImageView = (PFN_vkCreateImageView)bv_dlsym("vkCreateImageView");
    if(!pfn_vkCreateImageView){ strncpy(g_missing_symbol, "vkCreateImageView", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateInstance = (PFN_vkCreateInstance)bv_dlsym("vkCreateInstance");
    if(!pfn_vkCreateInstance){ strncpy(g_missing_symbol, "vkCreateInstance", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreatePipelineCache = (PFN_vkCreatePipelineCache)bv_dlsym("vkCreatePipelineCache");
    if(!pfn_vkCreatePipelineCache){ strncpy(g_missing_symbol, "vkCreatePipelineCache", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreatePipelineLayout = (PFN_vkCreatePipelineLayout)bv_dlsym("vkCreatePipelineLayout");
    if(!pfn_vkCreatePipelineLayout){ strncpy(g_missing_symbol, "vkCreatePipelineLayout", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateQueryPool = (PFN_vkCreateQueryPool)bv_dlsym("vkCreateQueryPool");
    if(!pfn_vkCreateQueryPool){ strncpy(g_missing_symbol, "vkCreateQueryPool", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateSampler = (PFN_vkCreateSampler)bv_dlsym("vkCreateSampler");
    if(!pfn_vkCreateSampler){ strncpy(g_missing_symbol, "vkCreateSampler", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateSemaphore = (PFN_vkCreateSemaphore)bv_dlsym("vkCreateSemaphore");
    if(!pfn_vkCreateSemaphore){ strncpy(g_missing_symbol, "vkCreateSemaphore", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkCreateShaderModule = (PFN_vkCreateShaderModule)bv_dlsym("vkCreateShaderModule");
    if(!pfn_vkCreateShaderModule){ strncpy(g_missing_symbol, "vkCreateShaderModule", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyBuffer = (PFN_vkDestroyBuffer)bv_dlsym("vkDestroyBuffer");
    if(!pfn_vkDestroyBuffer){ strncpy(g_missing_symbol, "vkDestroyBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyCommandPool = (PFN_vkDestroyCommandPool)bv_dlsym("vkDestroyCommandPool");
    if(!pfn_vkDestroyCommandPool){ strncpy(g_missing_symbol, "vkDestroyCommandPool", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyDescriptorPool = (PFN_vkDestroyDescriptorPool)bv_dlsym("vkDestroyDescriptorPool");
    if(!pfn_vkDestroyDescriptorPool){ strncpy(g_missing_symbol, "vkDestroyDescriptorPool", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyDescriptorSetLayout = (PFN_vkDestroyDescriptorSetLayout)bv_dlsym("vkDestroyDescriptorSetLayout");
    if(!pfn_vkDestroyDescriptorSetLayout){ strncpy(g_missing_symbol, "vkDestroyDescriptorSetLayout", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyDevice = (PFN_vkDestroyDevice)bv_dlsym("vkDestroyDevice");
    if(!pfn_vkDestroyDevice){ strncpy(g_missing_symbol, "vkDestroyDevice", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyFence = (PFN_vkDestroyFence)bv_dlsym("vkDestroyFence");
    if(!pfn_vkDestroyFence){ strncpy(g_missing_symbol, "vkDestroyFence", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyImage = (PFN_vkDestroyImage)bv_dlsym("vkDestroyImage");
    if(!pfn_vkDestroyImage){ strncpy(g_missing_symbol, "vkDestroyImage", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyImageView = (PFN_vkDestroyImageView)bv_dlsym("vkDestroyImageView");
    if(!pfn_vkDestroyImageView){ strncpy(g_missing_symbol, "vkDestroyImageView", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyInstance = (PFN_vkDestroyInstance)bv_dlsym("vkDestroyInstance");
    if(!pfn_vkDestroyInstance){ strncpy(g_missing_symbol, "vkDestroyInstance", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyPipeline = (PFN_vkDestroyPipeline)bv_dlsym("vkDestroyPipeline");
    if(!pfn_vkDestroyPipeline){ strncpy(g_missing_symbol, "vkDestroyPipeline", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyPipelineCache = (PFN_vkDestroyPipelineCache)bv_dlsym("vkDestroyPipelineCache");
    if(!pfn_vkDestroyPipelineCache){ strncpy(g_missing_symbol, "vkDestroyPipelineCache", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyPipelineLayout = (PFN_vkDestroyPipelineLayout)bv_dlsym("vkDestroyPipelineLayout");
    if(!pfn_vkDestroyPipelineLayout){ strncpy(g_missing_symbol, "vkDestroyPipelineLayout", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyQueryPool = (PFN_vkDestroyQueryPool)bv_dlsym("vkDestroyQueryPool");
    if(!pfn_vkDestroyQueryPool){ strncpy(g_missing_symbol, "vkDestroyQueryPool", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroySampler = (PFN_vkDestroySampler)bv_dlsym("vkDestroySampler");
    if(!pfn_vkDestroySampler){ strncpy(g_missing_symbol, "vkDestroySampler", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroySemaphore = (PFN_vkDestroySemaphore)bv_dlsym("vkDestroySemaphore");
    if(!pfn_vkDestroySemaphore){ strncpy(g_missing_symbol, "vkDestroySemaphore", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDestroyShaderModule = (PFN_vkDestroyShaderModule)bv_dlsym("vkDestroyShaderModule");
    if(!pfn_vkDestroyShaderModule){ strncpy(g_missing_symbol, "vkDestroyShaderModule", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkDeviceWaitIdle = (PFN_vkDeviceWaitIdle)bv_dlsym("vkDeviceWaitIdle");
    if(!pfn_vkDeviceWaitIdle){ strncpy(g_missing_symbol, "vkDeviceWaitIdle", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkEndCommandBuffer = (PFN_vkEndCommandBuffer)bv_dlsym("vkEndCommandBuffer");
    if(!pfn_vkEndCommandBuffer){ strncpy(g_missing_symbol, "vkEndCommandBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkEnumerateDeviceExtensionProperties = (PFN_vkEnumerateDeviceExtensionProperties)bv_dlsym("vkEnumerateDeviceExtensionProperties");
    if(!pfn_vkEnumerateDeviceExtensionProperties){ strncpy(g_missing_symbol, "vkEnumerateDeviceExtensionProperties", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkEnumerateInstanceExtensionProperties = (PFN_vkEnumerateInstanceExtensionProperties)bv_dlsym("vkEnumerateInstanceExtensionProperties");
    if(!pfn_vkEnumerateInstanceExtensionProperties){ strncpy(g_missing_symbol, "vkEnumerateInstanceExtensionProperties", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkEnumerateInstanceLayerProperties = (PFN_vkEnumerateInstanceLayerProperties)bv_dlsym("vkEnumerateInstanceLayerProperties");
    if(!pfn_vkEnumerateInstanceLayerProperties){ strncpy(g_missing_symbol, "vkEnumerateInstanceLayerProperties", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkEnumerateInstanceVersion = (PFN_vkEnumerateInstanceVersion)bv_dlsym("vkEnumerateInstanceVersion");
    if(!pfn_vkEnumerateInstanceVersion){ strncpy(g_missing_symbol, "vkEnumerateInstanceVersion", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkEnumeratePhysicalDevices = (PFN_vkEnumeratePhysicalDevices)bv_dlsym("vkEnumeratePhysicalDevices");
    if(!pfn_vkEnumeratePhysicalDevices){ strncpy(g_missing_symbol, "vkEnumeratePhysicalDevices", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkFlushMappedMemoryRanges = (PFN_vkFlushMappedMemoryRanges)bv_dlsym("vkFlushMappedMemoryRanges");
    if(!pfn_vkFlushMappedMemoryRanges){ strncpy(g_missing_symbol, "vkFlushMappedMemoryRanges", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkFreeMemory = (PFN_vkFreeMemory)bv_dlsym("vkFreeMemory");
    if(!pfn_vkFreeMemory){ strncpy(g_missing_symbol, "vkFreeMemory", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetBufferDeviceAddress = (PFN_vkGetBufferDeviceAddress)bv_dlsym("vkGetBufferDeviceAddress");
    if(!pfn_vkGetBufferDeviceAddress){ strncpy(g_missing_symbol, "vkGetBufferDeviceAddress", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetBufferMemoryRequirements = (PFN_vkGetBufferMemoryRequirements)bv_dlsym("vkGetBufferMemoryRequirements");
    if(!pfn_vkGetBufferMemoryRequirements){ strncpy(g_missing_symbol, "vkGetBufferMemoryRequirements", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetBufferMemoryRequirements2 = (PFN_vkGetBufferMemoryRequirements2)bv_dlsym("vkGetBufferMemoryRequirements2");
    if(!pfn_vkGetBufferMemoryRequirements2){ strncpy(g_missing_symbol, "vkGetBufferMemoryRequirements2", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetDeviceProcAddr = (PFN_vkGetDeviceProcAddr)bv_dlsym("vkGetDeviceProcAddr");
    if(!pfn_vkGetDeviceProcAddr){ strncpy(g_missing_symbol, "vkGetDeviceProcAddr", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetDeviceQueue = (PFN_vkGetDeviceQueue)bv_dlsym("vkGetDeviceQueue");
    if(!pfn_vkGetDeviceQueue){ strncpy(g_missing_symbol, "vkGetDeviceQueue", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetFenceStatus = (PFN_vkGetFenceStatus)bv_dlsym("vkGetFenceStatus");
    if(!pfn_vkGetFenceStatus){ strncpy(g_missing_symbol, "vkGetFenceStatus", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetImageMemoryRequirements = (PFN_vkGetImageMemoryRequirements)bv_dlsym("vkGetImageMemoryRequirements");
    if(!pfn_vkGetImageMemoryRequirements){ strncpy(g_missing_symbol, "vkGetImageMemoryRequirements", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetImageMemoryRequirements2 = (PFN_vkGetImageMemoryRequirements2)bv_dlsym("vkGetImageMemoryRequirements2");
    if(!pfn_vkGetImageMemoryRequirements2){ strncpy(g_missing_symbol, "vkGetImageMemoryRequirements2", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)bv_dlsym("vkGetInstanceProcAddr");
    if(!pfn_vkGetInstanceProcAddr){ strncpy(g_missing_symbol, "vkGetInstanceProcAddr", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetPhysicalDeviceFeatures2 = (PFN_vkGetPhysicalDeviceFeatures2)bv_dlsym("vkGetPhysicalDeviceFeatures2");
    if(!pfn_vkGetPhysicalDeviceFeatures2){ strncpy(g_missing_symbol, "vkGetPhysicalDeviceFeatures2", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetPhysicalDeviceMemoryProperties = (PFN_vkGetPhysicalDeviceMemoryProperties)bv_dlsym("vkGetPhysicalDeviceMemoryProperties");
    if(!pfn_vkGetPhysicalDeviceMemoryProperties){ strncpy(g_missing_symbol, "vkGetPhysicalDeviceMemoryProperties", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetPhysicalDeviceMemoryProperties2 = (PFN_vkGetPhysicalDeviceMemoryProperties2)bv_dlsym("vkGetPhysicalDeviceMemoryProperties2");
    if(!pfn_vkGetPhysicalDeviceMemoryProperties2){ strncpy(g_missing_symbol, "vkGetPhysicalDeviceMemoryProperties2", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetPhysicalDeviceProperties = (PFN_vkGetPhysicalDeviceProperties)bv_dlsym("vkGetPhysicalDeviceProperties");
    if(!pfn_vkGetPhysicalDeviceProperties){ strncpy(g_missing_symbol, "vkGetPhysicalDeviceProperties", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetPhysicalDeviceProperties2 = (PFN_vkGetPhysicalDeviceProperties2)bv_dlsym("vkGetPhysicalDeviceProperties2");
    if(!pfn_vkGetPhysicalDeviceProperties2){ strncpy(g_missing_symbol, "vkGetPhysicalDeviceProperties2", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetPhysicalDeviceQueueFamilyProperties = (PFN_vkGetPhysicalDeviceQueueFamilyProperties)bv_dlsym("vkGetPhysicalDeviceQueueFamilyProperties");
    if(!pfn_vkGetPhysicalDeviceQueueFamilyProperties){ strncpy(g_missing_symbol, "vkGetPhysicalDeviceQueueFamilyProperties", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetPipelineCacheData = (PFN_vkGetPipelineCacheData)bv_dlsym("vkGetPipelineCacheData");
    if(!pfn_vkGetPipelineCacheData){ strncpy(g_missing_symbol, "vkGetPipelineCacheData", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetQueryPoolResults = (PFN_vkGetQueryPoolResults)bv_dlsym("vkGetQueryPoolResults");
    if(!pfn_vkGetQueryPoolResults){ strncpy(g_missing_symbol, "vkGetQueryPoolResults", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkGetSemaphoreCounterValue = (PFN_vkGetSemaphoreCounterValue)bv_dlsym("vkGetSemaphoreCounterValue");
    if(!pfn_vkGetSemaphoreCounterValue){ strncpy(g_missing_symbol, "vkGetSemaphoreCounterValue", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkInvalidateMappedMemoryRanges = (PFN_vkInvalidateMappedMemoryRanges)bv_dlsym("vkInvalidateMappedMemoryRanges");
    if(!pfn_vkInvalidateMappedMemoryRanges){ strncpy(g_missing_symbol, "vkInvalidateMappedMemoryRanges", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkMapMemory = (PFN_vkMapMemory)bv_dlsym("vkMapMemory");
    if(!pfn_vkMapMemory){ strncpy(g_missing_symbol, "vkMapMemory", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkMergePipelineCaches = (PFN_vkMergePipelineCaches)bv_dlsym("vkMergePipelineCaches");
    if(!pfn_vkMergePipelineCaches){ strncpy(g_missing_symbol, "vkMergePipelineCaches", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkQueueSubmit = (PFN_vkQueueSubmit)bv_dlsym("vkQueueSubmit");
    if(!pfn_vkQueueSubmit){ strncpy(g_missing_symbol, "vkQueueSubmit", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkResetCommandBuffer = (PFN_vkResetCommandBuffer)bv_dlsym("vkResetCommandBuffer");
    if(!pfn_vkResetCommandBuffer){ strncpy(g_missing_symbol, "vkResetCommandBuffer", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkResetDescriptorPool = (PFN_vkResetDescriptorPool)bv_dlsym("vkResetDescriptorPool");
    if(!pfn_vkResetDescriptorPool){ strncpy(g_missing_symbol, "vkResetDescriptorPool", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkResetFences = (PFN_vkResetFences)bv_dlsym("vkResetFences");
    if(!pfn_vkResetFences){ strncpy(g_missing_symbol, "vkResetFences", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkSignalSemaphore = (PFN_vkSignalSemaphore)bv_dlsym("vkSignalSemaphore");
    if(!pfn_vkSignalSemaphore){ strncpy(g_missing_symbol, "vkSignalSemaphore", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkUnmapMemory = (PFN_vkUnmapMemory)bv_dlsym("vkUnmapMemory");
    if(!pfn_vkUnmapMemory){ strncpy(g_missing_symbol, "vkUnmapMemory", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkUpdateDescriptorSets = (PFN_vkUpdateDescriptorSets)bv_dlsym("vkUpdateDescriptorSets");
    if(!pfn_vkUpdateDescriptorSets){ strncpy(g_missing_symbol, "vkUpdateDescriptorSets", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkWaitForFences = (PFN_vkWaitForFences)bv_dlsym("vkWaitForFences");
    if(!pfn_vkWaitForFences){ strncpy(g_missing_symbol, "vkWaitForFences", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }
    pfn_vkWaitSemaphores = (PFN_vkWaitSemaphores)bv_dlsym("vkWaitSemaphores");
    if(!pfn_vkWaitSemaphores){ strncpy(g_missing_symbol, "vkWaitSemaphores", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]='\0'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }

    g_load_status = 1;
    return 0;
}

int32_t bv_vk_unload(void){
    bv_dlclose_lib();
    bv_vk_clear();
    g_load_status = 0;
    return 0;
}

/* forwarding symbols (keep Vulkan ABI names for Blood extern service) */
VkResult vkAllocateCommandBuffers(VkDevice device, const VkCommandBufferAllocateInfo* pAllocateInfo, VkCommandBuffer* pCommandBuffers){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkAllocateCommandBuffers) return (VkResult)(-3);
    return pfn_vkAllocateCommandBuffers(device, pAllocateInfo, pCommandBuffers);
}

VkResult vkAllocateDescriptorSets(VkDevice device, const VkDescriptorSetAllocateInfo* pAllocateInfo, VkDescriptorSet* pDescriptorSets){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkAllocateDescriptorSets) return (VkResult)(-3);
    return pfn_vkAllocateDescriptorSets(device, pAllocateInfo, pDescriptorSets);
}

VkResult vkAllocateMemory(VkDevice device, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks* pAllocator, VkDeviceMemory* pMemory){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkAllocateMemory) return (VkResult)(-3);
    return pfn_vkAllocateMemory(device, pAllocateInfo, pAllocator, pMemory);
}

VkResult vkBeginCommandBuffer(VkCommandBuffer commandBuffer, const VkCommandBufferBeginInfo* pBeginInfo){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkBeginCommandBuffer) return (VkResult)(-3);
    return pfn_vkBeginCommandBuffer(commandBuffer, pBeginInfo);
}

VkResult vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkBindBufferMemory) return (VkResult)(-3);
    return pfn_vkBindBufferMemory(device, buffer, memory, memoryOffset);
}

VkResult vkBindImageMemory(VkDevice device, VkImage image, VkDeviceMemory memory, VkDeviceSize memoryOffset){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkBindImageMemory) return (VkResult)(-3);
    return pfn_vkBindImageMemory(device, image, memory, memoryOffset);
}

void vkCmdBindDescriptorSets(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets, uint32_t dynamicOffsetCount, const uint32_t* pDynamicOffsets){
    if(!pfn_vkCmdBindDescriptorSets) return;
    pfn_vkCmdBindDescriptorSets(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets);
}

void vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline){
    if(!pfn_vkCmdBindPipeline) return;
    pfn_vkCmdBindPipeline(commandBuffer, pipelineBindPoint, pipeline);
}

void vkCmdCopyBuffer(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferCopy* pRegions){
    if(!pfn_vkCmdCopyBuffer) return;
    pfn_vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, regionCount, pRegions);
}

void vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* pRegions){
    if(!pfn_vkCmdCopyBufferToImage) return;
    pfn_vkCmdCopyBufferToImage(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions);
}

void vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferImageCopy* pRegions){
    if(!pfn_vkCmdCopyImageToBuffer) return;
    pfn_vkCmdCopyImageToBuffer(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions);
}

void vkCmdDispatch(VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ){
    if(!pfn_vkCmdDispatch) return;
    pfn_vkCmdDispatch(commandBuffer, groupCountX, groupCountY, groupCountZ);
}

void vkCmdDispatchIndirect(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset){
    if(!pfn_vkCmdDispatchIndirect) return;
    pfn_vkCmdDispatchIndirect(commandBuffer, buffer, offset);
}

void vkCmdFillBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize size, uint32_t data){
    if(!pfn_vkCmdFillBuffer) return;
    pfn_vkCmdFillBuffer(commandBuffer, dstBuffer, dstOffset, size, data);
}

void vkCmdPipelineBarrier(VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers){
    if(!pfn_vkCmdPipelineBarrier) return;
    pfn_vkCmdPipelineBarrier(commandBuffer, srcStageMask, dstStageMask, dependencyFlags, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
}

void vkCmdPipelineBarrier2(VkCommandBuffer commandBuffer, const VkDependencyInfo* pDependencyInfo){
    if(!pfn_vkCmdPipelineBarrier2) return;
    pfn_vkCmdPipelineBarrier2(commandBuffer, pDependencyInfo);
}

void vkCmdPushConstants(VkCommandBuffer commandBuffer, VkPipelineLayout layout, VkShaderStageFlags stageFlags, uint32_t offset, uint32_t size, const void* pValues){
    if(!pfn_vkCmdPushConstants) return;
    pfn_vkCmdPushConstants(commandBuffer, layout, stageFlags, offset, size, pValues);
}

void vkCmdResetQueryPool(VkCommandBuffer commandBuffer, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount){
    if(!pfn_vkCmdResetQueryPool) return;
    pfn_vkCmdResetQueryPool(commandBuffer, queryPool, firstQuery, queryCount);
}

void vkCmdUpdateBuffer(VkCommandBuffer commandBuffer, VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize dataSize, const void* pData){
    if(!pfn_vkCmdUpdateBuffer) return;
    pfn_vkCmdUpdateBuffer(commandBuffer, dstBuffer, dstOffset, dataSize, pData);
}

void vkCmdWriteTimestamp(VkCommandBuffer commandBuffer, VkPipelineStageFlagBits pipelineStage, VkQueryPool queryPool, uint32_t query){
    if(!pfn_vkCmdWriteTimestamp) return;
    pfn_vkCmdWriteTimestamp(commandBuffer, pipelineStage, queryPool, query);
}

VkResult vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateBuffer) return (VkResult)(-3);
    return pfn_vkCreateBuffer(device, pCreateInfo, pAllocator, pBuffer);
}

VkResult vkCreateCommandPool(VkDevice device, const VkCommandPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCommandPool* pCommandPool){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateCommandPool) return (VkResult)(-3);
    return pfn_vkCreateCommandPool(device, pCreateInfo, pAllocator, pCommandPool);
}

VkResult vkCreateComputePipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkComputePipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateComputePipelines) return (VkResult)(-3);
    return pfn_vkCreateComputePipelines(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}

VkResult vkCreateDescriptorPool(VkDevice device, const VkDescriptorPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorPool* pDescriptorPool){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateDescriptorPool) return (VkResult)(-3);
    return pfn_vkCreateDescriptorPool(device, pCreateInfo, pAllocator, pDescriptorPool);
}

VkResult vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateDescriptorSetLayout) return (VkResult)(-3);
    return pfn_vkCreateDescriptorSetLayout(device, pCreateInfo, pAllocator, pSetLayout);
}

VkResult vkCreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDevice* pDevice){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateDevice) return (VkResult)(-3);
    return pfn_vkCreateDevice(physicalDevice, pCreateInfo, pAllocator, pDevice);
}

VkResult vkCreateFence(VkDevice device, const VkFenceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateFence) return (VkResult)(-3);
    return pfn_vkCreateFence(device, pCreateInfo, pAllocator, pFence);
}

VkResult vkCreateImage(VkDevice device, const VkImageCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImage* pImage){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateImage) return (VkResult)(-3);
    return pfn_vkCreateImage(device, pCreateInfo, pAllocator, pImage);
}

VkResult vkCreateImageView(VkDevice device, const VkImageViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImageView* pView){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateImageView) return (VkResult)(-3);
    return pfn_vkCreateImageView(device, pCreateInfo, pAllocator, pView);
}

VkResult vkCreateInstance(const VkInstanceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkInstance* pInstance){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateInstance) return (VkResult)(-3);
    return pfn_vkCreateInstance(pCreateInfo, pAllocator, pInstance);
}

VkResult vkCreatePipelineCache(VkDevice device, const VkPipelineCacheCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineCache* pPipelineCache){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreatePipelineCache) return (VkResult)(-3);
    return pfn_vkCreatePipelineCache(device, pCreateInfo, pAllocator, pPipelineCache);
}

VkResult vkCreatePipelineLayout(VkDevice device, const VkPipelineLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineLayout* pPipelineLayout){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreatePipelineLayout) return (VkResult)(-3);
    return pfn_vkCreatePipelineLayout(device, pCreateInfo, pAllocator, pPipelineLayout);
}

VkResult vkCreateQueryPool(VkDevice device, const VkQueryPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkQueryPool* pQueryPool){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateQueryPool) return (VkResult)(-3);
    return pfn_vkCreateQueryPool(device, pCreateInfo, pAllocator, pQueryPool);
}

VkResult vkCreateSampler(VkDevice device, const VkSamplerCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSampler* pSampler){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateSampler) return (VkResult)(-3);
    return pfn_vkCreateSampler(device, pCreateInfo, pAllocator, pSampler);
}

VkResult vkCreateSemaphore(VkDevice device, const VkSemaphoreCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSemaphore* pSemaphore){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateSemaphore) return (VkResult)(-3);
    return pfn_vkCreateSemaphore(device, pCreateInfo, pAllocator, pSemaphore);
}

VkResult vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkCreateShaderModule) return (VkResult)(-3);
    return pfn_vkCreateShaderModule(device, pCreateInfo, pAllocator, pShaderModule);
}

void vkDestroyBuffer(VkDevice device, VkBuffer buffer, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyBuffer) return;
    pfn_vkDestroyBuffer(device, buffer, pAllocator);
}

void vkDestroyCommandPool(VkDevice device, VkCommandPool commandPool, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyCommandPool) return;
    pfn_vkDestroyCommandPool(device, commandPool, pAllocator);
}

void vkDestroyDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyDescriptorPool) return;
    pfn_vkDestroyDescriptorPool(device, descriptorPool, pAllocator);
}

void vkDestroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout descriptorSetLayout, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyDescriptorSetLayout) return;
    pfn_vkDestroyDescriptorSetLayout(device, descriptorSetLayout, pAllocator);
}

void vkDestroyDevice(VkDevice device, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyDevice) return;
    pfn_vkDestroyDevice(device, pAllocator);
}

void vkDestroyFence(VkDevice device, VkFence fence, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyFence) return;
    pfn_vkDestroyFence(device, fence, pAllocator);
}

void vkDestroyImage(VkDevice device, VkImage image, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyImage) return;
    pfn_vkDestroyImage(device, image, pAllocator);
}

void vkDestroyImageView(VkDevice device, VkImageView imageView, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyImageView) return;
    pfn_vkDestroyImageView(device, imageView, pAllocator);
}

void vkDestroyInstance(VkInstance instance, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyInstance) return;
    pfn_vkDestroyInstance(instance, pAllocator);
}

void vkDestroyPipeline(VkDevice device, VkPipeline pipeline, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyPipeline) return;
    pfn_vkDestroyPipeline(device, pipeline, pAllocator);
}

void vkDestroyPipelineCache(VkDevice device, VkPipelineCache pipelineCache, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyPipelineCache) return;
    pfn_vkDestroyPipelineCache(device, pipelineCache, pAllocator);
}

void vkDestroyPipelineLayout(VkDevice device, VkPipelineLayout pipelineLayout, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyPipelineLayout) return;
    pfn_vkDestroyPipelineLayout(device, pipelineLayout, pAllocator);
}

void vkDestroyQueryPool(VkDevice device, VkQueryPool queryPool, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyQueryPool) return;
    pfn_vkDestroyQueryPool(device, queryPool, pAllocator);
}

void vkDestroySampler(VkDevice device, VkSampler sampler, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroySampler) return;
    pfn_vkDestroySampler(device, sampler, pAllocator);
}

void vkDestroySemaphore(VkDevice device, VkSemaphore semaphore, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroySemaphore) return;
    pfn_vkDestroySemaphore(device, semaphore, pAllocator);
}

void vkDestroyShaderModule(VkDevice device, VkShaderModule shaderModule, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkDestroyShaderModule) return;
    pfn_vkDestroyShaderModule(device, shaderModule, pAllocator);
}

VkResult vkDeviceWaitIdle(VkDevice device){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkDeviceWaitIdle) return (VkResult)(-3);
    return pfn_vkDeviceWaitIdle(device);
}

VkResult vkEndCommandBuffer(VkCommandBuffer commandBuffer){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkEndCommandBuffer) return (VkResult)(-3);
    return pfn_vkEndCommandBuffer(commandBuffer);
}

VkResult vkEnumerateDeviceExtensionProperties(VkPhysicalDevice physicalDevice, const char* pLayerName, uint32_t* pPropertyCount, VkExtensionProperties* pProperties){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkEnumerateDeviceExtensionProperties) return (VkResult)(-3);
    return pfn_vkEnumerateDeviceExtensionProperties(physicalDevice, pLayerName, pPropertyCount, pProperties);
}

VkResult vkEnumerateInstanceExtensionProperties(const char* pLayerName, uint32_t* pPropertyCount, VkExtensionProperties* pProperties){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkEnumerateInstanceExtensionProperties) return (VkResult)(-3);
    return pfn_vkEnumerateInstanceExtensionProperties(pLayerName, pPropertyCount, pProperties);
}

VkResult vkEnumerateInstanceLayerProperties(uint32_t* pPropertyCount, VkLayerProperties* pProperties){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkEnumerateInstanceLayerProperties) return (VkResult)(-3);
    return pfn_vkEnumerateInstanceLayerProperties(pPropertyCount, pProperties);
}

VkResult vkEnumerateInstanceVersion(uint32_t* pApiVersion){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkEnumerateInstanceVersion) return (VkResult)(-3);
    return pfn_vkEnumerateInstanceVersion(pApiVersion);
}

VkResult vkEnumeratePhysicalDevices(VkInstance instance, uint32_t* pPhysicalDeviceCount, VkPhysicalDevice* pPhysicalDevices){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkEnumeratePhysicalDevices) return (VkResult)(-3);
    return pfn_vkEnumeratePhysicalDevices(instance, pPhysicalDeviceCount, pPhysicalDevices);
}

VkResult vkFlushMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkFlushMappedMemoryRanges) return (VkResult)(-3);
    return pfn_vkFlushMappedMemoryRanges(device, memoryRangeCount, pMemoryRanges);
}

void vkFreeMemory(VkDevice device, VkDeviceMemory memory, const VkAllocationCallbacks* pAllocator){
    if(!pfn_vkFreeMemory) return;
    pfn_vkFreeMemory(device, memory, pAllocator);
}

VkDeviceAddress vkGetBufferDeviceAddress(VkDevice device, const VkBufferDeviceAddressInfo* pInfo){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkGetBufferDeviceAddress) return 0;
    return pfn_vkGetBufferDeviceAddress(device, pInfo);
}

void vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements){
    if(!pfn_vkGetBufferMemoryRequirements) return;
    pfn_vkGetBufferMemoryRequirements(device, buffer, pMemoryRequirements);
}

void vkGetBufferMemoryRequirements2(VkDevice device, const VkBufferMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements){
    if(!pfn_vkGetBufferMemoryRequirements2) return;
    pfn_vkGetBufferMemoryRequirements2(device, pInfo, pMemoryRequirements);
}

PFN_vkVoidFunction vkGetDeviceProcAddr(VkDevice device, const char* pName){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkGetDeviceProcAddr) return 0;
    return pfn_vkGetDeviceProcAddr(device, pName);
}

void vkGetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue* pQueue){
    if(!pfn_vkGetDeviceQueue) return;
    pfn_vkGetDeviceQueue(device, queueFamilyIndex, queueIndex, pQueue);
}

VkResult vkGetFenceStatus(VkDevice device, VkFence fence){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkGetFenceStatus) return (VkResult)(-3);
    return pfn_vkGetFenceStatus(device, fence);
}

void vkGetImageMemoryRequirements(VkDevice device, VkImage image, VkMemoryRequirements* pMemoryRequirements){
    if(!pfn_vkGetImageMemoryRequirements) return;
    pfn_vkGetImageMemoryRequirements(device, image, pMemoryRequirements);
}

void vkGetImageMemoryRequirements2(VkDevice device, const VkImageMemoryRequirementsInfo2* pInfo, VkMemoryRequirements2* pMemoryRequirements){
    if(!pfn_vkGetImageMemoryRequirements2) return;
    pfn_vkGetImageMemoryRequirements2(device, pInfo, pMemoryRequirements);
}

PFN_vkVoidFunction vkGetInstanceProcAddr(VkInstance instance, const char* pName){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkGetInstanceProcAddr) return 0;
    return pfn_vkGetInstanceProcAddr(instance, pName);
}

void vkGetPhysicalDeviceFeatures2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures2* pFeatures){
    if(!pfn_vkGetPhysicalDeviceFeatures2) return;
    pfn_vkGetPhysicalDeviceFeatures2(physicalDevice, pFeatures);
}

void vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties* pMemoryProperties){
    if(!pfn_vkGetPhysicalDeviceMemoryProperties) return;
    pfn_vkGetPhysicalDeviceMemoryProperties(physicalDevice, pMemoryProperties);
}

void vkGetPhysicalDeviceMemoryProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties2* pMemoryProperties){
    if(!pfn_vkGetPhysicalDeviceMemoryProperties2) return;
    pfn_vkGetPhysicalDeviceMemoryProperties2(physicalDevice, pMemoryProperties);
}

void vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties* pProperties){
    if(!pfn_vkGetPhysicalDeviceProperties) return;
    pfn_vkGetPhysicalDeviceProperties(physicalDevice, pProperties);
}

void vkGetPhysicalDeviceProperties2(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2* pProperties){
    if(!pfn_vkGetPhysicalDeviceProperties2) return;
    pfn_vkGetPhysicalDeviceProperties2(physicalDevice, pProperties);
}

void vkGetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties* pQueueFamilyProperties){
    if(!pfn_vkGetPhysicalDeviceQueueFamilyProperties) return;
    pfn_vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}

VkResult vkGetPipelineCacheData(VkDevice device, VkPipelineCache pipelineCache, size_t* pDataSize, void* pData){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkGetPipelineCacheData) return (VkResult)(-3);
    return pfn_vkGetPipelineCacheData(device, pipelineCache, pDataSize, pData);
}

VkResult vkGetQueryPoolResults(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount, size_t dataSize, void* pData, VkDeviceSize stride, VkQueryResultFlags flags){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkGetQueryPoolResults) return (VkResult)(-3);
    return pfn_vkGetQueryPoolResults(device, queryPool, firstQuery, queryCount, dataSize, pData, stride, flags);
}

VkResult vkGetSemaphoreCounterValue(VkDevice device, VkSemaphore semaphore, uint64_t* pValue){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkGetSemaphoreCounterValue) return (VkResult)(-3);
    return pfn_vkGetSemaphoreCounterValue(device, semaphore, pValue);
}

VkResult vkInvalidateMappedMemoryRanges(VkDevice device, uint32_t memoryRangeCount, const VkMappedMemoryRange* pMemoryRanges){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkInvalidateMappedMemoryRanges) return (VkResult)(-3);
    return pfn_vkInvalidateMappedMemoryRanges(device, memoryRangeCount, pMemoryRanges);
}

VkResult vkMapMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size, VkMemoryMapFlags flags, void** ppData){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkMapMemory) return (VkResult)(-3);
    return pfn_vkMapMemory(device, memory, offset, size, flags, ppData);
}

VkResult vkMergePipelineCaches(VkDevice device, VkPipelineCache dstCache, uint32_t srcCacheCount, const VkPipelineCache* pSrcCaches){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkMergePipelineCaches) return (VkResult)(-3);
    return pfn_vkMergePipelineCaches(device, dstCache, srcCacheCount, pSrcCaches);
}

VkResult vkQueueSubmit(VkQueue queue, uint32_t submitCount, const VkSubmitInfo* pSubmits, VkFence fence){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkQueueSubmit) return (VkResult)(-3);
    return pfn_vkQueueSubmit(queue, submitCount, pSubmits, fence);
}

VkResult vkResetCommandBuffer(VkCommandBuffer commandBuffer, VkCommandBufferResetFlags flags){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkResetCommandBuffer) return (VkResult)(-3);
    return pfn_vkResetCommandBuffer(commandBuffer, flags);
}

VkResult vkResetDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, VkDescriptorPoolResetFlags flags){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkResetDescriptorPool) return (VkResult)(-3);
    return pfn_vkResetDescriptorPool(device, descriptorPool, flags);
}

VkResult vkResetFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkResetFences) return (VkResult)(-3);
    return pfn_vkResetFences(device, fenceCount, pFences);
}

VkResult vkSignalSemaphore(VkDevice device, const VkSemaphoreSignalInfo* pSignalInfo){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkSignalSemaphore) return (VkResult)(-3);
    return pfn_vkSignalSemaphore(device, pSignalInfo);
}

void vkUnmapMemory(VkDevice device, VkDeviceMemory memory){
    if(!pfn_vkUnmapMemory) return;
    pfn_vkUnmapMemory(device, memory);
}

void vkUpdateDescriptorSets(VkDevice device, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const VkCopyDescriptorSet* pDescriptorCopies){
    if(!pfn_vkUpdateDescriptorSets) return;
    pfn_vkUpdateDescriptorSets(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies);
}

VkResult vkWaitForFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences, VkBool32 waitAll, uint64_t timeout){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkWaitForFences) return (VkResult)(-3);
    return pfn_vkWaitForFences(device, fenceCount, pFences, waitAll, timeout);
}

VkResult vkWaitSemaphores(VkDevice device, const VkSemaphoreWaitInfo* pWaitInfo, uint64_t timeout){
    if(g_load_status == 0) bv_vk_load(NULL);
    if(!pfn_vkWaitSemaphores) return (VkResult)(-3);
    return pfn_vkWaitSemaphores(device, pWaitInfo, timeout);
}

