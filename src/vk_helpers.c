#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/* Pointer conversion helpers (return 0 for empty slices). */
uint64_t bv_slice_ptr(const uint8_t *p, size_t n) {
    if (n == 0 || p == NULL) return 0;
    return (uint64_t)(uintptr_t)p;
}

uint64_t bv_mut_slice_ptr(uint8_t *p, size_t n) {
    if (n == 0 || p == NULL) return 0;
    return (uint64_t)(uintptr_t)p;
}

uint64_t bv_u32_slice_ptr(const uint32_t *p, size_t n) {
    if (n == 0 || p == NULL) return 0;
    return (uint64_t)(uintptr_t)p;
}

/* Bounds-checked integer read/write helpers. */
uint32_t bv_read_u32(const uint8_t *p, size_t n, uint64_t off) {
    if (p == NULL || off > n || sizeof(uint32_t) > n - off) return 0;
    uint32_t v = 0;
    memcpy(&v, p + off, sizeof(v));
    return v;
}

uint64_t bv_read_u64(const uint8_t *p, size_t n, uint64_t off) {
    if (p == NULL || off > n || sizeof(uint64_t) > n - off) return 0;
    uint64_t v = 0;
    memcpy(&v, p + off, sizeof(v));
    return v;
}

float bv_read_f32(const uint8_t *p, size_t n, uint64_t off) {
    if (p == NULL || off > n || sizeof(float) > n - off) return 0.0f;
    float v = 0.0f;
    memcpy(&v, p + off, sizeof(v));
    return v;
}

void bv_write_u32(uint8_t *p, size_t n, uint64_t off, uint32_t v) {
    if (p == NULL || off > n || sizeof(uint32_t) > n - off) return;
    memcpy(p + off, &v, sizeof(v));
}

void bv_write_u64(uint8_t *p, size_t n, uint64_t off, uint64_t v) {
    if (p == NULL || off > n || sizeof(uint64_t) > n - off) return;
    memcpy(p + off, &v, sizeof(v));
}

void bv_write_f32(uint8_t *p, size_t n, uint64_t off, float v) {
    if (p == NULL || off > n || sizeof(float) > n - off) return;
    memcpy(p + off, &v, sizeof(v));
}

/* Raw memory copy helpers with bounds guards. */
void bv_memcpy(uint8_t *dst, size_t dst_n, const uint8_t *src, size_t src_n) {
    if (dst == NULL || src == NULL) return;
    size_t n = dst_n < src_n ? dst_n : src_n;
    if (n > 0) memcpy(dst, src, n);
}

void bv_memcpy_from_u64(uint8_t *dst, size_t dst_n, uint64_t src_addr, uint64_t n) {
    if (dst == NULL || src_addr == 0) return;
    size_t copy_n = (size_t)n <= dst_n ? (size_t)n : dst_n;
    if (copy_n > 0) memcpy(dst, (const void *)(uintptr_t)src_addr, copy_n);
}

void bv_memcpy_to_u64(uint64_t dst_addr, const uint8_t *src, size_t src_n) {
    if (dst_addr == 0 || src == NULL || src_n == 0) return;
    memcpy((void *)(uintptr_t)dst_addr, src, src_n);
}

uint32_t bv_memcpy_to_u64_checked(uint64_t dst_addr, uint64_t dst_cap, const uint8_t *src, size_t src_n) {
    if (src_n == 0) return 1;
    if (dst_addr == 0 || src == NULL || (uint64_t)src_n > dst_cap) return 0;
    memcpy((void *)(uintptr_t)dst_addr, src, src_n);
    return 1;
}

/* Typed slice copy helpers for AI/ML and GPGPU buffers (with overflow guards). */
void bv_memcpy_i8_to_u64(uint64_t dst_addr, const int8_t *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(int8_t));
}

void bv_memcpy_i8_from_u64(int8_t *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(int8_t));
}

void bv_memcpy_u16_to_u64(uint64_t dst_addr, const uint16_t *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0 || n > SIZE_MAX / sizeof(uint16_t)) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(uint16_t));
}

void bv_memcpy_u16_from_u64(uint16_t *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0 || n > SIZE_MAX / sizeof(uint16_t)) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(uint16_t));
}

void bv_memcpy_i16_to_u64(uint64_t dst_addr, const int16_t *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0 || n > SIZE_MAX / sizeof(int16_t)) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(int16_t));
}

void bv_memcpy_i16_from_u64(int16_t *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0 || n > SIZE_MAX / sizeof(int16_t)) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(int16_t));
}

void bv_memcpy_i32_to_u64(uint64_t dst_addr, const int32_t *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0 || n > SIZE_MAX / sizeof(int32_t)) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(int32_t));
}

void bv_memcpy_i32_from_u64(int32_t *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0 || n > SIZE_MAX / sizeof(int32_t)) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(int32_t));
}

void bv_memcpy_u32_to_u64(uint64_t dst_addr, const uint32_t *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0 || n > SIZE_MAX / sizeof(uint32_t)) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(uint32_t));
}

void bv_memcpy_u32_from_u64(uint32_t *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0 || n > SIZE_MAX / sizeof(uint32_t)) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(uint32_t));
}

void bv_memcpy_i64_to_u64(uint64_t dst_addr, const int64_t *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0 || n > SIZE_MAX / sizeof(int64_t)) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(int64_t));
}

void bv_memcpy_i64_from_u64(int64_t *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0 || n > SIZE_MAX / sizeof(int64_t)) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(int64_t));
}

void bv_memcpy_u64_to_u64(uint64_t dst_addr, const uint64_t *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0 || n > SIZE_MAX / sizeof(uint64_t)) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(uint64_t));
}

void bv_memcpy_u64_from_u64(uint64_t *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0 || n > SIZE_MAX / sizeof(uint64_t)) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(uint64_t));
}

void bv_memcpy_f32_to_u64(uint64_t dst_addr, const float *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0 || n > SIZE_MAX / sizeof(float)) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(float));
}

void bv_memcpy_f32_from_u64(float *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0 || n > SIZE_MAX / sizeof(float)) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(float));
}

void bv_memcpy_f64_to_u64(uint64_t dst_addr, const double *src, size_t n) {
    if (dst_addr == 0 || src == NULL || n == 0 || n > SIZE_MAX / sizeof(double)) return;
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(double));
}

void bv_memcpy_f64_from_u64(double *dst, size_t n, uint64_t src_addr) {
    if (dst == NULL || src_addr == 0 || n == 0 || n > SIZE_MAX / sizeof(double)) return;
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(double));
}

/* C-string comparison helper for Vulkan extension / layer property arrays. */
uint32_t bv_cstr_eq_at(const uint8_t *buf, size_t buf_n, uint64_t off, const uint8_t *needle, size_t needle_n) {
    if (buf == NULL || needle == NULL || off >= buf_n) return 0;
    size_t max_len = buf_n - off;
    if (needle_n >= max_len) return 0;
    if (memcmp(buf + off, needle, needle_n) != 0) return 0;
    return buf[off + needle_n] == 0 ? 1 : 0;
}

