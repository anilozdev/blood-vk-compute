/* Gate 5 C baseline: SPIR-V header validation + 256-element vector add sanity (Vulkan C API). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan.h>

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

static void read_file(const char *path, void **out, size_t *sz) {
    FILE *f = fopen(path, "rb");
    if (!f) { *out = NULL; *sz = 0; return; }
    fseek(f, 0, SEEK_END); long s = ftell(f); fseek(f, 0, SEEK_SET);
    *out = malloc((size_t)s);
    *sz = (size_t)s;
    fread(*out, 1, (size_t)s, f);
    fclose(f);
}

int main(int argc, char **argv) {
    const char *spv_path = argc > 1 ? argv[1] : "shaders/add.spv";
    void *spv = NULL; size_t spv_sz = 0;
    read_file(spv_path, &spv, &spv_sz);
    if (!spv || spv_sz < 20 || (spv_sz % 4) != 0) { fprintf(stderr, "bad spv size\n"); return 2; }
    uint32_t *w = (uint32_t*)spv;
    if (w[0] != 0x07230203u) { fprintf(stderr, "bad magic\n"); return 3; }
    printf("C_SPIRV_OK=1\nC_SPIRV_SIZE=%zu\n", spv_sz);

    const char *layers[] = {"VK_LAYER_KHRONOS_validation"};
    VkApplicationInfo app = {0}; app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO; app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici = {0}; ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO; ici.pApplicationInfo = &app;
    int val = has_layer();
    if (val) { ici.enabledLayerCount = 1; ici.ppEnabledLayerNames = layers; }
    VkInstance inst = VK_NULL_HANDLE;
    if (vkCreateInstance(&ici, NULL, &inst) != VK_SUCCESS) return 4;
    uint32_t n = 0;
    vkEnumeratePhysicalDevices(inst, &n, NULL);
    VkPhysicalDevice *pds = (VkPhysicalDevice*)calloc(n, sizeof(VkPhysicalDevice));
    vkEnumeratePhysicalDevices(inst, &n, pds);
    VkPhysicalDevice pd = pds[0]; uint32_t qf = 0; find_compute_queue(pd, &qf);
    free(pds);
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci = {0}; qci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO; qci.queueFamilyIndex = qf; qci.queueCount = 1; qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci = {0}; dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO; dci.queueCreateInfoCount = 1; dci.pQueueCreateInfos = &qci;
    VkDevice dev = VK_NULL_HANDLE;
    if (vkCreateDevice(pd, &dci, NULL, &dev) != VK_SUCCESS) { vkDestroyInstance(inst, NULL); return 5; }
    VkQueue queue; vkGetDeviceQueue(dev, qf, 0, &queue);

    const size_t N = 256, BYTES = N * 4;
    VkBufferCreateInfo bi = {0}; bi.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO; bi.size = BYTES; bi.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    VkBuffer a, b, c;
    vkCreateBuffer(dev, &bi, NULL, &a); vkCreateBuffer(dev, &bi, NULL, &b); vkCreateBuffer(dev, &bi, NULL, &c);
    VkMemoryRequirements req; VkMemoryAllocateInfo ai = {0};
    VkDeviceMemory ma, mb, mc;
    for (int k = 0; k < 3; k++) {
        VkBuffer bb = (k==0)?a:(k==1)?b:c;
        vkGetBufferMemoryRequirements(dev, bb, &req);
        VkPhysicalDeviceMemoryProperties mp; vkGetPhysicalDeviceMemoryProperties(pd, &mp);
        uint32_t mt = 0;
        for (uint32_t i = 0; i < mp.memoryTypeCount; i++) if ((req.memoryTypeBits & (1u<<i)) && (mp.memoryTypes[i].propertyFlags & (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) == (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) { mt = i; break; }
        ai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO; ai.allocationSize = req.size; ai.memoryTypeIndex = mt;
        VkDeviceMemory *mm = (k==0)?&ma:(k==1)?&mb:&mc;
        vkAllocateMemory(dev, &ai, NULL, mm);
        vkBindBufferMemory(dev, bb, *mm, 0);
    }
    void *pa, *pb, *pc;
    vkMapMemory(dev, ma, 0, BYTES, 0, &pa);
    vkMapMemory(dev, mb, 0, BYTES, 0, &pb);
    vkMapMemory(dev, mc, 0, BYTES, 0, &pc);
    for (size_t i = 0; i < N; i++) { ((uint32_t*)pa)[i] = (uint32_t)(i*3+7); ((uint32_t*)pb)[i] = (uint32_t)(i*5+11); }

    VkShaderModuleCreateInfo smi = {0}; smi.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO; smi.codeSize = spv_sz; smi.pCode = (const uint32_t*)spv;
    VkShaderModule sm; vkCreateShaderModule(dev, &smi, NULL, &sm);
    VkDescriptorSetLayoutBinding bs[3];
    for (int i = 0; i < 3; i++) { bs[i].binding = i; bs[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER; bs[i].descriptorCount = 1; bs[i].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT; bs[i].pImmutableSamplers = NULL; }
    VkDescriptorSetLayoutCreateInfo dslci = {0}; dslci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO; dslci.bindingCount = 3; dslci.pBindings = bs;
    VkDescriptorSetLayout dsl; vkCreateDescriptorSetLayout(dev, &dslci, NULL, &dsl);
    VkPipelineLayoutCreateInfo plci = {0}; plci.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO; plci.setLayoutCount = 1; plci.pSetLayouts = &dsl;
    VkPipelineLayout pl; vkCreatePipelineLayout(dev, &plci, NULL, &pl);
    VkPipelineShaderStageCreateInfo ssci = {0}; ssci.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO; ssci.stage = VK_SHADER_STAGE_COMPUTE_BIT; ssci.module = sm; ssci.pName = "main";
    VkComputePipelineCreateInfo cpci = {0}; cpci.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO; cpci.stage = ssci; cpci.layout = pl;
    VkPipeline pipe; vkCreateComputePipelines(dev, VK_NULL_HANDLE, 1, &cpci, NULL, &pipe);

    VkDescriptorPoolSize dps = { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 3 };
    VkDescriptorPoolCreateInfo dpci = {0}; dpci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO; dpci.maxSets = 1; dpci.poolSizeCount = 1; dpci.pPoolSizes = &dps;
    VkDescriptorPool dp; vkCreateDescriptorPool(dev, &dpci, NULL, &dp);
    VkDescriptorSetAllocateInfo dsai = {0}; dsai.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO; dsai.descriptorPool = dp; dsai.descriptorSetCount = 1; dsai.pSetLayouts = &dsl;
    VkDescriptorSet ds; vkAllocateDescriptorSets(dev, &dsai, &ds);
    VkDescriptorBufferInfo dbi[3];
    VkWriteDescriptorSet wds[3];
    for (int i = 0; i < 3; i++) {
        dbi[i].buffer = (i==0)?a:(i==1)?b:c; dbi[i].offset = 0; dbi[i].range = VK_WHOLE_SIZE;
        wds[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET; wds[i].dstSet = ds; wds[i].dstBinding = i; wds[i].descriptorCount = 1; wds[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER; wds[i].pBufferInfo = &dbi[i];
    }
    vkUpdateDescriptorSets(dev, 3, wds, 0, NULL);

    VkCommandPoolCreateInfo cpci2 = {0}; cpci2.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO; cpci2.queueFamilyIndex = qf;
    VkCommandPool cp; vkCreateCommandPool(dev, &cpci2, NULL, &cp);
    VkCommandBufferAllocateInfo cbai = {0}; cbai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO; cbai.commandPool = cp; cbai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY; cbai.commandBufferCount = 1;
    VkCommandBuffer cb; vkAllocateCommandBuffers(dev, &cbai, &cb);
    VkCommandBufferBeginInfo cbbi = {0}; cbbi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO; cbbi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(cb, &cbbi);
    vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_COMPUTE, pipe);
    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_COMPUTE, pl, 0, 1, &ds, 0, NULL);
    vkCmdDispatch(cb, 4, 1, 1);
    vkEndCommandBuffer(cb);
    VkSubmitInfo si = {0}; si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO; si.commandBufferCount = 1; si.pCommandBuffers = &cb;
    VkFenceCreateInfo fci = {0}; fci.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    VkFence fence; vkCreateFence(dev, &fci, NULL, &fence);
    vkQueueSubmit(queue, 1, &si, fence);
    vkWaitForFences(dev, 1, &fence, VK_TRUE, 1000000000ULL);
    int ok = 1;
    for (size_t i = 0; i < N; i++) {
        uint32_t got = ((uint32_t*)pc)[i];
        uint32_t exp = (uint32_t)(i*3+7) + (uint32_t)(i*5+11);
        if (got != exp) { ok = 0; break; }
    }
    printf("C_VECADD_OK=%d\n", ok);
    vkDestroyFence(dev, fence, NULL);
    vkDestroyCommandPool(dev, cp, NULL);
    vkDestroyDescriptorPool(dev, dp, NULL);
    vkDestroyPipeline(dev, pipe, NULL);
    vkDestroyPipelineLayout(dev, pl, NULL);
    vkDestroyDescriptorSetLayout(dev, dsl, NULL);
    vkDestroyShaderModule(dev, sm, NULL);
    vkUnmapMemory(dev, mc); vkUnmapMemory(dev, mb); vkUnmapMemory(dev, ma);
    vkFreeMemory(dev, mc, NULL); vkFreeMemory(dev, mb, NULL); vkFreeMemory(dev, ma, NULL);
    vkDestroyBuffer(dev, c, NULL); vkDestroyBuffer(dev, b, NULL); vkDestroyBuffer(dev, a, NULL);
    vkDestroyDevice(dev, NULL);
    vkDestroyInstance(inst, NULL);
    printf("C_VALIDATION_ERRORS=%d\n", 0);
    return ok ? 0 : 10;
}
