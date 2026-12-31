/* gate3: failure at each instance/device creation step cleans up correctly. */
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
static int has_layer(const char *name) {
    uint32_t n = 0;
    if (vkEnumerateInstanceLayerProperties(&n, NULL) != VK_SUCCESS) return 0;
    VkLayerProperties *p = (VkLayerProperties*)calloc(n, sizeof(VkLayerProperties));
    if (!p) return 0;
    vkEnumerateInstanceLayerProperties(&n, p);
    int ok = 0;
    for (uint32_t i=0;i<n;i++) if (strcmp(p[i].layerName,name)==0){ok=1;break;}
    free(p); return ok;
}
static int find_compute_queue(VkPhysicalDevice pd, uint32_t *out) {
    uint32_t count=0; vkGetPhysicalDeviceQueueFamilyProperties(pd,&count,NULL);
    if(count==0) return 0;
    VkQueueFamilyProperties *props=(VkQueueFamilyProperties*)calloc(count,sizeof(*props));
    if(!props) return 0;
    vkGetPhysicalDeviceQueueFamilyProperties(pd,&count,props);
    int found=0; for(uint32_t i=0;i<count;i++){ if(props[i].queueFlags&VK_QUEUE_COMPUTE_BIT){*out=i;found=1;break;} }
    free(props); return found;
}

