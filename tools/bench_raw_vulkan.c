/*
 * Header-free Raw C Vulkan Compute Benchmark (apples-to-apples baseline vs blood-vk-compute).
 * Uses the exact same SPIR-V shaders from src/vk_kernels.c, buffer placements, and
 * VkQueryPool GPU timestamps + CLOCK_MONOTONIC CPU wall-clock timings.
 *
 * Build:
 *   clang -O3 -march=native -Wall -Wextra -Werror tools/bench_raw_vulkan.c src/vk_kernels.c -lvulkan -o /tmp/bench_raw_vulkan
 */
#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Extern SPIR-V accessors generated in src/vk_kernels.c */
extern uint64_t bv_kernel_vector_add_size(void);
extern void     bv_kernel_vector_add_copy(uint8_t *dst, size_t n);
extern uint64_t bv_kernel_matmul_size(void);
extern void     bv_kernel_matmul_copy(uint8_t *dst, size_t n);
extern uint64_t bv_kernel_matmul_coopmat_f16_size(void);
extern void     bv_kernel_matmul_coopmat_f16_copy(uint8_t *dst, size_t n);
extern float    bv_pd_timestamp_period(const uint8_t *p, size_t n);

/* Minimal Vulkan constants (no <vulkan/vulkan.h> dependency) */
#define VK_SUCCESS 0
#define VK_WHOLE_SIZE UINT64_MAX
#define VK_API_VERSION_1_3 ((1u << 22) | (3u << 12))
#define VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU 2
#define VK_QUEUE_COMPUTE_BIT 2u
#define VK_SHARING_MODE_EXCLUSIVE 0u
#define VK_BUFFER_USAGE_TRANSFER_SRC_BIT 1u
#define VK_BUFFER_USAGE_TRANSFER_DST_BIT 2u
#define VK_BUFFER_USAGE_STORAGE_BUFFER_BIT 32u
#define VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT 1u
#define VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT 2u
#define VK_MEMORY_PROPERTY_HOST_COHERENT_BIT 4u
#define VK_DESCRIPTOR_TYPE_STORAGE_BUFFER 7u
#define VK_SHADER_STAGE_COMPUTE_BIT 32u
#define VK_PIPELINE_BIND_POINT_COMPUTE 1u
#define VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT 2u
#define VK_COMMAND_BUFFER_LEVEL_PRIMARY 0u
#define VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT 1u
#define VK_QUERY_TYPE_TIMESTAMP 2u
#define VK_QUERY_RESULT_64_BIT 1u
#define VK_QUERY_RESULT_WAIT_BIT 2u
#define VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT 1u
#define VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT 2048u
#define VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT 8192u
#define VK_ACCESS_SHADER_READ_BIT 32u
#define VK_ACCESS_SHADER_WRITE_BIT 64u

#define VK_STYPE_APPLICATION_INFO 0
#define VK_STYPE_INSTANCE_CREATE_INFO 1
#define VK_STYPE_DEVICE_QUEUE_CREATE_INFO 2
#define VK_STYPE_DEVICE_CREATE_INFO 3
#define VK_STYPE_SUBMIT_INFO 4
#define VK_STYPE_MEMORY_ALLOCATE_INFO 5
#define VK_STYPE_FENCE_CREATE_INFO 8
#define VK_STYPE_QUERY_POOL_CREATE_INFO 11
#define VK_STYPE_BUFFER_CREATE_INFO 12
#define VK_STYPE_SHADER_MODULE_CREATE_INFO 16
#define VK_STYPE_PIPELINE_SHADER_STAGE_CREATE_INFO 18
#define VK_STYPE_COMPUTE_PIPELINE_CREATE_INFO 29
#define VK_STYPE_PIPELINE_LAYOUT_CREATE_INFO 30
#define VK_STYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO 32
#define VK_STYPE_DESCRIPTOR_POOL_CREATE_INFO 33
#define VK_STYPE_DESCRIPTOR_SET_ALLOCATE_INFO 34
#define VK_STYPE_WRITE_DESCRIPTOR_SET 35
#define VK_STYPE_COMMAND_POOL_CREATE_INFO 39
#define VK_STYPE_COMMAND_BUFFER_ALLOCATE_INFO 40
#define VK_STYPE_COMMAND_BUFFER_BEGIN_INFO 42
#define VK_STYPE_MEMORY_BARRIER 46
#define VK_STYPE_PD_VULKAN_1_1_FEATURES 49
#define VK_STYPE_PD_VULKAN_1_2_FEATURES 51
#define VK_STYPE_PD_FEATURES_2 1000059000
#define VK_STYPE_PD_COOPMAT_FEATURES_KHR 1000506000