uint32_t bv_cstr_len_at(const uint8_t *buf, size_t buf_n, uint64_t off, uint64_t max_scan) {
    if (buf == NULL || off >= buf_n) return 0;
    size_t limit = buf_n - off;
    if (max_scan < limit) limit = (size_t)max_scan;
    size_t i = 0;
    while (i < limit && buf[off + i] != 0) i++;
    return (uint32_t)i;
}

/*
 * Standard Vulkan 1.0 VkPhysicalDeviceLimits & VkPhysicalDeviceProperties layout
 * without requiring <vulkan/vulkan.h>.
 */
typedef struct BvPhysicalDeviceLimits {
    uint32_t maxImageDimension1D;
    uint32_t maxImageDimension2D;
    uint32_t maxImageDimension3D;
    uint32_t maxImageDimensionCube;
    uint32_t maxImageArrayLayers;
    uint32_t maxTexelBufferElements;
    uint32_t maxUniformBufferRange;
    uint32_t maxStorageBufferRange;
    uint32_t maxPushConstantsSize;
    uint32_t maxMemoryAllocationCount;
    uint32_t maxSamplerAllocationCount;
    uint64_t bufferImageGranularity;
    uint64_t sparseAddressSpaceSize;
    uint32_t maxBoundDescriptorSets;
    uint32_t maxPerStageDescriptorSamplers;
    uint32_t maxPerStageDescriptorUniformBuffers;
    uint32_t maxPerStageDescriptorStorageBuffers;
    uint32_t maxPerStageDescriptorSampledImages;
    uint32_t maxPerStageDescriptorStorageImages;
    uint32_t maxPerStageDescriptorInputAttachments;
    uint32_t maxPerStageResources;
    uint32_t maxDescriptorSetSamplers;
    uint32_t maxDescriptorSetUniformBuffers;
    uint32_t maxDescriptorSetUniformBuffersDynamic;
    uint32_t maxDescriptorSetStorageBuffers;
    uint32_t maxDescriptorSetStorageBuffersDynamic;
    uint32_t maxDescriptorSetSampledImages;
    uint32_t maxDescriptorSetStorageImages;
    uint32_t maxDescriptorSetInputAttachments;
    uint32_t maxVertexInputAttributes;
    uint32_t maxVertexInputBindings;
    uint32_t maxVertexInputAttributeOffset;
    uint32_t maxVertexInputBindingStride;
    uint32_t maxVertexOutputComponents;
    uint32_t maxTessellationGenerationLevel;
    uint32_t maxTessellationPatchSize;
    uint32_t maxTessellationControlPerVertexInputComponents;
    uint32_t maxTessellationControlPerVertexOutputComponents;
    uint32_t maxTessellationControlPerPatchOutputComponents;
    uint32_t maxTessellationControlTotalOutputComponents;
    uint32_t maxTessellationEvaluationInputComponents;
    uint32_t maxTessellationEvaluationOutputComponents;
    uint32_t maxGeometryShaderInvocations;
    uint32_t maxGeometryInputComponents;
    uint32_t maxGeometryOutputComponents;
    uint32_t maxGeometryOutputVertices;
    uint32_t maxGeometryTotalOutputComponents;
    uint32_t maxFragmentInputComponents;
    uint32_t maxFragmentOutputAttachments;
    uint32_t maxFragmentDualSrcAttachments;
    uint32_t maxFragmentCombinedOutputResources;
    uint32_t maxComputeSharedMemorySize;
    uint32_t maxComputeWorkGroupCount[3];
    uint32_t maxComputeWorkGroupInvocations;
    uint32_t maxComputeWorkGroupSize[3];
    uint32_t subPixelPrecisionBits;
    uint32_t subTexelPrecisionBits;
    uint32_t mipmapPrecisionBits;
    uint32_t maxDrawIndexedIndexValue;
    uint32_t maxDrawIndirectCount;
    float    maxSamplerLodBias;
    float    maxSamplerAnisotropy;
    uint32_t maxViewports;
    uint32_t maxViewportDimensions[2];
    float    viewportBoundsRange[2];
    uint32_t viewportSubPixelBits;
    size_t   minMemoryMapAlignment;
    uint64_t minTexelBufferOffsetAlignment;
    uint64_t minUniformBufferOffsetAlignment;
    uint64_t minStorageBufferOffsetAlignment;
    int32_t  minTexelOffset;
    uint32_t maxTexelOffset;
    int32_t  minTexelGatherOffset;
    uint32_t maxTexelGatherOffset;
    float    minInterpolationOffset;
    float    maxInterpolationOffset;
    uint32_t subPixelInterpolationOffsetBits;
    uint32_t maxFramebufferWidth;
    uint32_t maxFramebufferHeight;
    uint32_t maxFramebufferLayers;
    uint32_t framebufferColorSampleCounts;
    uint32_t framebufferDepthSampleCounts;
    uint32_t framebufferStencilSampleCounts;
    uint32_t framebufferNoAttachmentsSampleCounts;
    uint32_t maxColorAttachments;
    uint32_t sampledImageColorSampleCounts;
    uint32_t sampledImageIntegerSampleCounts;
    uint32_t sampledImageDepthSampleCounts;
    uint32_t sampledImageStencilSampleCounts;
    uint32_t storageImageSampleCounts;
    uint32_t maxSampleMaskWords;
    uint32_t timestampComputeAndGraphics;
    float    timestampPeriod;
    uint32_t maxClipDistances;
    uint32_t maxCullDistances;
    uint32_t maxCombinedClipAndCullDistances;
    uint32_t discreteQueuePriorities;
    float    pointSizeRange[2];
    float    lineWidthRange[2];
    float    pointSizeGranularity;
    float    lineWidthGranularity;
    uint32_t strictLines;
    uint32_t standardSampleLocations;
    uint64_t optimalBufferCopyOffsetAlignment;
    uint64_t optimalBufferCopyRowPitchAlignment;
    uint64_t nonCoherentAtomSize;
} BvPhysicalDeviceLimits;

typedef struct BvPhysicalDeviceSparseProperties {
    uint32_t residencyStandard2DBlockShape;
    uint32_t residencyStandard2DMultisampleBlockShape;
    uint32_t residencyStandard3DBlockShape;
    uint32_t residencyAlignedMipSize;
    uint32_t residencyNonResidentStrict;
} BvPhysicalDeviceSparseProperties;

typedef struct BvPhysicalDeviceProperties {
    uint32_t apiVersion;
    uint32_t driverVersion;
    uint32_t vendorID;
    uint32_t deviceID;
    uint32_t deviceType;
    char     deviceName[256];
    uint8_t  pipelineCacheUUID[16];
    BvPhysicalDeviceLimits limits;
    BvPhysicalDeviceSparseProperties sparseProperties;
} BvPhysicalDeviceProperties;

