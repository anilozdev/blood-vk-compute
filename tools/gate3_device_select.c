/* gate3: list devices and confirm a named device is selectable. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan.h>

static int contains_ci(const char *hay, const char *needle) {
    if (!hay || !needle) return 0;
    size_t hn = strlen(hay), nn = strlen(needle);
    if (nn == 0) return 1;
    for (size_t i = 0; i + nn <= hn; i++) {
        size_t j = 0;
        while (j < nn) {
            char a = hay[i+j]; char b = needle[j];
            if (a >= 'A' && a <= 'Z') a = (char)(a - 'A' + 'a');
            if (b >= 'A' && b <= 'Z') b = (char)(b - 'A' + 'a');
            if (a != b) break;
            j++;
        }
        if (j == nn) return 1;
    }
    return 0;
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

int main(int argc, char **argv) {
    const char *need = (argc > 1) ? argv[1] : "";
    VkApplicationInfo app = {0};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici = {0};
    ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ici.pApplicationInfo = &app;
    VkInstance inst = VK_NULL_HANDLE;
    VkResult r = vkCreateInstance(&ici, NULL, &inst);
    if (r != VK_SUCCESS) { fprintf(stderr, "vkCreateInstance failed: %d\n", (int)r); return 2; }

    uint32_t count = 0;
    r = vkEnumeratePhysicalDevices(inst, &count, NULL);
    if (r != VK_SUCCESS || count == 0) { fprintf(stderr, "no devices\n"); vkDestroyInstance(inst, NULL); return 3; }
    VkPhysicalDevice *pds = (VkPhysicalDevice*)calloc(count, sizeof(VkPhysicalDevice));
    if (!pds) { vkDestroyInstance(inst, NULL); return 4; }
    vkEnumeratePhysicalDevices(inst, &count, pds);

    int found = 0;
    for (uint32_t i = 0; i < count; i++) {
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(pds[i], &props);
        printf("DEVICE[%u] name=%s type=%u\n", i, props.deviceName, (unsigned)props.deviceType);
        if (contains_ci(props.deviceName, need)) {
            uint32_t qf = 0;
            if (!find_compute_queue(pds[i], &qf)) { fprintf(stderr, "no compute queue\n"); continue; }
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
            VkResult dr = vkCreateDevice(pds[i], &dci, NULL, &dev);
            if (dr != VK_SUCCESS) { fprintf(stderr, "vkCreateDevice failed: %d\n", (int)dr); continue; }
            printf("SELECTED name=%s qf=%u\n", props.deviceName, qf);
            vkDestroyDevice(dev, NULL);
            found = 1;
            break;
        }
    }
    free(pds);
    vkDestroyInstance(inst, NULL);
    if (!found) { fprintf(stderr, "device not found: %s\n", need); return 1; }
    return 0;
}