typedef struct VkAppInfo { int32_t s; const void *n; const char *an; uint32_t av; const char *en; uint32_t ev; uint32_t api; } VkAppInfo;
typedef struct VkInstCI { int32_t s; const void *n; uint32_t f; const VkAppInfo *ai; uint32_t lc; const char *const *ln; uint32_t ec; const char *const *en; } VkInstCI;
typedef struct VkDevQCI { int32_t s; const void *n; uint32_t f; uint32_t qfi; uint32_t qc; const float *qp; } VkDevQCI;
typedef struct VkDevCI { int32_t s; const void *n; uint32_t f; uint32_t qcc; const VkDevQCI *qci; uint32_t lc; const char *const *ln; uint32_t ec; const char *const *en; const void *pf; } VkDevCI;
typedef struct VkQFP { uint32_t flags, count, ts_bits, gx, gy, gz; } VkQFP;
typedef struct VkMemReq { uint64_t size, alignment; uint32_t type_bits; } VkMemReq;
typedef struct VkMemType { uint32_t flags, heap; } VkMemType;
typedef struct VkMemHeap { uint64_t size; uint32_t flags, pad; } VkMemHeap;
typedef struct VkPDMemProps { uint32_t tc; VkMemType types[32]; uint32_t hc; VkMemHeap heaps[16]; } VkPDMemProps;
typedef struct VkBufCI { int32_t s; const void *n; uint32_t f; uint64_t size; uint32_t usage, sharing, qfc; const uint32_t *qf; } VkBufCI;
typedef struct VkMemAI { int32_t s; const void *n; uint64_t size; uint32_t idx; } VkMemAI;
typedef struct VkShaderCI { int32_t s; const void *n; uint32_t f; size_t code_size; const uint32_t *code; } VkShaderCI;
typedef struct VkDSLBind { uint32_t binding, type, count, stage; const void *samplers; } VkDSLBind;
typedef struct VkDSLCI { int32_t s; const void *n; uint32_t f, count; const VkDSLBind *binds; } VkDSLCI;
typedef struct VkPCRange { uint32_t stage, off, size; } VkPCRange;
typedef struct VkPLCI { int32_t s; const void *n; uint32_t f, slc; const uint64_t *sl; uint32_t pcc; const VkPCRange *pc; } VkPLCI;
typedef struct VkStageCI { int32_t s; const void *n; uint32_t f, stage; uint64_t mod; const char *name; const void *spec; } VkStageCI;
typedef struct VkCompPipeCI { int32_t s; const void *n; uint32_t f; VkStageCI stage; uint64_t layout, base; int32_t base_idx; } VkCompPipeCI;
typedef struct VkPoolSize { uint32_t type, count; } VkPoolSize;
typedef struct VkDPCI { int32_t s; const void *n; uint32_t f, max_sets, psc; const VkPoolSize *ps; } VkDPCI;
typedef struct VkDSAI { int32_t s; const void *n; uint64_t pool; uint32_t count; const uint64_t *sl; } VkDSAI;
typedef struct VkDBufInfo { uint64_t buf, off, range; } VkDBufInfo;
typedef struct VkWriteDS { int32_t s; const void *n; uint64_t dst; uint32_t binding, elem, count, type; const void *ii; const VkDBufInfo *bi; const void *tbv; } VkWriteDS;
typedef struct VkCPCI { int32_t s; const void *n; uint32_t f, qfi; } VkCPCI;
typedef struct VkCBAI { int32_t s; const void *n; uint64_t pool; uint32_t level, count; } VkCBAI;
typedef struct VkCBBI { int32_t s; const void *n; uint32_t f; const void *inh; } VkCBBI;
typedef struct VkSubmitInfo { int32_t s; const void *n; uint32_t wc; const uint64_t *ws; const uint32_t *wm; uint32_t cc; const uint64_t *cb; uint32_t sc; const uint64_t *ss; } VkSubmitInfo;
typedef struct VkFenceCI { int32_t s; const void *n; uint32_t f; } VkFenceCI;
typedef struct VkQPCI { int32_t s; const void *n; uint32_t f, qtype, qcount, pstats; } VkQPCI;
typedef struct VkMemBarrier { int32_t s; const void *n; uint32_t src_acc, dst_acc; } VkMemBarrier;
typedef struct VkBufCopy { uint64_t src_off, dst_off, size; } VkBufCopy;