uint64_t bv_pd_props_size(void) {
    return (uint64_t)sizeof(BvPhysicalDeviceProperties);
}

uint32_t bv_pd_api_version(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->apiVersion;
}

uint32_t bv_pd_driver_version(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->driverVersion;
}

uint32_t bv_pd_vendor_id(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->vendorID;
}

uint32_t bv_pd_device_id(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->deviceID;
}

uint32_t bv_pd_device_type(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->deviceType;
}

uint32_t bv_pd_max_uniform_buffer_range(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.maxUniformBufferRange;
}

uint32_t bv_pd_max_storage_buffer_range(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.maxStorageBufferRange;
}

uint32_t bv_pd_max_push_constants_size(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.maxPushConstantsSize;
}

uint32_t bv_pd_max_memory_allocation_count(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.maxMemoryAllocationCount;
}

uint32_t bv_pd_max_compute_shared_mem(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.maxComputeSharedMemorySize;
}

uint32_t bv_pd_max_wg_count(const uint8_t *p, size_t n, uint32_t axis) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties) || axis > 2) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.maxComputeWorkGroupCount[axis];
}

uint32_t bv_pd_max_wg_invocations(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.maxComputeWorkGroupInvocations;
}

uint32_t bv_pd_max_wg_size(const uint8_t *p, size_t n, uint32_t axis) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties) || axis > 2) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.maxComputeWorkGroupSize[axis];
}

uint64_t bv_pd_min_ubo_align(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.minUniformBufferOffsetAlignment;
}

uint64_t bv_pd_min_ssbo_align(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.minStorageBufferOffsetAlignment;
}

float bv_pd_timestamp_period(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0.0f;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.timestampPeriod;
}

uint64_t bv_pd_non_coherent_atom_size(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceProperties)) return 0;
    const BvPhysicalDeviceProperties *pr = (const BvPhysicalDeviceProperties *)p;
    return pr->limits.nonCoherentAtomSize;
}

/*
 * Header-free VkPhysicalDeviceMemoryProperties & VkPhysicalDeviceMemoryBudgetPropertiesEXT
 * extractors (no <vulkan/vulkan.h> dependency).
 */
typedef struct BvMemoryType {
    uint32_t propertyFlags;
    uint32_t heapIndex;
} BvMemoryType;

typedef struct BvMemoryHeap {
    uint64_t size;
    uint32_t flags;
    uint32_t _pad;
} BvMemoryHeap;

typedef struct BvPhysicalDeviceMemoryProperties {
    uint32_t     memoryTypeCount;
    BvMemoryType memoryTypes[32];
    uint32_t     memoryHeapCount;
    BvMemoryHeap memoryHeaps[16];
} BvPhysicalDeviceMemoryProperties;

uint64_t bv_mem_props_size(void) {
    return (uint64_t)sizeof(BvPhysicalDeviceMemoryProperties);
}

uint32_t bv_mem_heap_count(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceMemoryProperties)) return 0;
    const BvPhysicalDeviceMemoryProperties *mp = (const BvPhysicalDeviceMemoryProperties *)p;
    return mp->memoryHeapCount;
}

uint64_t bv_mem_heap_size(const uint8_t *p, size_t n, uint32_t idx) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceMemoryProperties) || idx >= 16) return 0;
    const BvPhysicalDeviceMemoryProperties *mp = (const BvPhysicalDeviceMemoryProperties *)p;
    if (idx >= mp->memoryHeapCount) return 0;
    return mp->memoryHeaps[idx].size;
}

uint32_t bv_mem_heap_flags(const uint8_t *p, size_t n, uint32_t idx) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceMemoryProperties) || idx >= 16) return 0;
    const BvPhysicalDeviceMemoryProperties *mp = (const BvPhysicalDeviceMemoryProperties *)p;
    if (idx >= mp->memoryHeapCount) return 0;
    return mp->memoryHeaps[idx].flags;
}

uint32_t bv_mem_type_count(const uint8_t *p, size_t n) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceMemoryProperties)) return 0;
    const BvPhysicalDeviceMemoryProperties *mp = (const BvPhysicalDeviceMemoryProperties *)p;
    return mp->memoryTypeCount;
}

uint32_t bv_mem_type_flags(const uint8_t *p, size_t n, uint32_t idx) {
    if (p == NULL || n < sizeof(BvPhysicalDeviceMemoryProperties) || idx >= 32) return 0;
    const BvPhysicalDeviceMemoryProperties *mp = (const BvPhysicalDeviceMemoryProperties *)p;
    if (idx >= mp->memoryTypeCount) return 0;
    return mp->memoryTypes[idx].propertyFlags;
}

/*
 * Thread-safe ring buffer for VK_EXT_debug_utils validation messages.
 * Avoids invoking Blood closures from arbitrary Vulkan driver threads.
 */
#define BV_DEBUG_RING_CAP 64
#define BV_DEBUG_MSG_MAX 512

typedef struct BvDebugMsg {
    uint32_t severity;
    uint32_t type;
    uint32_t len;
    char     text[BV_DEBUG_MSG_MAX];
} BvDebugMsg;

static BvDebugMsg g_bv_debug_ring[BV_DEBUG_RING_CAP];
static volatile uint32_t g_bv_debug_count = 0;
static volatile uint32_t g_bv_debug_errors = 0;

typedef struct BvDebugUtilsMessengerCallbackDataEXT {
    int32_t     sType;
    const void *pNext;
    uint32_t    flags;
    const char *pMessageIdName;
    int32_t     messageIdNumber;
    const char *pMessage;
} BvDebugUtilsMessengerCallbackDataEXT;

static uint32_t bv_debug_messenger_callback(
    uint32_t severity,
    uint32_t message_types,
    const BvDebugUtilsMessengerCallbackDataEXT *data,
    void *user_data
) {
    (void)user_data;
    if (severity & 0x00001000u) { /* VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT */
        __atomic_fetch_add(&g_bv_debug_errors, 1u, __ATOMIC_RELAXED);
        const char *msg = (data != NULL && data->pMessage != NULL) ? data->pMessage : "(null)";
        fprintf(stderr, "[VK_VALIDATION] severity=0x%x type=0x%x msg=%s\n",
            (unsigned)severity, (unsigned)message_types, msg);
        fflush(stderr);
        const char *log_path = getenv("BV_VK_VALIDATION_LOG");
        if (log_path != NULL && log_path[0] != '\0') {
            FILE *lf = fopen(log_path, "a");
            if (lf != NULL) {
                fprintf(lf, "[VK_VALIDATION] severity=0x%x type=0x%x msg=%s\n",
                    (unsigned)severity, (unsigned)message_types, msg);
                fclose(lf);
            }
        }
    }
    uint32_t idx = __atomic_fetch_add(&g_bv_debug_count, 1u, __ATOMIC_RELAXED);
    uint32_t slot = idx % BV_DEBUG_RING_CAP;
    g_bv_debug_ring[slot].severity = severity;
    g_bv_debug_ring[slot].type = message_types;
    if (data != NULL && data->pMessage != NULL) {
        size_t len = strlen(data->pMessage);
        if (len >= BV_DEBUG_MSG_MAX) len = BV_DEBUG_MSG_MAX - 1;
        memcpy(g_bv_debug_ring[slot].text, data->pMessage, len);
        g_bv_debug_ring[slot].text[len] = '\0';
        g_bv_debug_ring[slot].len = (uint32_t)len;
    } else {
        g_bv_debug_ring[slot].text[0] = '\0';
        g_bv_debug_ring[slot].len = 0;
    }
    return 0; /* VK_FALSE */
}

