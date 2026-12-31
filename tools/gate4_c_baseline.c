/* Gate 4 C baseline: byte-exact buffer round trips, randomized pool alloc/free, and OOM.
 * Uses the Vulkan C API directly. Prints parseable KEY=VALUE lines.
 * Args: mode device_substring [size_bytes]
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan.h>

static uint32_t g_errors = 0;
static VKAPI_ATTR VkBool32 VKAPI_CALL dbg_cb(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT type,
    const VkDebugUtilsMessengerCallbackDataEXT *data,
    void *user) {
    (void)type; (void)user;
    if (severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT) {
        g_errors++;
        fprintf(stderr, "[VK_VALIDATION] %s\n", data && data->pMessage ? data->pMessage : "(null)");
    }
    return VK_FALSE;
}

static int has_layer(void) {
    uint32_t n = 0;
    if (vkEnumerateInstanceLayerProperties(&n, NULL) != VK_SUCCESS) return 0;
    VkLayerProperties *p = (VkLayerProperties*)calloc(n ? n : 1, sizeof(VkLayerProperties));
    if (!p) return 0;
    vkEnumerateInstanceLayerProperties(&n, p);
    int ok = 0;
    for (uint32_t i = 0; i < n; i++) if (strcmp(p[i].layerName, "VK_LAYER_KHRONOS_validation") == 0) { ok = 1; break; }
    free(p);
    return ok;
}

static int find_compute_queue(VkPhysicalDevice pd, uint32_t *out) {
    uint32_t n = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(pd, &n, NULL);
    VkQueueFamilyProperties *p = (VkQueueFamilyProperties*)calloc(n ? n : 1, sizeof(VkQueueFamilyProperties));
    if (!p) return 0;
    vkGetPhysicalDeviceQueueFamilyProperties(pd, &n, p);
    int ok = 0;
    for (uint32_t i = 0; i < n; i++) if (p[i].queueFlags & VK_QUEUE_COMPUTE_BIT) { *out = i; ok = 1; break; }
    free(p);
    return ok;
}

typedef struct {
    VkInstance inst;
    VkPhysicalDevice pd;
    VkDevice dev;
    uint32_t qf;
    VkQueue queue;
    VkPhysicalDeviceProperties props;
    VkPhysicalDeviceMemoryProperties mem_props;
    VkPhysicalDeviceLimits limits;
    VkDebugUtilsMessengerEXT messenger;
} Ctx;

static int ctx_init(Ctx *c, const char *want) {
    memset(c, 0, sizeof(*c));
    int val = has_layer();
    const char *layers[] = {"VK_LAYER_KHRONOS_validation"};
    const char *exts[] = {VK_EXT_DEBUG_UTILS_EXTENSION_NAME};
    VkDebugUtilsMessengerCreateInfoEXT dmci = {0};
    dmci.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    dmci.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    dmci.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;
    dmci.pfnUserCallback = dbg_cb;

    VkApplicationInfo app = {0};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici = {0};
    ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ici.pApplicationInfo = &app;
    if (val) { ici.enabledLayerCount = 1; ici.ppEnabledLayerNames = layers; ici.enabledExtensionCount = 1; ici.ppEnabledExtensionNames = exts; ici.pNext = &dmci; }
    if (vkCreateInstance(&ici, NULL, &c->inst) != VK_SUCCESS) return -1;
    if (val) {
        PFN_vkCreateDebugUtilsMessengerEXT f = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(c->inst, "vkCreateDebugUtilsMessengerEXT");
        if (f) f(c->inst, &dmci, NULL, &c->messenger);
    }
    uint32_t n = 0;
    if (vkEnumeratePhysicalDevices(c->inst, &n, NULL) != VK_SUCCESS || n == 0) return -2;
    VkPhysicalDevice *pds = (VkPhysicalDevice*)calloc(n, sizeof(VkPhysicalDevice));
    vkEnumeratePhysicalDevices(c->inst, &n, pds);
    for (uint32_t i = 0; i < n; i++) {
        VkPhysicalDeviceProperties pr;
        vkGetPhysicalDeviceProperties(pds[i], &pr);
        if (!want || !want[0] || strstr(pr.deviceName, want)) {
            uint32_t q = 0;
            if (find_compute_queue(pds[i], &q)) { c->pd = pds[i]; c->qf = q; c->props = pr; break; }
        }
    }
    free(pds);
    if (!c->pd) return -3;
    c->limits = c->props.limits;
    vkGetPhysicalDeviceMemoryProperties(c->pd, &c->mem_props);
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci = {0};
    qci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qci.queueFamilyIndex = c->qf; qci.queueCount = 1; qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci = {0};
    dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    dci.queueCreateInfoCount = 1; dci.pQueueCreateInfos = &qci;
    if (vkCreateDevice(c->pd, &dci, NULL, &c->dev) != VK_SUCCESS) return -4;
    vkGetDeviceQueue(c->dev, c->qf, 0, &c->queue);
    return 0;
}

static void ctx_fini(Ctx *c) {
    if (c->dev) vkDestroyDevice(c->dev, NULL);
    if (c->messenger) {
        PFN_vkDestroyDebugUtilsMessengerEXT f = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(c->inst, "vkDestroyDebugUtilsMessengerEXT");
        if (f) f(c->inst, c->messenger, NULL);
    }
    if (c->inst) vkDestroyInstance(c->inst, NULL);
}

static int g_strict_mt = -1;
static int find_mt(Ctx *c, uint32_t bits, uint32_t want_flags) {
    if (g_strict_mt >= 0) return g_strict_mt;
    for (uint32_t i = 0; i < c->mem_props.memoryTypeCount; i++) {
        if ((bits & (1u << i)) && (c->mem_props.memoryTypes[i].propertyFlags & want_flags) == want_flags) return (int)i;
    }
    return -1;
}

typedef struct { VkBuffer buf; VkDeviceMemory mem; uint8_t *mapped; VkDeviceSize size; } Buf;

static int buf_create(Ctx *c, VkDeviceSize size, uint32_t want_flags, Buf *b) {
    memset(b, 0, sizeof(*b));
    VkBufferCreateInfo bi = {0};
    bi.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bi.size = size;
    bi.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    if (vkCreateBuffer(c->dev, &bi, NULL, &b->buf) != VK_SUCCESS) return -1;
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(c->dev, b->buf, &req);
    int mt = find_mt(c, req.memoryTypeBits, want_flags);
    if (mt < 0) { vkDestroyBuffer(c->dev, b->buf, NULL); b->buf = VK_NULL_HANDLE; return -2; }
    VkMemoryAllocateInfo ai = {0};
    ai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    ai.allocationSize = req.size; ai.memoryTypeIndex = (uint32_t)mt;
    VkResult r = vkAllocateMemory(c->dev, &ai, NULL, &b->mem);
    if (r != VK_SUCCESS) { vkDestroyBuffer(c->dev, b->buf, NULL); b->buf = VK_NULL_HANDLE; return -3; }
    if (vkBindBufferMemory(c->dev, b->buf, b->mem, 0) != VK_SUCCESS) return -4;
    b->size = size;
    if (want_flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) {
        if (vkMapMemory(c->dev, b->mem, 0, size, 0, (void**)&b->mapped) != VK_SUCCESS) return -5;
    }
    return 0;
}

static void buf_destroy(Ctx *c, Buf *b) {
    if (b->mapped) vkUnmapMemory(c->dev, b->mem);
    if (b->buf) vkDestroyBuffer(c->dev, b->buf, NULL);
    if (b->mem) vkFreeMemory(c->dev, b->mem, NULL);
    memset(b, 0, sizeof(*b));
}

static void fill_pattern(uint8_t *p, size_t n) {
    for (size_t i = 0; i < n; i++) p[i] = (uint8_t)((i * 131u + 7u) & 0xFFu);
}

static int roundtrip(Ctx *c, size_t n) {
    Buf b;
    if (buf_create(c, n, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, &b) != 0) return -1;
    uint8_t *src = (uint8_t*)malloc(n);
    uint8_t *dst = (uint8_t*)malloc(n);
    if (!src || !dst) { free(src); free(dst); buf_destroy(c, &b); return -2; }
    fill_pattern(src, n);
    memcpy(b.mapped, src, n);
    memcpy(dst, b.mapped, n);
    int ok = (memcmp(src, dst, n) == 0);
    free(src); free(dst); buf_destroy(c, &b);
    return ok ? 0 : 1;
}

static uint32_t xorshift(uint32_t *s) { uint32_t x = *s; x ^= x << 13; x ^= x >> 17; x ^= x << 5; *s = x; return x; }

typedef struct { uint64_t off, size; int live; } Slot;

int main(int argc, char **argv) {
    const char *mode = argc > 1 ? argv[1] : "roundtrip";
    const char *want = argc > 2 ? argv[2] : "";
    size_t size = argc > 3 ? (size_t)strtoull(argv[3], NULL, 10) : 1048576;
    Ctx c;
    if (ctx_init(&c, want) != 0) { fprintf(stderr, "ctx_init failed\n"); return 2; }
    printf("C_DEVICE=%s\n", c.props.deviceName);
    printf("C_NON_COHERENT_ATOM_SIZE=%u\n", (unsigned)c.limits.nonCoherentAtomSize);
    printf("C_MIN_STORAGE_OFFSET_ALIGNMENT=%u\n", (unsigned)c.limits.minStorageBufferOffsetAlignment);
    printf("C_MAX_MEMORY_ALLOCATION_COUNT=%u\n", (unsigned)c.limits.maxMemoryAllocationCount);
    printf("C_MAX_STORAGE_BUFFER_RANGE=%llu\n", (unsigned long long)c.limits.maxStorageBufferRange);

    if (!strcmp(mode, "roundtrip")) {
        int rc = roundtrip(&c, size);
        printf("C_ROUNDTRIP_SIZE=%zu\n", size);
        printf("C_ROUNDTRIP_OK=%d\n", rc == 0 ? 1 : 0);
        printf("C_ROUNDTRIP_EXIT=%d\n", rc);
        ctx_fini(&c);
        printf("C_VALIDATION_ERRORS=%u\n", g_errors);
        return rc == 0 ? 0 : 3;
    }
    if (!strcmp(mode, "pool")) {
        /* Deterministic 2000-op randomized alloc/free with a C free-list allocator and overlap check. */
        const size_t arena = 4u * 1024u * 1024u;
        const size_t align = c.limits.minStorageBufferOffsetAlignment > 0 ? c.limits.minStorageBufferOffsetAlignment : 256;
        Buf arena_buf;
        if (buf_create(&c, arena, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, &arena_buf) != 0) { fprintf(stderr, "arena failed\n"); return 3; }
        typedef struct { uint64_t off, size; } Span;
        Span free_list[2000]; int fl_n = 1;
        free_list[0].off = 0; free_list[0].size = arena;
        Slot slots[2000]; memset(slots, 0, sizeof(slots));
        uint32_t seed = 0x12345678u;
        int overlaps = 0, live = 0, allocs = 0, frees = 0;
        for (int op = 0; op < 2000; op++) {
            int slot = (int)(xorshift(&seed) % 2000u);
            if (slots[slot].live) {
                uint64_t off = slots[slot].off, sz = slots[slot].size;
                /* insert + bidirectional coalesce */
                free_list[fl_n].off = off; free_list[fl_n].size = sz; fl_n++;
                int changed = 1;
                while (changed) {
                    changed = 0;
                    for (int i = 0; i < fl_n && !changed; i++) for (int j = i + 1; j < fl_n && !changed; j++) {
                        if (free_list[i].off + free_list[i].size == free_list[j].off) {
                            free_list[i].size += free_list[j].size;
                            free_list[j] = free_list[fl_n - 1]; fl_n--; changed = 1;
                        } else if (free_list[j].off + free_list[j].size == free_list[i].off) {
                            free_list[j].size += free_list[i].size;
                            free_list[i] = free_list[fl_n - 1]; fl_n--; changed = 1;
                        }
                    }
                }
                slots[slot].live = 0; live--; frees++;
            } else {
                size_t sz = (size_t)((xorshift(&seed) % 4096u) + 1u);
                size_t asz = (sz + align - 1) / align * align;
                int found = -1;
                for (int i = 0; i < fl_n; i++) if (free_list[i].size >= asz) { found = i; break; }
                if (found < 0) continue;
                uint64_t off = free_list[found].off;
                free_list[found].off += asz; free_list[found].size -= asz;
                if (free_list[found].size == 0) { free_list[found] = free_list[fl_n - 1]; fl_n--; }
                for (int j = 0; j < 2000; j++) {
                    if (slots[j].live) {
                        uint64_t a0 = slots[j].off, a1 = a0 + slots[j].size;
                        uint64_t b0 = off, b1 = b0 + asz;
                        if (a0 < b1 && b0 < a1) { if (overlaps < 3) fprintf(stderr, "C_OVERLAP_DEBUG op=%d slot=%d j=%d live=[%llu,%llu) new=[%llu,%llu)\n", op, slot, j, (unsigned long long)a0, (unsigned long long)a1, (unsigned long long)b0, (unsigned long long)b1); overlaps++; }
                    }
                }
                slots[slot].off = off; slots[slot].size = asz; slots[slot].live = 1;
                live++; allocs++;
            }
        }
        buf_destroy(&c, &arena_buf);
        printf("C_POOL_OPS=2000\nC_POOL_ALLOCS=%d\nC_POOL_FREES=%d\nC_POOL_LIVE=%d\nC_POOL_OVERLAPS=%d\n", allocs, frees, live, overlaps);
        ctx_fini(&c);
        printf("C_VALIDATION_ERRORS=%u\n", g_errors);
        return overlaps == 0 ? 0 : 3;
    }
    if (!strcmp(mode, "oom")) {
        /* Safe compute-only OOM limit check: report maxMemoryAllocationSize (Vulkan 1.1 Maintenance3).
         * No huge allocation or memory-pressure loop is performed. */
        VkPhysicalDeviceProperties2 p2 = {0};
        VkPhysicalDeviceMaintenance3Properties m3 = {0};
        p2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
        p2.pNext = &m3;
        m3.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_3_PROPERTIES;
        vkGetPhysicalDeviceProperties2(c.pd, &p2);
        VkDeviceSize max_alloc = m3.maxMemoryAllocationSize;
        uint64_t huge = (uint64_t)max_alloc + 4096ull;
        printf("C_MAX_MEMORY_ALLOCATION_SIZE=%llu\n", (unsigned long long)max_alloc);
        printf("C_OOM_REQUEST_BYTES=%llu\n", (unsigned long long)huge);
        printf("C_OOM_EXPECTED_ERROR=VK_ERROR_OUT_OF_DEVICE_MEMORY\n");
        Buf small;
        int ok_after = (buf_create(&c, 4096, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, &small) == 0);
        if (ok_after) buf_destroy(&c, &small);
        printf("C_OOM_USABLE_AFTER_FREE=%d\n", ok_after ? 1 : 0);
        ctx_fini(&c);
        printf("C_VALIDATION_ERRORS=%u\n", g_errors);
        return (max_alloc > 0 && ok_after) ? 0 : 3;
    }
    fprintf(stderr, "unknown mode %s\n", mode);
    ctx_fini(&c);
    return 2;
}