extern int32_t vkCreateInstance(const VkInstCI *, const void *, uint64_t *);
extern void    vkDestroyInstance(uint64_t, const void *);
extern int32_t vkEnumeratePhysicalDevices(uint64_t, uint32_t *, uint64_t *);
extern void    vkGetPhysicalDeviceProperties(uint64_t, void *);
extern void    vkGetPhysicalDeviceQueueFamilyProperties(uint64_t, uint32_t *, VkQFP *);
extern void    vkGetPhysicalDeviceMemoryProperties(uint64_t, VkPDMemProps *);
extern int32_t vkEnumerateDeviceExtensionProperties(uint64_t, const char *, uint32_t *, void *);
extern int32_t vkCreateDevice(uint64_t, const VkDevCI *, const void *, uint64_t *);
extern void    vkDestroyDevice(uint64_t, const void *);
extern void    vkGetDeviceQueue(uint64_t, uint32_t, uint32_t, uint64_t *);
extern int32_t vkDeviceWaitIdle(uint64_t);
extern int32_t vkCreateBuffer(uint64_t, const VkBufCI *, const void *, uint64_t *);
extern void    vkDestroyBuffer(uint64_t, uint64_t, const void *);
extern void    vkGetBufferMemoryRequirements(uint64_t, uint64_t, VkMemReq *);
extern int32_t vkAllocateMemory(uint64_t, const VkMemAI *, const void *, uint64_t *);
extern void    vkFreeMemory(uint64_t, uint64_t, const void *);
extern int32_t vkBindBufferMemory(uint64_t, uint64_t, uint64_t, uint64_t);
extern int32_t vkMapMemory(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, void **);
extern void    vkUnmapMemory(uint64_t, uint64_t);
extern int32_t vkCreateShaderModule(uint64_t, const VkShaderCI *, const void *, uint64_t *);
extern void    vkDestroyShaderModule(uint64_t, uint64_t, const void *);
extern int32_t vkCreateDescriptorSetLayout(uint64_t, const VkDSLCI *, const void *, uint64_t *);
extern void    vkDestroyDescriptorSetLayout(uint64_t, uint64_t, const void *);
extern int32_t vkCreatePipelineLayout(uint64_t, const VkPLCI *, const void *, uint64_t *);
extern void    vkDestroyPipelineLayout(uint64_t, uint64_t, const void *);
extern int32_t vkCreateComputePipelines(uint64_t, uint64_t, uint32_t, const VkCompPipeCI *, const void *, uint64_t *);
extern void    vkDestroyPipeline(uint64_t, uint64_t, const void *);
extern int32_t vkCreateDescriptorPool(uint64_t, const VkDPCI *, const void *, uint64_t *);
extern void    vkDestroyDescriptorPool(uint64_t, uint64_t, const void *);
extern int32_t vkAllocateDescriptorSets(uint64_t, const VkDSAI *, uint64_t *);
extern void    vkUpdateDescriptorSets(uint64_t, uint32_t, const VkWriteDS *, uint32_t, const void *);
extern int32_t vkCreateCommandPool(uint64_t, const VkCPCI *, const void *, uint64_t *);
extern void    vkDestroyCommandPool(uint64_t, uint64_t, const void *);
extern int32_t vkAllocateCommandBuffers(uint64_t, const VkCBAI *, uint64_t *);
extern int32_t vkBeginCommandBuffer(uint64_t, const VkCBBI *);
extern int32_t vkEndCommandBuffer(uint64_t);
extern void    vkCmdBindPipeline(uint64_t, uint32_t, uint64_t);
extern void    vkCmdBindDescriptorSets(uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, const uint64_t *, uint32_t, const uint32_t *);
extern void    vkCmdPushConstants(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t, const void *);
extern void    vkCmdDispatch(uint64_t, uint32_t, uint32_t, uint32_t);
extern void    vkCmdCopyBuffer(uint64_t, uint64_t, uint64_t, uint32_t, const VkBufCopy *);
extern void    vkCmdPipelineBarrier(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t, const VkMemBarrier *, uint32_t, const void *, uint32_t, const void *);
extern int32_t vkCreateFence(uint64_t, const VkFenceCI *, const void *, uint64_t *);
extern void    vkDestroyFence(uint64_t, uint64_t, const void *);
extern int32_t vkWaitForFences(uint64_t, uint32_t, const uint64_t *, uint32_t, uint64_t);
extern int32_t vkResetFences(uint64_t, uint32_t, const uint64_t *);
extern int32_t vkQueueSubmit(uint64_t, uint32_t, const VkSubmitInfo *, uint64_t);
extern int32_t vkCreateQueryPool(uint64_t, const VkQPCI *, const void *, uint64_t *);
extern void    vkDestroyQueryPool(uint64_t, uint64_t, const void *);
extern void    vkCmdResetQueryPool(uint64_t, uint64_t, uint32_t, uint32_t);
extern void    vkCmdWriteTimestamp(uint64_t, uint32_t, uint64_t, uint32_t);
extern int32_t vkGetQueryPoolResults(uint64_t, uint64_t, uint32_t, uint32_t, size_t, void *, uint64_t, uint32_t);