uint64_t bv_debug_callback_fn_ptr(void) {
    return (uint64_t)(uintptr_t)&bv_debug_messenger_callback;
}

uint32_t bv_debug_msg_count(void) {
    uint32_t c = __atomic_load_n(&g_bv_debug_count, __ATOMIC_RELAXED);
    return c < BV_DEBUG_RING_CAP ? c : BV_DEBUG_RING_CAP;
}

uint32_t bv_debug_error_count(void) {
    return __atomic_load_n(&g_bv_debug_errors, __ATOMIC_RELAXED);
}

void bv_debug_msg_clear(void) {
    __atomic_store_n(&g_bv_debug_count, 0u, __ATOMIC_RELAXED);
    __atomic_store_n(&g_bv_debug_errors, 0u, __ATOMIC_RELAXED);
}

uint32_t bv_debug_msg_severity(uint32_t idx) {
    if (idx >= bv_debug_msg_count()) return 0;
    return g_bv_debug_ring[idx % BV_DEBUG_RING_CAP].severity;
}

uint32_t bv_debug_msg_type(uint32_t idx) {
    if (idx >= bv_debug_msg_count()) return 0;
    return g_bv_debug_ring[idx % BV_DEBUG_RING_CAP].type;
}

uint32_t bv_debug_msg_copy(uint32_t idx, uint8_t *dst, size_t dst_n) {
    if (dst == NULL || dst_n == 0 || idx >= bv_debug_msg_count()) return 0;
    const BvDebugMsg *m = &g_bv_debug_ring[idx % BV_DEBUG_RING_CAP];
    uint32_t copy_n = m->len < (uint32_t)dst_n ? m->len : (uint32_t)dst_n;
    if (copy_n > 0) memcpy(dst, m->text, copy_n);
    return copy_n;
}

/* Read VkPhysicalDeviceMaintenance3Properties::maxMemoryAllocationSize via vkGetPhysicalDeviceProperties2
 * without depending on vulkan.h. Layout: VkPhysicalDeviceProperties2 (sType=1000059001, pNext at +8,
 * properties at +16 of 824 bytes) -> VkPhysicalDeviceMaintenance3Properties (sType=1000168000,
 * maxMemoryAllocationSize at +24).
 */
uint64_t bv_pd_max_mem_alloc_size(uint64_t fp, uint64_t pd) {
    if (!fp) return 0;
    uint8_t buf[840 + 32];
    memset(buf, 0, sizeof(buf));
    uint32_t st = 1000059001u;
    memcpy(buf, &st, 4);
    uint64_t m3_off = 840;
    uint8_t *m3 = buf + m3_off;
    memcpy(buf + 8, &m3, 8);
    uint32_t m3_st = 1000168000u;
    memcpy(m3, &m3_st, 4);
    void (*get_props2)(uint64_t, uint64_t, uint8_t *) = (void (*)(uint64_t, uint64_t, uint8_t *))(uintptr_t)fp;
    get_props2(pd, (uint64_t)(uintptr_t)buf, buf);
    uint64_t max_alloc = 0;
    memcpy(&max_alloc, m3 + 24, 8);
    return max_alloc;
}

void bv_fill_pattern(uint8_t *dst, size_t n) {
    for (uint64_t i = 0; i < n; i++) dst[i] = (uint8_t)((i * 131u + 7u) & 0xFFu);
}

uint32_t bv_bytes_equal(const uint8_t *a, size_t a_n, const uint8_t *b, size_t b_n) {
    return (a_n == b_n && memcmp(a, b, a_n) == 0) ? 1u : 0u;
}

uint64_t bv_bytes_first_diff(const uint8_t *a, size_t a_n, const uint8_t *b, size_t b_n) {
    size_t n = a_n < b_n ? a_n : b_n;
    for (size_t i = 0; i < n; i++) if (a[i] != b[i]) return (uint64_t)i;
    return (uint64_t)n;
}

uint64_t bv_xorshift64(uint64_t state) {
    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;
    return state;
}

void bv_print_roundtrip(const uint8_t *label, size_t label_n, uint64_t size, uint32_t ok, uint64_t first_diff) {
    char lb[128];
    size_t n = label_n < sizeof(lb) - 1 ? label_n : sizeof(lb) - 1;
    if (label && n) memcpy(lb, label, n); else n = 0;
    lb[n] = 0;
    fprintf(stderr, "GATE4_ROUNDTRIP label=%s size=%llu ok=%u first_diff=%llu\\n",
        lb, (unsigned long long)size, ok, (unsigned long long)first_diff);
    fflush(stderr);
}

void bv_print_pool_result(const uint8_t *label, size_t label_n, uint64_t allocs, uint64_t frees, uint64_t overlaps) {
    char lb[128];
    size_t n = label_n < sizeof(lb) - 1 ? label_n : sizeof(lb) - 1;
    if (label && n) memcpy(lb, label, n); else n = 0;
    lb[n] = 0;
    fprintf(stderr, "GATE4_POOL label=%s allocs=%llu frees=%llu overlaps=%llu\\n",
        lb, (unsigned long long)allocs, (unsigned long long)frees, (unsigned long long)overlaps);
    fflush(stderr);
}

void bv_print_oom(const uint8_t *label, size_t label_n, uint64_t request, uint64_t max_alloc) {
    char lb[128];
    size_t n = label_n < sizeof(lb) - 1 ? label_n : sizeof(lb) - 1;
    if (label && n) memcpy(lb, label, n); else n = 0;
    lb[n] = 0;
    fprintf(stderr, "GATE4_OOM label=%s request=%llu max_alloc=%llu typed_error=OutOfDeviceMemory\n",
        lb, (unsigned long long)request, (unsigned long long)max_alloc);
    fflush(stderr);
}

void bv_print_kinds(const uint8_t *label, size_t label_n, uint64_t atom_size, uint64_t ssbo_align) {
    char lb[128];
    size_t n = label_n < sizeof(lb) - 1 ? label_n : sizeof(lb) - 1;
    if (label && n) memcpy(lb, label, n); else n = 0;
    lb[n] = 0;
    fprintf(stderr, "GATE4_KINDS label=%s non_coherent_atom_size=%llu min_ssbo_align=%llu kinds=4 bounds=ok in_flight=ok\n",
        lb, (unsigned long long)atom_size, (unsigned long long)ssbo_align);
    fflush(stderr);
}

