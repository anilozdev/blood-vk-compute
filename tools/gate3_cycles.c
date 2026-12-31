/* gate3: 1000 create/destroy cycles with validation, zero errors. */
#include <stdio.h>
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

static int has_layer(const char *name) {
    uint32_t n = 0;
    if (vkEnumerateInstanceLayerProperties(&n, NULL) != VK_SUCCESS) return 0;
    if (n == 0) return 0;
    VkLayerProperties *p = (VkLayerProperties*)calloc(n, sizeof(VkLayerProperties));
    if (!p) return 0;
    vkEnumerateInstanceLayerProperties(&n, p);
    int ok = 0;
    for (uint32_t i = 0; i < n; i++) if (strcmp(p[i].layerName, name) == 0) { ok = 1; break; }
    free(p);
    return ok;
}

int main(int argc, char **argv) {
    int cycles = (argc > 1) ? atoi(argv[1]) : 1000;
    const char *want = (argc > 2) ? argv[2] : ""; /* optional device name filter */
    int use_validation = has_layer("VK_LAYER_KHRONOS_validation");
    printf("cycles=%d validation=%d\n", cycles, use_validation);

    const char *layers[] = {"VK_LAYER_KHRONOS_validation"};
    const char *exts[] = {VK_EXT_DEBUG_UTILS_EXTENSION_NAME};

    for (int c = 0; c < cycles; c++) {
        VkApplicationInfo app = {0};
        app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        app.apiVersion = VK_API_VERSION_1_1;

        VkDebugUtilsMessengerCreateInfoEXT dmci = {0};
        dmci.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        dmci.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT;
        dmci.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        dmci.pfnUserCallback = dbg_cb;

        VkInstanceCreateInfo ici = {0};
        ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        ici.pApplicationInfo = &app;
        if (use_validation) {
            ici.enabledLayerCount = 1;
            ici.ppEnabledLayerNames = layers;
            ici.enabledExtensionCount = 1;
            ici.ppEnabledExtensionNames = exts;
            ici.pNext = &dmci;
        }

        VkInstance inst = VK_NULL_HANDLE;
        VkResult r = vkCreateInstance(&ici, NULL, &inst);
        if (r != VK_SUCCESS) { fprintf(stderr, "vkCreateInstance failed: %d cycle=%d\n", (int)r, c); return 2; }

        VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;
        if (use_validation) {
            PFN_vkCreateDebugUtilsMessengerEXT pfnCreate = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(inst, "vkCreateDebugUtilsMessengerEXT");
            if (pfnCreate) pfnCreate(inst, &dmci, NULL, &messenger);
        }

        uint32_t count = 0;
        r = vkEnumeratePhysicalDevices(inst, &count, NULL);
        if (r != VK_SUCCESS || count == 0) { fprintf(stderr, "no devices cycle=%d\n", c); return 3; }
        VkPhysicalDevice *pds = (VkPhysicalDevice*)calloc(count, sizeof(VkPhysicalDevice));
        vkEnumeratePhysicalDevices(inst, &count, pds);
        /* pick device: if want is set, match name; else first compute-capable */
        VkPhysicalDevice chosen = VK_NULL_HANDLE;
        uint32_t qf = 0;
        for (uint32_t i = 0; i < count; i++) {
            VkPhysicalDeviceProperties props;
            vkGetPhysicalDeviceProperties(pds[i], &props);
            if (want && want[0]) {
                /* simple contains */
                if (!strstr(props.deviceName, want)) continue;
            }
            uint32_t q = 0;
            if (find_compute_queue(pds[i], &q)) { chosen = pds[i]; qf = q; break; }
        }
        free(pds);
        if (chosen == VK_NULL_HANDLE) { fprintf(stderr, "no compute device\n"); return 4; }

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
        r = vkCreateDevice(chosen, &dci, NULL, &dev);
        if (r != VK_SUCCESS) { fprintf(stderr, "vkCreateDevice failed: %d cycle=%d\n", (int)r, c); return 5; }
        vkDestroyDevice(dev, NULL);

        if (messenger) {
            PFN_vkDestroyDebugUtilsMessengerEXT pfnDestroy = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(inst, "vkDestroyDebugUtilsMessengerEXT");
            if (pfnDestroy) pfnDestroy(inst, messenger, NULL);
        }
        vkDestroyInstance(inst, NULL);
    }

    printf("CYCLES_OK=%d\n", cycles);
    printf("VALIDATION_ERRORS=%u\n", g_errors);
    if (g_errors != 0) { fprintf(stderr, "validation errors detected\n"); return 10; }
    return 0;
}