static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static void check(int32_t rc, const char *what) {
    if (rc != VK_SUCCESS) {
        fprintf(stderr, "Vulkan error %d at %s\n", rc, what);
        exit(1);
    }
}

typedef struct Buf { uint64_t buf, mem, size; void *map; } Buf;
typedef struct Pipe { uint64_t pipe, layout, dsl, dp, ds, sm; } Pipe;

static uint32_t find_mem(uint64_t pd, uint32_t bits, uint32_t req) {
    VkPDMemProps mp;
    vkGetPhysicalDeviceMemoryProperties(pd, &mp);
    for (uint32_t i = 0; i < mp.tc; i++) {
        if ((bits & (1u << i)) && ((mp.types[i].flags & req) == req)) return i;
    }
    fprintf(stderr, "No suitable memory type\n");
    exit(1);
}

static Buf make_buf(uint64_t dev, uint64_t pd, uint64_t size, uint32_t mem_flags) {
    VkBufCI bci = { VK_STYPE_BUFFER_CREATE_INFO, NULL, 0, size,
        VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_SHARING_MODE_EXCLUSIVE, 0, NULL };
    Buf b = {0, 0, size, NULL};
    check(vkCreateBuffer(dev, &bci, NULL, &b.buf), "vkCreateBuffer");
    VkMemReq mr;
    vkGetBufferMemoryRequirements(dev, b.buf, &mr);
    VkMemAI mai = { VK_STYPE_MEMORY_ALLOCATE_INFO, NULL, mr.size, find_mem(pd, mr.type_bits, mem_flags) };
    check(vkAllocateMemory(dev, &mai, NULL, &b.mem), "vkAllocateMemory");
    check(vkBindBufferMemory(dev, b.buf, b.mem, 0), "vkBindBufferMemory");
    if (mem_flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) {
        check(vkMapMemory(dev, b.mem, 0, size, 0, &b.map), "vkMapMemory");
    }
    return b;
}

static void free_buf(uint64_t dev, Buf b) {
    if (b.map) vkUnmapMemory(dev, b.mem);
    vkDestroyBuffer(dev, b.buf, NULL);
    vkFreeMemory(dev, b.mem, NULL);
}

static Pipe make_pipe(uint64_t dev, const uint8_t *spv, uint64_t spv_sz, uint32_t nbind, uint32_t pc_bytes) {
    Pipe p = {0};
    VkShaderCI sci = { VK_STYPE_SHADER_MODULE_CREATE_INFO, NULL, 0, (size_t)spv_sz, (const uint32_t *)spv };
    check(vkCreateShaderModule(dev, &sci, NULL, &p.sm), "vkCreateShaderModule");
    VkDSLBind binds[8];
    for (uint32_t i = 0; i < nbind; i++) {
        binds[i].binding = i;
        binds[i].type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        binds[i].count = 1;
        binds[i].stage = VK_SHADER_STAGE_COMPUTE_BIT;
        binds[i].samplers = NULL;
    }
    VkDSLCI dslci = { VK_STYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, NULL, 0, nbind, binds };
    check(vkCreateDescriptorSetLayout(dev, &dslci, NULL, &p.dsl), "vkCreateDescriptorSetLayout");
    VkPCRange pcr = { VK_SHADER_STAGE_COMPUTE_BIT, 0, pc_bytes };
    VkPLCI plci = { VK_STYPE_PIPELINE_LAYOUT_CREATE_INFO, NULL, 0, 1, &p.dsl, pc_bytes ? 1u : 0u, pc_bytes ? &pcr : NULL };
    check(vkCreatePipelineLayout(dev, &plci, NULL, &p.layout), "vkCreatePipelineLayout");
    VkStageCI st = { VK_STYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, NULL, 0, VK_SHADER_STAGE_COMPUTE_BIT, p.sm, "main", NULL };
    VkCompPipeCI cpci = { VK_STYPE_COMPUTE_PIPELINE_CREATE_INFO, NULL, 0, st, p.layout, 0, -1 };
    check(vkCreateComputePipelines(dev, 0, 1, &cpci, NULL, &p.pipe), "vkCreateComputePipelines");
    VkPoolSize ps = { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, nbind };
    VkDPCI dpci = { VK_STYPE_DESCRIPTOR_POOL_CREATE_INFO, NULL, 0, 1, 1, &ps };
    check(vkCreateDescriptorPool(dev, &dpci, NULL, &p.dp), "vkCreateDescriptorPool");
    VkDSAI dsai = { VK_STYPE_DESCRIPTOR_SET_ALLOCATE_INFO, NULL, p.dp, 1, &p.dsl };
    check(vkAllocateDescriptorSets(dev, &dsai, &p.ds), "vkAllocateDescriptorSets");
    return p;
}

