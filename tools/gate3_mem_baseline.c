/* C baseline for gate3 memory growth: 1000 vs 10000 create/destroy cycles.
 * Measures VmRSS from /proc/self/status. Prints RSS1_KB and RSS2_KB.
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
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

int main(int argc, char **argv) {
    int n1 = (argc > 1) ? atoi(argv[1]) : 1000;
    int n2 = (argc > 2) ? atoi(argv[2]) : 10000;
    if (n2 < n1) n2 = n1;

    VkApplicationInfo app = {0};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici = {0};
    ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ici.pApplicationInfo = &app;

    /* warmup */
    for (int i = 0; i < 100; i++) {
        VkInstance inst = VK_NULL_HANDLE;
        VkResult r = vkCreateInstance(&ici, NULL, &inst);
        if (r != VK_SUCCESS) { fprintf(stderr, "vkCreateInstance failed: %d\n", r); return 2; }
        vkDestroyInstance(inst, NULL);
    }

    long rss0 = read_vmrss_kb();
    for (int i = 0; i < n1; i++) {
        VkInstance inst = VK_NULL_HANDLE;
        VkResult r = vkCreateInstance(&ici, NULL, &inst);
        if (r != VK_SUCCESS) { fprintf(stderr, "vkCreateInstance failed: %d\n", r); return 2; }
        vkDestroyInstance(inst, NULL);
    }
    long rss1 = read_vmrss_kb();
    for (int i = n1; i < n2; i++) {
        VkInstance inst = VK_NULL_HANDLE;
        VkResult r = vkCreateInstance(&ici, NULL, &inst);
        if (r != VK_SUCCESS) { fprintf(stderr, "vkCreateInstance failed: %d\n", r); return 2; }
        vkDestroyInstance(inst, NULL);
    }
    long rss2 = read_vmrss_kb();

    printf("C_BASELINE_RSS0_KB=%ld\n", rss0);
    printf("C_BASELINE_RSS1_KB=%ld\n", rss1);
    printf("C_BASELINE_RSS2_KB=%ld\n", rss2);
    printf("C_BASELINE_DELTA_KB=%ld\n", rss2 - rss1);
    printf("C_BASELINE_N1=%d\n", n1);
    printf("C_BASELINE_N2=%d\n", n2);
    return 0;
}
