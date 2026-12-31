/* gate3 negative control: skip one destroy call => must be detected. */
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
    uint32_t n=0; if (vkEnumerateInstanceLayerProperties(&n,NULL)!=VK_SUCCESS) return 0;
    VkLayerProperties *p=(VkLayerProperties*)calloc(n,sizeof(VkLayerProperties)); if(!p) return 0;
    vkEnumerateInstanceLayerProperties(&n,p);
    int ok=0; for(uint32_t i=0;i<n;i++) if(strcmp(p[i].layerName,name)==0){ok=1;break;} free(p); return ok;
}
static int find_compute_queue(VkPhysicalDevice pd, uint32_t *out) {
    uint32_t count=0; vkGetPhysicalDeviceQueueFamilyProperties(pd,&count,NULL);
    if(count==0) return 0;
    VkQueueFamilyProperties *props=(VkQueueFamilyProperties*)calloc(count,sizeof(VkQueueFamilyProperties)); if(!props) return 0;
    vkGetPhysicalDeviceQueueFamilyProperties(pd,&count,props);
    int found=0; for(uint32_t i=0;i<count;i++){ if(props[i].queueFlags&VK_QUEUE_COMPUTE_BIT){*out=i;found=1;break;} }
    free(props); return found;
}
static uint32_t find_mem(VkPhysicalDevice pd, uint32_t bits, VkMemoryPropertyFlags flags) {
    VkPhysicalDeviceMemoryProperties mp; vkGetPhysicalDeviceMemoryProperties(pd,&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++) if((bits&(1u<<i)) && (mp.memoryTypes[i].propertyFlags&flags)==flags) return i;
    return UINT32_MAX;
}

int main(int argc, char **argv) {
    int skip_destroy = 0;
    for (int i=1;i<argc;i++) if (strcmp(argv[i],"--skip-destroy")==0) skip_destroy = 1;
    int use_validation = has_layer("VK_LAYER_KHRONOS_validation");
    if (!use_validation) { fprintf(stderr, "validation layer not available\n"); return 2; }
    const char *layers[] = {"VK_LAYER_KHRONOS_validation"};
    const char *exts[] = {VK_EXT_DEBUG_UTILS_EXTENSION_NAME};

    VkApplicationInfo app={0}; app.sType=VK_STRUCTURE_TYPE_APPLICATION_INFO; app.apiVersion=VK_API_VERSION_1_1;
    VkDebugUtilsMessengerCreateInfoEXT dmci={0};
    dmci.sType=VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    dmci.messageSeverity=VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    dmci.messageType=VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT|VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;
    dmci.pfnUserCallback=dbg_cb;
    VkInstanceCreateInfo ici={0}; ici.sType=VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO; ici.pApplicationInfo=&app;
    ici.enabledLayerCount=1; ici.ppEnabledLayerNames=layers; ici.enabledExtensionCount=1; ici.ppEnabledExtensionNames=exts; ici.pNext=&dmci;

    VkInstance inst=VK_NULL_HANDLE;
    VkResult r = vkCreateInstance(&ici,NULL,&inst);
    if (r!=VK_SUCCESS) { fprintf(stderr,"vkCreateInstance failed %d\n",(int)r); return 2; }
    VkDebugUtilsMessengerEXT messenger=VK_NULL_HANDLE;
    PFN_vkCreateDebugUtilsMessengerEXT pfnCreate=(PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(inst,"vkCreateDebugUtilsMessengerEXT");
    if (pfnCreate) pfnCreate(inst,&dmci,NULL,&messenger);

    uint32_t count=0; vkEnumeratePhysicalDevices(inst,&count,NULL);
    VkPhysicalDevice *pds=(VkPhysicalDevice*)calloc(count,sizeof(VkPhysicalDevice)); vkEnumeratePhysicalDevices(inst,&count,pds);
    VkPhysicalDevice pd=pds[0]; free(pds);
    uint32_t qf=0; if(!find_compute_queue(pd,&qf)){ fprintf(stderr,"no qf\n"); return 3; }
    float prio=1.0f; VkDeviceQueueCreateInfo qci={0}; qci.sType=VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO; qci.queueFamilyIndex=qf; qci.queueCount=1; qci.pQueuePriorities=&prio;
    VkDeviceCreateInfo dci={0}; dci.sType=VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO; dci.queueCreateInfoCount=1; dci.pQueueCreateInfos=&qci;
    VkDevice dev=VK_NULL_HANDLE; r=vkCreateDevice(pd,&dci,NULL,&dev);
    if (r!=VK_SUCCESS){ fprintf(stderr,"vkCreateDevice failed %d\n",(int)r); return 4; }

    /* create a buffer so we have something to leak */
    VkBufferCreateInfo bci={0}; bci.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO; bci.size=256; bci.usage=VK_BUFFER_USAGE_STORAGE_BUFFER_BIT; bci.sharingMode=VK_SHARING_MODE_EXCLUSIVE;
    VkBuffer buf=VK_NULL_HANDLE; r=vkCreateBuffer(dev,&bci,NULL,&buf);
    if (r!=VK_SUCCESS){ fprintf(stderr,"vkCreateBuffer failed %d\n",(int)r); return 5; }
    VkMemoryRequirements req; vkGetBufferMemoryRequirements(dev,buf,&req);
    uint32_t mt = find_mem(pd, req.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (mt==UINT32_MAX) mt = find_mem(pd, req.memoryTypeBits, 0);
    VkMemoryAllocateInfo mai={0}; mai.sType=VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO; mai.allocationSize=req.size; mai.memoryTypeIndex=mt;
    VkDeviceMemory mem=VK_NULL_HANDLE; r=vkAllocateMemory(dev,&mai,NULL,&mem);
    if (r!=VK_SUCCESS){ fprintf(stderr,"vkAllocateMemory failed %d\n",(int)r); return 6; }
    vkBindBufferMemory(dev,buf,mem,0);

    if (skip_destroy) {
        /* INTENTIONAL LEAK: skip vkDestroyBuffer (memory still bound) */
        printf("SKIPPED_DESTROY_BUFFER=1\n");
    } else {
        vkDestroyBuffer(dev,buf,NULL);
    }
    vkFreeMemory(dev,mem,NULL);

    /* destroy device while buffer may be leaked -> validation should catch */
    vkDestroyDevice(dev,NULL);

    if (messenger) { PFN_vkDestroyDebugUtilsMessengerEXT pfnDestroy=(PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(inst,"vkDestroyDebugUtilsMessengerEXT"); if(pfnDestroy) pfnDestroy(inst,messenger,NULL); }
    vkDestroyInstance(inst,NULL);

    printf("VALIDATION_ERRORS=%u\n", g_errors);
    if (g_errors != 0) { fprintf(stderr,"validation errors detected\n"); return 10; }
    return 0;
}