void bv_write_u32_le(uint8_t *dst, uint64_t off, uint32_t v) {
    dst[off] = (uint8_t)(v & 0xFFu);
    dst[off+1] = (uint8_t)((v >> 8) & 0xFFu);
    dst[off+2] = (uint8_t)((v >> 16) & 0xFFu);
    dst[off+3] = (uint8_t)((v >> 24) & 0xFFu);
}

uint32_t bv_read_u32_le(const uint8_t *src, uint64_t off) {
    return (uint32_t)src[off] | ((uint32_t)src[off+1] << 8) | ((uint32_t)src[off+2] << 16) | ((uint32_t)src[off+3] << 24);
}

void bv_print_vecadd_ok(const uint8_t *label, size_t label_n, uint64_t n) {
    char lb[128]; size_t ln = label_n < sizeof(lb)-1 ? label_n : sizeof(lb)-1;
    if (label && ln) memcpy(lb, label, ln); else ln = 0; lb[ln] = 0;
    fprintf(stderr, "GATE5_VECADD label=%s elements=%llu result=OK\n", lb, (unsigned long long)n);
    fflush(stderr);
}

void bv_print_vecadd_mismatch(const uint8_t *label, size_t label_n, uint64_t idx, uint32_t got, uint32_t exp) {
    char lb[128]; size_t ln = label_n < sizeof(lb)-1 ? label_n : sizeof(lb)-1;
    if (label && ln) memcpy(lb, label, ln); else ln = 0; lb[ln] = 0;
    fprintf(stderr, "GATE5_VECADD label=%s mismatch at index=%llu got=%u expected=%u\n", lb, (unsigned long long)idx, got, exp);
    fflush(stderr);
}

void bv_print_skip(const uint8_t *label, size_t label_n, const uint8_t *reason, size_t reason_n) {
    char lb[128];
    size_t ln = label_n < sizeof(lb) - 1 ? label_n : sizeof(lb) - 1;
    if (label && ln) memcpy(lb, label, ln); else ln = 0;
    lb[ln] = 0;
    char rb[128]; size_t rn = reason_n < sizeof(rb)-1 ? reason_n : sizeof(rb)-1; if (reason && rn) memcpy(rb, reason, rn); else rn=0; rb[rn]=0;
    fprintf(stderr, "GATE6_SKIP label=%s reason=%s\n", lb, rb);
    fflush(stderr);
}

void bv_print_bench(const uint8_t *label, size_t label_n, const uint8_t *j1, size_t j1n, const uint8_t *j2, size_t j2n) {
    char lb[128];
    size_t ln = label_n < sizeof(lb)-1 ? label_n : sizeof(lb)-1;
    if (label && ln) memcpy(lb, label, ln); else ln = 0; lb[ln] = 0;
    fprintf(stderr, "GATE8_BENCH label=%s json1=%.*s json2=%.*s\n", lb, (int)j1n, j1 ? (const char*)j1 : "", (int)j2n, j2 ? (const char*)j2 : "");
    fflush(stderr);
}
void bv_leak_bytes(uint64_t n) {
    /* Intentional leak for gate3 negative control only. */
    void *p = malloc((size_t)n);
    if (p) memset(p, 0xA5, (size_t)n);
    /* leak: no free */
}

void bv_print_rss(int64_t r0, int64_t r1, int64_t r2) {
    char buf[256];
    snprintf(buf, sizeof(buf), "BLOOD_RSS0_KB=%lld\nBLOOD_RSS1_KB=%lld\nBLOOD_RSS2_KB=%lld\nBLOOD_DELTA_KB=%lld\n",
        (long long)r0,(long long)r1,(long long)r2,(long long)(r2-r1));
    fprintf(stderr, "%s", buf);
    fflush(stderr);
    fprintf(stdout, "%s", buf);
    fflush(stdout);
    FILE *f = fopen("/tmp/gate3_blood_rss.txt", "w");
    if (f) { fputs(buf, f); fclose(f); }
}

int64_t bv_vmrss_kb(void) {
    FILE *f = fopen("/proc/self/status", "r");
    if (!f) return -1;
    char line[256];
    long v = -1;
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "VmRSS:", 6) == 0) { v = strtol(line + 6, NULL, 10); break; }
    }
    fclose(f);
    return (int64_t)v;
}

uint32_t bv_bytes_contains(const uint8_t *hay, size_t hay_n, const uint8_t *needle, size_t needle_n) {
    if (needle_n == 0) return 1;
    if (needle_n > hay_n) return 0;
    for (size_t i = 0; i + needle_n <= hay_n; i++) {
        if (memcmp(hay + i, needle, needle_n) == 0) return 1;
    }
    return 0;
}

void bv_debug_print_all(void) {
    uint32_t n = bv_debug_msg_count();
    for (uint32_t i = 0; i < n; i++) {
        const BvDebugMsg *m = &g_bv_debug_ring[i % BV_DEBUG_RING_CAP];
        fprintf(stderr, "[VK_VALIDATION_RING] idx=%u sev=0x%x type=0x%x len=%u msg=%s\n",
            (unsigned)i, (unsigned)m->severity, (unsigned)m->type, (unsigned)m->len, m->text);
    }
    fflush(stderr);
}

/*
 * C function-pointer trampolines for dynamically loaded Vulkan extension functions
 * (resolved via vkGetInstanceProcAddr / vkGetDeviceProcAddr).
 */
typedef int32_t (*BvPfnCreateDebugUtilsMessengerEXT)(uint64_t, const void *, const void *, uint64_t *);
typedef void    (*BvPfnDestroyDebugUtilsMessengerEXT)(uint64_t, uint64_t, const void *);
typedef int32_t (*BvPfnSetDebugUtilsObjectNameEXT)(uint64_t, const void *);
typedef void    (*BvPfnCmdBeginDebugUtilsLabelEXT)(uint64_t, const void *);
typedef void    (*BvPfnCmdEndDebugUtilsLabelEXT)(uint64_t);
typedef void    (*BvPfnCmdPushDescriptorSetKHR)(uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, const void *);
typedef int32_t (*BvPfnGetPDCoopMatPropsKHR)(uint64_t, uint32_t *, void *);
typedef int32_t (*BvPfnGetDeviceFaultInfoEXT)(uint64_t, void *, void *);

int32_t bv_vk_create_debug_messenger(uint64_t fp, uint64_t instance, uint64_t create_info_ptr, uint64_t *out_messenger) {
    if (fp == 0 || out_messenger == NULL) return -1;
    BvPfnCreateDebugUtilsMessengerEXT fn = (BvPfnCreateDebugUtilsMessengerEXT)(uintptr_t)fp;
    return fn(instance, (const void *)(uintptr_t)create_info_ptr, NULL, out_messenger);
}

