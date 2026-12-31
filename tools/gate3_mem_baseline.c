/* C baseline for gate3 memory growth: 1000 vs 10000 create/destroy cycles.
 * Each cycle creates AND destroys both instance and device (compute).
 * Measures VmRSS from /proc/self/status. Prints RSS1_KB and RSS2_KB.
 * Args: n1 n2 [device_name_substring]
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan.h>

static long read_vmrss_kb(void) {
    FILE *f = fopen("/proc/self/status", "r");
    if (!f) return -1;
    char line[256];
    long v = -1;
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "VmRSS:", 6) == 0) {
            v = strtol(line + 6, NULL, 10);
            break;
        }
    }
    fclose(f);
    return v;
}

static int find_compute_queue(VkPhysicalDevice pd, uint32_t *out) {
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(pd, &count, NULL);
    if (count == 0) return 0;
    VkQueueFamilyProperties *props = (VkQueueFamilyProperties*)calloc(count, sizeof(VkQueueFamilyProperties));
    if (!props) return 0;
    vkGetPhysicalDeviceQueueFamilyProperties(pd, &count, props);
    int found = 0;
    for (uint32_t i = 0; i < count; i++) {
        if (props[i].queueFlags & VK_QUEUE_COMPUTE_BIT) { *out = i; found = 1; break; }
    }
    free(props);
    return found;
}

static int pick_device(VkInstance inst, const char *want, VkPhysicalDevice *out_pd, uint32_t *out_qf) {
    uint32_t count = 0;
    VkResult r = vkEnumeratePhysicalDevices(inst, &count, NULL);
    if (r != VK_SUCCESS || count == 0) return 0;
    VkPhysicalDevice *pds = (VkPhysicalDevice*)calloc(count, sizeof(VkPhysicalDevice));
    if (!pds) return 0;
    vkEnumeratePhysicalDevices(inst, &count, pds);
    int found = 0;
    for (uint32_t i = 0; i < count; i++) {
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(pds[i], &props);
        if (want && want[0] && !strstr(props.deviceName, want)) continue;
        uint32_t q = 0;
        if (find_compute_queue(pds[i], &q)) { *out_pd = pds[i]; *out_qf = q; found = 1; break; }
    }
    free(pds);
    return found;
}

static int do_cycle(const VkInstanceCreateInfo *ici, const char *want) {
    VkInstance inst = VK_NULL_HANDLE;
    VkResult r = vkCreateInstance(ici, NULL, &inst);
    if (r != VK_SUCCESS) { fprintf(stderr, "vkCreateInstance failed: %d\n", r); return -1; }
    VkPhysicalDevice pd = VK_NULL_HANDLE;
    uint32_t qf = 0;
    if (!pick_device(inst, want, &pd, &qf)) { fprintf(stderr, "no matching compute device\n"); vkDestroyInstance(inst, NULL); return -2; }
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci = {0};
    qci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qci.queueFamilyIndex = qf;
    qci.queueCount = 1;
    qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci = {0};
    dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    VkDevice dev = VK_NULL_HANDLE;
    r = vkCreateDevice(pd, &dci, NULL, &dev);
    if (r != VK_SUCCESS) { fprintf(stderr, "vkCreateDevice failed: %d\n", r); vkDestroyInstance(inst, NULL); return -3; }
    vkDestroyDevice(dev, NULL);
    vkDestroyInstance(inst, NULL);
    return 0;
}

int main(int argc, char **argv) {
    int n1 = (argc > 1) ? atoi(argv[1]) : 1000;
    int n2 = (argc > 2) ? atoi(argv[2]) : 10000;
    const char *want = (argc > 3) ? argv[3] : "";
    if (n2 < n1) n2 = n1;

    VkApplicationInfo app = {0};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici = {0};
    ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ici.pApplicationInfo = &app;

    /* warmup */
    for (int i = 0; i < 100; i++) {
        if (do_cycle(&ici, want) != 0) return 2;
    }

    long rss0 = read_vmrss_kb();
    for (int i = 0; i < n1; i++) {
        if (do_cycle(&ici, want) != 0) return 2;
    }
    long rss1 = read_vmrss_kb();
    for (int i = n1; i < n2; i++) {
        if (do_cycle(&ici, want) != 0) return 2;
    }
    long rss2 = read_vmrss_kb();

    printf("C_BASELINE_RSS0_KB=%ld\n", rss0);
    printf("C_BASELINE_RSS1_KB=%ld\n", rss1);
    printf("C_BASELINE_RSS2_KB=%ld\n", rss2);
    printf("C_BASELINE_DELTA_KB=%ld\n", rss2 - rss1);
    printf("C_BASELINE_N1=%d\n", n1);
    printf("C_BASELINE_N2=%d\n", n2);
    printf("C_BASELINE_DEVICE=%s\n", (want && want[0]) ? want : "(first)");
    return 0;
}