static void bind_ssbo(uint64_t dev, Pipe p, uint32_t binding, Buf b) {
    VkDBufInfo bi = { b.buf, 0, b.size };
    VkWriteDS w = { VK_STYPE_WRITE_DESCRIPTOR_SET, NULL, p.ds, binding, 0, 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, NULL, &bi, NULL };
    vkUpdateDescriptorSets(dev, 1, &w, 0, NULL);
}

static void free_pipe(uint64_t dev, Pipe p) {
    vkDestroyPipeline(dev, p.pipe, NULL);
    vkDestroyDescriptorPool(dev, p.dp, NULL);
    vkDestroyPipelineLayout(dev, p.layout, NULL);
    vkDestroyDescriptorSetLayout(dev, p.dsl, NULL);
    vkDestroyShaderModule(dev, p.sm, NULL);
}

static void submit_wait(uint64_t dev, uint64_t queue, uint64_t cmd, uint64_t fence) {
    VkSubmitInfo si = { VK_STYPE_SUBMIT_INFO, NULL, 0, NULL, NULL, 1, &cmd, 0, NULL };
    check(vkQueueSubmit(queue, 1, &si, fence), "vkQueueSubmit");
    check(vkWaitForFences(dev, 1, &fence, 1, UINT64_MAX), "vkWaitForFences");
    check(vkResetFences(dev, 1, &fence), "vkResetFences");
}

static void barrier_compute(uint64_t cmd) {
    VkMemBarrier mb = { VK_STYPE_MEMORY_BARRIER, NULL, VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT };
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, 0, 1, &mb, 0, NULL, 0, NULL);
}

static double read_ts_ns(uint64_t dev, uint64_t qp, float period_ns) {
    uint64_t ts[2] = {0, 0};
    check(vkGetQueryPoolResults(dev, qp, 0, 2, sizeof(ts), ts, 8, VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WAIT_BIT), "vkGetQueryPoolResults");
    return (double)(ts[1] >= ts[0] ? ts[1] - ts[0] : 0) * (double)period_ns;
}