void bv_vk_destroy_debug_messenger(uint64_t fp, uint64_t instance, uint64_t messenger) {
    if (fp == 0 || messenger == 0) return;
    BvPfnDestroyDebugUtilsMessengerEXT fn = (BvPfnDestroyDebugUtilsMessengerEXT)(uintptr_t)fp;
    fn(instance, messenger, NULL);
}

int32_t bv_vk_set_object_name(uint64_t fp, uint64_t device, uint64_t name_info_ptr) {
    if (fp == 0) return 0;
    BvPfnSetDebugUtilsObjectNameEXT fn = (BvPfnSetDebugUtilsObjectNameEXT)(uintptr_t)fp;
    return fn(device, (const void *)(uintptr_t)name_info_ptr);
}

void bv_vk_cmd_begin_label(uint64_t fp, uint64_t cmd, uint64_t label_info_ptr) {
    if (fp == 0) return;
    BvPfnCmdBeginDebugUtilsLabelEXT fn = (BvPfnCmdBeginDebugUtilsLabelEXT)(uintptr_t)fp;
    fn(cmd, (const void *)(uintptr_t)label_info_ptr);
}

void bv_vk_cmd_end_label(uint64_t fp, uint64_t cmd) {
    if (fp == 0) return;
    BvPfnCmdEndDebugUtilsLabelEXT fn = (BvPfnCmdEndDebugUtilsLabelEXT)(uintptr_t)fp;
    fn(cmd);
}

void bv_vk_cmd_push_descriptor_set(uint64_t fp, uint64_t cmd, uint32_t bind_point, uint64_t layout, uint32_t set, uint32_t write_count, uint64_t writes_ptr) {
    if (fp == 0) return;
    BvPfnCmdPushDescriptorSetKHR fn = (BvPfnCmdPushDescriptorSetKHR)(uintptr_t)fp;
    fn(cmd, bind_point, layout, set, write_count, (const void *)(uintptr_t)writes_ptr);
}

int32_t bv_vk_get_coop_mat_props(uint64_t fp, uint64_t pd, uint32_t *count, uint64_t props_ptr) {
    if (fp == 0 || count == NULL) return -7; /* VK_ERROR_EXTENSION_NOT_PRESENT */
    BvPfnGetPDCoopMatPropsKHR fn = (BvPfnGetPDCoopMatPropsKHR)(uintptr_t)fp;
    return fn(pd, count, (void *)(uintptr_t)props_ptr);
}

int32_t bv_vk_get_device_fault_info(uint64_t fp, uint64_t device, uint64_t counts_ptr, uint64_t info_ptr) {
    if (fp == 0) return -7;
    BvPfnGetDeviceFaultInfoEXT fn = (BvPfnGetDeviceFaultInfoEXT)(uintptr_t)fp;
    return fn(device, (void *)(uintptr_t)counts_ptr, (void *)(uintptr_t)info_ptr);
}

/*
 * Cross-platform C11 ABI layout assertions for all manually serialized Vulkan structs.
 * Guarantees byte-offset invariants match the Vulkan C ABI on 64-bit LP64 / LLP64 targets.
 */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
typedef struct BvApplicationInfo {
    int32_t     sType;
    const void *pNext;
    const char *pApplicationName;
    uint32_t    applicationVersion;
    const char *pEngineName;
    uint32_t    engineVersion;
    uint32_t    apiVersion;
} BvApplicationInfo;

typedef struct BvWriteDescriptorSet {
    int32_t     sType;
    const void *pNext;
    uint64_t    dstSet;
    uint32_t    dstBinding;
    uint32_t    dstArrayElement;
    uint32_t    descriptorCount;
    uint32_t    descriptorType;
    const void *pImageInfo;
    const void *pBufferInfo;
    const void *pTexelBufferView;
} BvWriteDescriptorSet;

typedef struct BvBufferMemoryBarrier {
    int32_t     sType;
    const void *pNext;
    uint32_t    srcAccessMask;
    uint32_t    dstAccessMask;
    uint32_t    srcQueueFamilyIndex;
    uint32_t    dstQueueFamilyIndex;
    uint64_t    buffer;
    uint64_t    offset;
    uint64_t    size;
} BvBufferMemoryBarrier;

typedef struct BvImageMemoryBarrier {
    int32_t     sType;
    const void *pNext;
    uint32_t    srcAccessMask;
    uint32_t    dstAccessMask;
    int32_t     oldLayout;
    int32_t     newLayout;
    uint32_t    srcQueueFamilyIndex;
    uint32_t    dstQueueFamilyIndex;
    uint64_t    image;
    uint32_t    aspectMask;
    uint32_t    baseMipLevel;
    uint32_t    levelCount;
    uint32_t    baseArrayLayer;
    uint32_t    layerCount;
} BvImageMemoryBarrier;

typedef struct BvMemoryBarrier2 {
    int32_t     sType;
    const void *pNext;
    uint64_t    srcStageMask;
    uint64_t    srcAccessMask;
    uint64_t    dstStageMask;
    uint64_t    dstAccessMask;
} BvMemoryBarrier2;

typedef struct BvCooperativeMatrixPropertiesKHR {
    int32_t     sType;
    void       *pNext;
    uint32_t    MSize;
    uint32_t    NSize;
    uint32_t    KSize;
    uint32_t    AType;
    uint32_t    BType;
    uint32_t    CType;
    uint32_t    ResultType;
    uint32_t    saturatingAccumulation;
    uint32_t    scope;
} BvCooperativeMatrixPropertiesKHR;

typedef struct BvTimelineSemaphoreSubmitInfo {
    int32_t        sType;
    const void    *pNext;
    uint32_t       waitSemaphoreValueCount;
    const uint64_t *pWaitSemaphoreValues;
    uint32_t       signalSemaphoreValueCount;
    const uint64_t *pSignalSemaphoreValues;
} BvTimelineSemaphoreSubmitInfo;

typedef struct BvDebugUtilsMessengerCreateInfoEXT {
    int32_t     sType;
    const void *pNext;
    uint32_t    flags;
    uint32_t    messageSeverity;
    uint32_t    messageType;
    void       *pfnUserCallback;
    void       *pUserData;
} BvDebugUtilsMessengerCreateInfoEXT;

typedef struct BvDebugUtilsObjectNameInfoEXT {
    int32_t     sType;
    const void *pNext;
    int32_t     objectType;
    uint64_t    objectHandle;
    const char *pObjectName;
} BvDebugUtilsObjectNameInfoEXT;

typedef struct BvDebugUtilsLabelEXT {
    int32_t     sType;
    const void *pNext;
    const char *pLabelName;
    float       color[4];
} BvDebugUtilsLabelEXT;

typedef struct BvPhysicalDeviceMemoryBudgetPropertiesEXT {
    int32_t  sType;
    void    *pNext;
    uint64_t heapBudget[16];
    uint64_t heapUsage[16];
} BvPhysicalDeviceMemoryBudgetPropertiesEXT;