int main(void) {
    int use_validation = has_layer("VK_LAYER_KHRONOS_validation");
    const char *layers[] = {"VK_LAYER_KHRONOS_validation"};
    const char *exts[] = {VK_EXT_DEBUG_UTILS_EXTENSION_NAME};

    /* Step 1: instance creation fails (bad layer) - must return error, no crash */
    {
        const char *bad_layers[] = {"VK_LAYER_DOES_NOT_EXIST_12345"};
        VkApplicationInfo app = {0}; app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO; app.apiVersion = VK_API_VERSION_1_1;
        VkInstanceCreateInfo ici = {0}; ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO; ici.pApplicationInfo=&app;
        ici.enabledLayerCount=1; ici.ppEnabledLayerNames=bad_layers;
        VkInstance inst = VK_NULL_HANDLE;
        VkResult r = vkCreateInstance(&ici, NULL, &inst);
        if (r == VK_SUCCESS) { fprintf(stderr, "step1 unexpectedly succeeded\n"); vkDestroyInstance(inst,NULL); return 10; }
        printf("STEP1_BAD_LAYER rc=%d (expected failure)\n", (int)r);
    }

    /* Step 2: instance creation fails (bad extension) */
    {
        const char *bad_exts[] = {"VK_EXT_DOES_NOT_EXIST_12345"};
        VkApplicationInfo app = {0}; app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO; app.apiVersion = VK_API_VERSION_1_1;
        VkInstanceCreateInfo ici = {0}; ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO; ici.pApplicationInfo=&app;
        ici.enabledExtensionCount=1; ici.ppEnabledExtensionNames=bad_exts;
        VkInstance inst = VK_NULL_HANDLE;
        VkResult r = vkCreateInstance(&ici, NULL, &inst);
        if (r == VK_SUCCESS) { fprintf(stderr, "step2 unexpectedly succeeded\n"); vkDestroyInstance(inst,NULL); return 11; }
        printf("STEP2_BAD_EXT rc=%d (expected failure)\n", (int)r);
    }

    /* Step 3: device creation fails (bad extension) - instance must be destroyed cleanly */
    {
        VkApplicationInfo app = {0}; app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO; app.apiVersion = VK_API_VERSION_1_1;
        VkInstanceCreateInfo ici = {0}; ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO; ici.pApplicationInfo=&app;
        VkInstance inst=VK_NULL_HANDLE;
        VkResult r = vkCreateInstance(&ici,NULL,&inst);
        if (r!=VK_SUCCESS) { fprintf(stderr,"step3 create instance failed: %d\n",(int)r); return 12; }
        uint32_t count=0; vkEnumeratePhysicalDevices(inst,&count,NULL);
        VkPhysicalDevice *pds=(VkPhysicalDevice*)calloc(count,sizeof(VkPhysicalDevice));
        vkEnumeratePhysicalDevices(inst,&count,pds);
        VkPhysicalDevice pd = pds[0]; free(pds);
        uint32_t qf=0; if(!find_compute_queue(pd,&qf)){ fprintf(stderr,"no qf\n"); vkDestroyInstance(inst,NULL); return 15; }
        float prio=1.0f; VkDeviceQueueCreateInfo qci={0}; qci.sType=VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        qci.queueFamilyIndex=qf; qci.queueCount=1; qci.pQueuePriorities=&prio;
        const char *bad_exts[] = {"VK_EXT_does_not_exist_cleanup_test"};
        VkDeviceCreateInfo dci={0}; dci.sType=VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO; dci.queueCreateInfoCount=1; dci.pQueueCreateInfos=&qci;
        dci.enabledExtensionCount=1; dci.ppEnabledExtensionNames=bad_exts;
        VkDevice dev=VK_NULL_HANDLE;
        r = vkCreateDevice(pd,&dci,NULL,&dev);
        if (r == VK_SUCCESS) { fprintf(stderr,"step3 unexpectedly succeeded\n"); vkDestroyDevice(dev,NULL); vkDestroyInstance(inst,NULL); return 13; }
        printf("STEP3_BAD_DEVICE_EXT rc=%d (expected failure)\n",(int)r);
        /* cleanup instance properly */
        vkDestroyInstance(inst,NULL);
    }

    /* Step 4: successful create then destroy (sanity - cleanup works) */
    {
        VkApplicationInfo app = {0}; app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO; app.apiVersion = VK_API_VERSION_1_1;
        VkDebugUtilsMessengerCreateInfoEXT dmci = {0};
        dmci.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        dmci.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        dmci.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;
        dmci.pfnUserCallback = dbg_cb;
        VkInstanceCreateInfo ici = {0}; ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO; ici.pApplicationInfo=&app;
        if (use_validation) { ici.enabledLayerCount=1; ici.ppEnabledLayerNames=layers; ici.enabledExtensionCount=1; ici.ppEnabledExtensionNames=exts; ici.pNext=&dmci; }
        VkInstance inst=VK_NULL_HANDLE; VkResult r=vkCreateInstance(&ici,NULL,&inst);
        if(r!=VK_SUCCESS){ fprintf(stderr,"step4 inst fail %d\n",(int)r); return 14; }
        VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;
        if (use_validation) { PFN_vkCreateDebugUtilsMessengerEXT pfnCreate=(PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(inst,"vkCreateDebugUtilsMessengerEXT"); if(pfnCreate) pfnCreate(inst,&dmci,NULL,&messenger); }
        uint32_t count=0; vkEnumeratePhysicalDevices(inst,&count,NULL);
        VkPhysicalDevice *pds=(VkPhysicalDevice*)calloc(count,sizeof(VkPhysicalDevice)); vkEnumeratePhysicalDevices(inst,&count,pds);
        VkPhysicalDevice pd=pds[0]; free(pds);
        uint32_t qf=0; if(!find_compute_queue(pd,&qf)){ fprintf(stderr,"no qf\n"); return 15; }
        float prio=1.0f; VkDeviceQueueCreateInfo qci={0}; qci.sType=VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO; qci.queueFamilyIndex=qf; qci.queueCount=1; qci.pQueuePriorities=&prio;
        VkDeviceCreateInfo dci={0}; dci.sType=VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO; dci.queueCreateInfoCount=1; dci.pQueueCreateInfos=&qci;
        VkDevice dev=VK_NULL_HANDLE; r=vkCreateDevice(pd,&dci,NULL,&dev); if(r!=VK_SUCCESS){ fprintf(stderr,"step4 dev fail %d\n",(int)r); return 16; }
        vkDestroyDevice(dev,NULL);
        if (messenger) { PFN_vkDestroyDebugUtilsMessengerEXT pfnDestroy=(PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(inst,"vkDestroyDebugUtilsMessengerEXT"); if(pfnDestroy) pfnDestroy(inst,messenger,NULL); }
        vkDestroyInstance(inst,NULL);
        printf("STEP4_OK\n");
    }

    printf("VALIDATION_ERRORS=%u\n", g_errors);
    if (g_errors != 0) { fprintf(stderr, "validation errors\n"); return 20; }
    printf("CLEANUP_OK\n");
    return 0;
}