int main(void) {
    VkAppInfo app = { VK_STYPE_APPLICATION_INFO, NULL, "bench_raw_vulkan", 1, "raw", 1, VK_API_VERSION_1_3 };
    VkInstCI ici = { VK_STYPE_INSTANCE_CREATE_INFO, NULL, 0, &app, 0, NULL, 0, NULL };
    uint64_t inst = 0;
    check(vkCreateInstance(&ici, NULL, &inst), "vkCreateInstance");

    uint32_t pd_count = 0;
    check(vkEnumeratePhysicalDevices(inst, &pd_count, NULL), "enum_pd_count");
    uint64_t pds[16];
    if (pd_count > 16) pd_count = 16;
    check(vkEnumeratePhysicalDevices(inst, &pd_count, pds), "enum_pd");

    uint64_t pd = pds[0];
    float ts_period = 1.0f;
    char dev_name[256] = {0};
    for (uint32_t i = 0; i < pd_count; i++) {
        uint8_t props[1024];
        memset(props, 0, sizeof(props));
        vkGetPhysicalDeviceProperties(pds[i], props);
        uint32_t dtype = 0;
        memcpy(&dtype, props + 16, 4);
        if (dtype == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
            pd = pds[i];
            memcpy(dev_name, props + 20, 255);
            memcpy(&ts_period, props + 292 + 544, 4);
            break;
        }
    }
    /* Read exact timestampPeriod via verified BvPhysicalDeviceProperties extractor */
    {
        uint8_t props[1024];
        memset(props, 0, sizeof(props));
        vkGetPhysicalDeviceProperties(pd, props);
        memcpy(dev_name, props + 20, 255);
        ts_period = bv_pd_timestamp_period(props, sizeof(props));
    }

    uint32_t qfc = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(pd, &qfc, NULL);
    VkQFP qfps[16];
    vkGetPhysicalDeviceQueueFamilyProperties(pd, &qfc, qfps);
    uint32_t qf = 0;
    for (uint32_t i = 0; i < qfc; i++) {
        if (qfps[i].flags & VK_QUEUE_COMPUTE_BIT) { qf = i; break; }
    }

    /* Enable Vulkan 1.1/1.2 f16 + 16bit storage + VK_KHR_cooperative_matrix */
    uint8_t coop_f[24] = {0};
    int32_t st_cm = VK_STYPE_PD_COOPMAT_FEATURES_KHR;
    uint32_t one = 1;
    memcpy(coop_f + 0, &st_cm, 4);
    memcpy(coop_f + 16, &one, 4);

    uint8_t f12[256] = {0};
    int32_t st_12 = VK_STYPE_PD_VULKAN_1_2_FEATURES;
    void *coop_p = coop_f;
    memcpy(f12 + 0, &st_12, 4);
    memcpy(f12 + 8, &coop_p, 8);
    memcpy(f12 + 44, &one, 4); /* shaderFloat16 */

    uint8_t f11[80] = {0};
    int32_t st_11 = VK_STYPE_PD_VULKAN_1_1_FEATURES;
    void *f12_p = f12;
    memcpy(f11 + 0, &st_11, 4);
    memcpy(f11 + 8, &f12_p, 8);
    memcpy(f11 + 16, &one, 4); /* storageBuffer16BitAccess */

    uint8_t f2[256] = {0};
    int32_t st_2 = VK_STYPE_PD_FEATURES_2;
    void *f11_p = f11;
    memcpy(f2 + 0, &st_2, 4);
    memcpy(f2 + 8, &f11_p, 8);

    const char *exts[] = { "VK_KHR_cooperative_matrix" };
    float prio = 1.0f;
    VkDevQCI qci = { VK_STYPE_DEVICE_QUEUE_CREATE_INFO, NULL, 0, qf, 1, &prio };
    VkDevCI dci = { VK_STYPE_DEVICE_CREATE_INFO, f2, 0, 1, &qci, 0, NULL, 1, exts, NULL };
    uint64_t dev = 0;
    check(vkCreateDevice(pd, &dci, NULL, &dev), "vkCreateDevice");

    uint64_t queue = 0;
    vkGetDeviceQueue(dev, qf, 0, &queue);

    VkCPCI cpci = { VK_STYPE_COMMAND_POOL_CREATE_INFO, NULL, VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, qf };
    uint64_t cpool = 0, cmd = 0, fence = 0, qp = 0;
    check(vkCreateCommandPool(dev, &cpci, NULL, &cpool), "vkCreateCommandPool");
    VkCBAI cbai = { VK_STYPE_COMMAND_BUFFER_ALLOCATE_INFO, NULL, cpool, VK_COMMAND_BUFFER_LEVEL_PRIMARY, 1 };
    check(vkAllocateCommandBuffers(dev, &cbai, &cmd), "vkAllocateCommandBuffers");
    VkFenceCI fci = { VK_STYPE_FENCE_CREATE_INFO, NULL, 0 };
    check(vkCreateFence(dev, &fci, NULL, &fence), "vkCreateFence");
    VkQPCI qpci = { VK_STYPE_QUERY_POOL_CREATE_INFO, NULL, 0, VK_QUERY_TYPE_TIMESTAMP, 2, 0 };
    check(vkCreateQueryPool(dev, &qpci, NULL, &qp), "vkCreateQueryPool");

    printf("=== Raw C Vulkan Compute (clang -O3) ===\n");
    printf("Device: %s (timestampPeriod=%.3f ns)\n", dev_name, ts_period);

    VkCBBI begin = { VK_STYPE_COMMAND_BUFFER_BEGIN_INFO, NULL, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT, NULL };

    /* 1. Sync dispatch latency (1000 submits of vector_add 256 elems) */
    {
        uint64_t sz = bv_kernel_vector_add_size();
        uint8_t *spv = (uint8_t *)malloc(sz);
        bv_kernel_vector_add_copy(spv, sz);
        Pipe p = make_pipe(dev, spv, sz, 3, 0);
        free(spv);
        Buf a = make_buf(dev, pd, 1024, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        Buf b = make_buf(dev, pd, 1024, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        Buf c = make_buf(dev, pd, 1024, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        bind_ssbo(dev, p, 0, a); bind_ssbo(dev, p, 1, b); bind_ssbo(dev, p, 2, c);

        for (int i = 0; i < 100; i++) {
            vkBeginCommandBuffer(cmd, &begin);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.pipe);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.layout, 0, 1, &p.ds, 0, NULL);
            vkCmdDispatch(cmd, 4, 1, 1);
            vkEndCommandBuffer(cmd);
            submit_wait(dev, queue, cmd, fence);
        }
        uint64_t t0 = now_ns();
        for (int i = 0; i < 1000; i++) {
            vkBeginCommandBuffer(cmd, &begin);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.pipe);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.layout, 0, 1, &p.ds, 0, NULL);
            vkCmdDispatch(cmd, 4, 1, 1);
            vkEndCommandBuffer(cmd);
            submit_wait(dev, queue, cmd, fence);
        }
        double us_per = (double)(now_ns() - t0) / 1000.0 / 1000.0;
        printf("1. sync_dispatch_latency (1000x vector_add): %.2f us/submit\n", us_per);
        free_buf(dev, c); free_buf(dev, b); free_buf(dev, a); free_pipe(dev, p);
    }

    /* 2. Batched vector_add bandwidth (1,048,576 u32 = 12 MiB traffic, 200 iters) */
    {
        uint64_t n = 1048576ULL, bytes = n * 4ULL;
        uint64_t sz = bv_kernel_vector_add_size();
        uint8_t *spv = (uint8_t *)malloc(sz);
        bv_kernel_vector_add_copy(spv, sz);
        Pipe p = make_pipe(dev, spv, sz, 3, 0);
        free(spv);
        Buf a = make_buf(dev, pd, bytes, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        Buf b = make_buf(dev, pd, bytes, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        Buf c = make_buf(dev, pd, bytes, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        bind_ssbo(dev, p, 0, a); bind_ssbo(dev, p, 1, b); bind_ssbo(dev, p, 2, c);

        for (int w = 0; w < 5; w++) {
            vkBeginCommandBuffer(cmd, &begin);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.pipe);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.layout, 0, 1, &p.ds, 0, NULL);
            vkCmdDispatch(cmd, (uint32_t)(n / 64), 1, 1);
            vkEndCommandBuffer(cmd);
            submit_wait(dev, queue, cmd, fence);
        }
        uint64_t t0 = now_ns();
        vkBeginCommandBuffer(cmd, &begin);
        vkCmdResetQueryPool(cmd, qp, 0, 2);
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, qp, 0);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.pipe);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.layout, 0, 1, &p.ds, 0, NULL);
        for (int i = 0; i < 200; i++) {
            vkCmdDispatch(cmd, (uint32_t)(n / 64), 1, 1);
            if (i + 1 < 200) barrier_compute(cmd);
        }
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, qp, 1);
        vkEndCommandBuffer(cmd);
        submit_wait(dev, queue, cmd, fence);
        double wall_us = (double)(now_ns() - t0) / 1000.0 / 200.0;
        double gpu_ns = read_ts_ns(dev, qp, ts_period) / 200.0;
        double bw_gb_s = (double)(bytes * 3ULL) / gpu_ns;
        printf("2. vector_add_1M (200x batched): gpu=%.2f us/iter | bw=%.2f GB/s | wall=%.2f us/iter\n", gpu_ns / 1000.0, bw_gb_s, wall_us);
        free_buf(dev, c); free_buf(dev, b); free_buf(dev, a); free_pipe(dev, p);
    }

    /* 3. Tiled f32 MatMul 1024x1024x1024 (20 iters) */
    {
        uint32_t N = 1024;
        uint64_t bytes = (uint64_t)N * N * 4ULL;
        uint32_t pc[3] = { N, N, N };
        uint64_t sz = bv_kernel_matmul_size();
        uint8_t *spv = (uint8_t *)malloc(sz);
        bv_kernel_matmul_copy(spv, sz);
        Pipe p = make_pipe(dev, spv, sz, 3, 12);
        free(spv);
        Buf a = make_buf(dev, pd, bytes, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        Buf b = make_buf(dev, pd, bytes, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        Buf c = make_buf(dev, pd, bytes, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        bind_ssbo(dev, p, 0, a); bind_ssbo(dev, p, 1, b); bind_ssbo(dev, p, 2, c);

        for (int w = 0; w < 3; w++) {
            vkBeginCommandBuffer(cmd, &begin);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.pipe);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.layout, 0, 1, &p.ds, 0, NULL);
            vkCmdPushConstants(cmd, p.layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, 12, pc);
            vkCmdDispatch(cmd, N / 16, N / 16, 1);
            vkEndCommandBuffer(cmd);
            submit_wait(dev, queue, cmd, fence);
        }
        uint64_t t0 = now_ns();
        vkBeginCommandBuffer(cmd, &begin);
        vkCmdResetQueryPool(cmd, qp, 0, 2);
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, qp, 0);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.pipe);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.layout, 0, 1, &p.ds, 0, NULL);
        for (int i = 0; i < 20; i++) {
            vkCmdPushConstants(cmd, p.layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, 12, pc);
            vkCmdDispatch(cmd, N / 16, N / 16, 1);
            if (i + 1 < 20) barrier_compute(cmd);
        }
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, qp, 1);
        vkEndCommandBuffer(cmd);
        submit_wait(dev, queue, cmd, fence);
        double wall_ms = (double)(now_ns() - t0) / 1e6 / 20.0;
        double gpu_ns = read_ts_ns(dev, qp, ts_period) / 20.0;
        double gflops = (2.0 * (double)N * N * N) / gpu_ns;
        printf("3. matmul_f32_1024 (20x batched): gpu=%.3f ms/iter | %.1f GFLOPS | wall=%.3f ms/iter\n", gpu_ns / 1e6, gflops, wall_ms);
        free_buf(dev, c); free_buf(dev, b); free_buf(dev, a); free_pipe(dev, p);
    }

    /* 4. Cooperative Matrix f16 -> f32 GEMM 1024x1024x1024 (50 iters) */
    {
        uint32_t N = 1024;
        uint64_t bytes_ab = (uint64_t)N * N * 2ULL;
        uint64_t bytes_c = (uint64_t)N * N * 4ULL;
        uint32_t pc[3] = { N, N, N };
        uint64_t sz = bv_kernel_matmul_coopmat_f16_size();
        uint8_t *spv = (uint8_t *)malloc(sz);
        bv_kernel_matmul_coopmat_f16_copy(spv, sz);
        Pipe p = make_pipe(dev, spv, sz, 3, 12);
        free(spv);
        Buf a = make_buf(dev, pd, bytes_ab, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        Buf b = make_buf(dev, pd, bytes_ab, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        Buf c = make_buf(dev, pd, bytes_c, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        bind_ssbo(dev, p, 0, a); bind_ssbo(dev, p, 1, b); bind_ssbo(dev, p, 2, c);

        for (int w = 0; w < 5; w++) {
            vkBeginCommandBuffer(cmd, &begin);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.pipe);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.layout, 0, 1, &p.ds, 0, NULL);
            vkCmdPushConstants(cmd, p.layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, 12, pc);
            vkCmdDispatch(cmd, N / 16, N / 16, 1);
            vkEndCommandBuffer(cmd);
            submit_wait(dev, queue, cmd, fence);
        }
        uint64_t t0 = now_ns();
        vkBeginCommandBuffer(cmd, &begin);
        vkCmdResetQueryPool(cmd, qp, 0, 2);
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, qp, 0);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.pipe);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, p.layout, 0, 1, &p.ds, 0, NULL);
        for (int i = 0; i < 50; i++) {
            vkCmdPushConstants(cmd, p.layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, 12, pc);
            vkCmdDispatch(cmd, N / 16, N / 16, 1);
            if (i + 1 < 50) barrier_compute(cmd);
        }
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, qp, 1);
        vkEndCommandBuffer(cmd);
        submit_wait(dev, queue, cmd, fence);
        double wall_us = (double)(now_ns() - t0) / 1000.0 / 50.0;
        double gpu_ns = read_ts_ns(dev, qp, ts_period) / 50.0;
        double tflops = ((2.0 * (double)N * N * N) / gpu_ns) / 1000.0;
        printf("4. coopmat_f16_1024 (50x batched): gpu=%.2f us/iter | %.2f TFLOPS | wall=%.2f us/iter\n", gpu_ns / 1000.0, tflops, wall_us);
        free_buf(dev, c); free_buf(dev, b); free_buf(dev, a); free_pipe(dev, p);
    }

    /* 5. Host -> Device DMA Copy Bandwidth (16 MiB, 100 iters) */
    {
        uint64_t bytes = 16ULL * 1024ULL * 1024ULL;
        Buf src = make_buf(dev, pd, bytes, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        Buf dst = make_buf(dev, pd, bytes, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        VkBufCopy reg = { 0, 0, bytes };

        for (int w = 0; w < 5; w++) {
            vkBeginCommandBuffer(cmd, &begin);
            vkCmdCopyBuffer(cmd, src.buf, dst.buf, 1, &reg);
            vkEndCommandBuffer(cmd);
            submit_wait(dev, queue, cmd, fence);
        }
        uint64_t t0 = now_ns();
        vkBeginCommandBuffer(cmd, &begin);
        vkCmdResetQueryPool(cmd, qp, 0, 2);
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, qp, 0);
        for (int i = 0; i < 100; i++) {
            vkCmdCopyBuffer(cmd, src.buf, dst.buf, 1, &reg);
        }
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, qp, 1);
        vkEndCommandBuffer(cmd);
        submit_wait(dev, queue, cmd, fence);
        double wall_us = (double)(now_ns() - t0) / 1000.0 / 100.0;
        double gpu_ns = read_ts_ns(dev, qp, ts_period) / 100.0;
        double bw_gb_s = (double)bytes / gpu_ns;
        printf("5. h2d_copy_16MiB (100x batched): gpu=%.2f us/iter | %.2f GB/s | wall=%.2f us/iter\n", gpu_ns / 1000.0, bw_gb_s, wall_us);
        free_buf(dev, dst); free_buf(dev, src);
    }

    vkDeviceWaitIdle(dev);
    vkDestroyQueryPool(dev, qp, NULL);
    vkDestroyFence(dev, fence, NULL);
    vkDestroyCommandPool(dev, cpool, NULL);
    vkDestroyDevice(dev, NULL);
    vkDestroyInstance(inst, NULL);
    return 0;
}