typedef struct BvDeviceFaultCountsEXT {
    int32_t  sType;
    void    *pNext;
    uint32_t addressInfoCount;
    uint32_t vendorInfoCount;
    uint64_t vendorBinarySize;
} BvDeviceFaultCountsEXT;

typedef struct BvDeviceFaultInfoEXT {
    int32_t  sType;
    void    *pNext;
    char     description[256];
    void    *pAddressInfos;
    void    *pVendorInfos;
    void    *pVendorBinaryData;
} BvDeviceFaultInfoEXT;

_Static_assert(sizeof(void *) == 8, "blood-vk-compute expects 64-bit pointers");
_Static_assert(sizeof(BvPhysicalDeviceMemoryProperties) == 520, "VkPhysicalDeviceMemoryProperties size");
_Static_assert(offsetof(BvPhysicalDeviceMemoryProperties, memoryHeapCount) == 260, "memoryHeapCount offset");
_Static_assert(offsetof(BvPhysicalDeviceMemoryProperties, memoryHeaps) == 264, "memoryHeaps offset");
_Static_assert(sizeof(BvApplicationInfo) == 48, "VkApplicationInfo size");
_Static_assert(offsetof(BvApplicationInfo, apiVersion) == 44, "apiVersion offset");
_Static_assert(sizeof(BvWriteDescriptorSet) == 64, "VkWriteDescriptorSet size");
_Static_assert(offsetof(BvWriteDescriptorSet, pBufferInfo) == 48, "pBufferInfo offset");
_Static_assert(sizeof(BvBufferMemoryBarrier) == 56, "VkBufferMemoryBarrier size");
_Static_assert(sizeof(BvImageMemoryBarrier) == 72, "VkImageMemoryBarrier size");
_Static_assert(sizeof(BvMemoryBarrier2) == 48, "VkMemoryBarrier2 size");
_Static_assert(sizeof(BvCooperativeMatrixPropertiesKHR) == 56, "VkCooperativeMatrixPropertiesKHR size");
_Static_assert(sizeof(BvTimelineSemaphoreSubmitInfo) == 48, "VkTimelineSemaphoreSubmitInfo size");
_Static_assert(sizeof(BvDebugUtilsMessengerCreateInfoEXT) == 48, "VkDebugUtilsMessengerCreateInfoEXT size");
_Static_assert(sizeof(BvDebugUtilsObjectNameInfoEXT) == 40, "VkDebugUtilsObjectNameInfoEXT size");
_Static_assert(sizeof(BvDebugUtilsLabelEXT) == 40, "VkDebugUtilsLabelEXT size");
_Static_assert(sizeof(BvPhysicalDeviceMemoryBudgetPropertiesEXT) == 272, "VkPhysicalDeviceMemoryBudgetPropertiesEXT size");
_Static_assert(offsetof(BvPhysicalDeviceMemoryBudgetPropertiesEXT, heapBudget) == 16, "heapBudget offset");
_Static_assert(offsetof(BvPhysicalDeviceMemoryBudgetPropertiesEXT, heapUsage) == 144, "heapUsage offset");
_Static_assert(sizeof(BvDeviceFaultCountsEXT) == 32, "VkDeviceFaultCountsEXT size");
_Static_assert(sizeof(BvDeviceFaultInfoEXT) == 296, "VkDeviceFaultInfoEXT size");
_Static_assert(offsetof(BvDeviceFaultInfoEXT, description) == 16, "fault description offset");
#endif

/*
 * Live VK_EXT_memory_budget extractor helpers.
 */
uint64_t bv_mem_budget_props_size(void) {
    return 272;
}

void bv_mem_budget_init(uint8_t *p, size_t n, int32_t s_type) {
    if (p == NULL || n < 272) return;
    memset(p, 0, 272);
    memcpy(p, &s_type, sizeof(s_type));
}

uint64_t bv_mem_heap_budget(const uint8_t *p, size_t n, uint32_t idx) {
    if (p == NULL || n < 272 || idx >= 16) return 0;
    uint64_t v = 0;
    memcpy(&v, p + 16 + (size_t)idx * 8, sizeof(v));
    return v;
}

uint64_t bv_mem_heap_usage(const uint8_t *p, size_t n, uint32_t idx) {
    if (p == NULL || n < 272 || idx >= 16) return 0;
    uint64_t v = 0;
    memcpy(&v, p + 144 + (size_t)idx * 8, sizeof(v));
    return v;
}

/*
 * Header-free striped atomic spinlocks for external VkQueue synchronization.
 * Avoids OS-specific mutex headers (<pthread.h> / <windows.h>).
 */
#define BV_QUEUE_LOCK_STRIPES 64
static volatile uint8_t g_bv_queue_locks[BV_QUEUE_LOCK_STRIPES];

static size_t bv_handle_stripe(uint64_t handle) {
    return (size_t)(((handle >> 4) ^ (handle >> 12)) & (BV_QUEUE_LOCK_STRIPES - 1));
}

void bv_queue_lock(uint64_t queue) {
    if (queue == 0) return;
    size_t s = bv_handle_stripe(queue);
    while (__atomic_test_and_set(&g_bv_queue_locks[s], __ATOMIC_ACQUIRE)) {
        /* spin */
    }
}

void bv_queue_unlock(uint64_t queue) {
    if (queue == 0) return;
    size_t s = bv_handle_stripe(queue);
    __atomic_clear(&g_bv_queue_locks[s], __ATOMIC_RELEASE);
}

/*
 * Atomic in-flight tracking table for VkCommandBuffer handles (prevents resetting/re-submitting
 * an in-flight command buffer even through legacy non-mut APIs like `dispatch`).
 */
#define BV_CMD_TRACK_CAP 256
static volatile uint64_t g_bv_cmd_handles[BV_CMD_TRACK_CAP];
static volatile uint32_t g_bv_cmd_in_flight[BV_CMD_TRACK_CAP];

void bv_cmd_set_in_flight(uint64_t cmd, uint32_t in_flight) {
    if (cmd == 0) return;
    size_t start = (size_t)(((cmd >> 4) ^ (cmd >> 13)) & (BV_CMD_TRACK_CAP - 1));
    if (in_flight) {
        for (size_t i = 0; i < BV_CMD_TRACK_CAP; i++) {
            size_t slot = (start + i) & (BV_CMD_TRACK_CAP - 1);
            uint64_t cur = __atomic_load_n(&g_bv_cmd_handles[slot], __ATOMIC_RELAXED);
            if (cur == cmd) {
                __atomic_store_n(&g_bv_cmd_in_flight[slot], 1u, __ATOMIC_RELEASE);
                return;
            }
            if (cur == 0) {
                uint64_t expected = 0;
                if (__atomic_compare_exchange_n(&g_bv_cmd_handles[slot], &expected, cmd, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
                    __atomic_store_n(&g_bv_cmd_in_flight[slot], 1u, __ATOMIC_RELEASE);
                    return;
                }
                if (expected == cmd) {
                    __atomic_store_n(&g_bv_cmd_in_flight[slot], 1u, __ATOMIC_RELEASE);
                    return;
                }
            }
        }
    } else {
        for (size_t i = 0; i < BV_CMD_TRACK_CAP; i++) {
            size_t slot = (start + i) & (BV_CMD_TRACK_CAP - 1);
            uint64_t cur = __atomic_load_n(&g_bv_cmd_handles[slot], __ATOMIC_RELAXED);
            if (cur == cmd) {
                __atomic_store_n(&g_bv_cmd_in_flight[slot], 0u, __ATOMIC_RELEASE);
                __atomic_store_n(&g_bv_cmd_handles[slot], 0ULL, __ATOMIC_RELEASE);
                return;
            }
            if (cur == 0) return;
        }
    }
}

uint32_t bv_cmd_is_in_flight(uint64_t cmd) {
    if (cmd == 0) return 0;
    size_t start = (size_t)(((cmd >> 4) ^ (cmd >> 13)) & (BV_CMD_TRACK_CAP - 1));
    for (size_t i = 0; i < BV_CMD_TRACK_CAP; i++) {
        size_t slot = (start + i) & (BV_CMD_TRACK_CAP - 1);
        uint64_t cur = __atomic_load_n(&g_bv_cmd_handles[slot], __ATOMIC_ACQUIRE);
        if (cur == cmd) {
            return __atomic_load_n(&g_bv_cmd_in_flight[slot], __ATOMIC_ACQUIRE);
        }
        if (cur == 0) return 0;
    }
    return 0;
}

/*
 * Atomic live-object leak counter table keyed by VkDevice handle.
 */
#define BV_DEV_TRACK_CAP 32
static volatile uint64_t g_bv_dev_handles[BV_DEV_TRACK_CAP];
static volatile int32_t  g_bv_dev_live[BV_DEV_TRACK_CAP];

void bv_dev_track_obj(uint64_t dev, int32_t delta) {
    if (dev == 0) return;
    size_t start = (size_t)(((dev >> 4) ^ (dev >> 12)) & (BV_DEV_TRACK_CAP - 1));
    for (size_t i = 0; i < BV_DEV_TRACK_CAP; i++) {
        size_t slot = (start + i) & (BV_DEV_TRACK_CAP - 1);
        uint64_t cur = __atomic_load_n(&g_bv_dev_handles[slot], __ATOMIC_RELAXED);
        if (cur == dev) {
            __atomic_fetch_add(&g_bv_dev_live[slot], delta, __ATOMIC_RELAXED);
            return;
        }
        if (cur == 0 && delta > 0) {
            uint64_t expected = 0;
            if (__atomic_compare_exchange_n(&g_bv_dev_handles[slot], &expected, dev, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
                __atomic_fetch_add(&g_bv_dev_live[slot], delta, __ATOMIC_RELAXED);
                return;
            }
            if (expected == dev) {
                __atomic_fetch_add(&g_bv_dev_live[slot], delta, __ATOMIC_RELAXED);
                return;
            }
        }
    }
}

int32_t bv_dev_live_objects(uint64_t dev) {
    if (dev == 0) return 0;
    size_t start = (size_t)(((dev >> 4) ^ (dev >> 12)) & (BV_DEV_TRACK_CAP - 1));
    for (size_t i = 0; i < BV_DEV_TRACK_CAP; i++) {
        size_t slot = (start + i) & (BV_DEV_TRACK_CAP - 1);
        uint64_t cur = __atomic_load_n(&g_bv_dev_handles[slot], __ATOMIC_ACQUIRE);
        if (cur == dev) {
            return __atomic_load_n(&g_bv_dev_live[slot], __ATOMIC_RELAXED);
        }
        if (cur == 0) return 0;
    }
    return 0;
}

/*
 * Optional VkAllocationCallbacks host allocation telemetry (header-free standard C).
 */
static volatile int64_t g_bv_host_alloc_live = 0;
static volatile uint64_t g_bv_host_alloc_total = 0;

typedef struct BvAllocCallbacks {
    void *pUserData;
    void *(*pfnAllocation)(void *, size_t, size_t, int32_t);
    void *(*pfnReallocation)(void *, void *, size_t, size_t, int32_t);
    void  (*pfnFree)(void *, void *);
    void  (*pfnInternalAllocation)(void *, size_t, int32_t, int32_t);
    void  (*pfnInternalFree)(void *, size_t, int32_t, int32_t);
} BvAllocCallbacks;

static void *bv_host_alloc(void *user, size_t size, size_t alignment, int32_t scope) {
    (void)user;
    (void)scope;
    if (alignment < sizeof(void *)) alignment = sizeof(void *);
    if (size == 0) return NULL;
    size_t rem = size % alignment;
    size_t rounded = rem == 0 ? size : (size + (alignment - rem));
    void *p = NULL;
#if defined(_WIN32)
    p = _aligned_malloc(rounded, alignment);
#else
    if (posix_memalign(&p, alignment, rounded) != 0) p = NULL;
#endif
    if (p != NULL) {
        __atomic_fetch_add(&g_bv_host_alloc_live, 1, __ATOMIC_RELAXED);
        __atomic_fetch_add(&g_bv_host_alloc_total, 1, __ATOMIC_RELAXED);
    }
    return p;
}

static void *bv_host_realloc(void *user, void *original, size_t size, size_t alignment, int32_t scope) {
    (void)user;
    (void)scope;
    if (original == NULL) return bv_host_alloc(user, size, alignment, scope);
    if (size == 0) {
        free(original);
        __atomic_fetch_sub(&g_bv_host_alloc_live, 1, __ATOMIC_RELAXED);
        return NULL;
    }
    void *np = realloc(original, size);
    return np;
}

static void bv_host_free(void *user, void *memory) {
    (void)user;
    if (memory == NULL) return;
#if defined(_WIN32)
    _aligned_free(memory);
#else
    free(memory);
#endif
    __atomic_fetch_sub(&g_bv_host_alloc_live, 1, __ATOMIC_RELAXED);
}

static const BvAllocCallbacks g_bv_alloc_callbacks = {
    NULL,
    bv_host_alloc,
    bv_host_realloc,
    bv_host_free,
    NULL,
    NULL,
};

uint64_t bv_alloc_callbacks_ptr(void) {
    return (uint64_t)(uintptr_t)&g_bv_alloc_callbacks;
}

int64_t bv_host_alloc_live_count(void) {
    return __atomic_load_n(&g_bv_host_alloc_live, __ATOMIC_RELAXED);
}

uint64_t bv_host_alloc_total_count(void) {
    return __atomic_load_n(&g_bv_host_alloc_total, __ATOMIC_RELAXED);
}
