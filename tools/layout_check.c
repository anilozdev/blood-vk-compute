#include <stdio.h>
#include <stddef.h>
#include <vulkan/vulkan.h>
#define P(S) printf("sizeof(%s)=%zu\n", #S, sizeof(S))
#define O(S,F) printf("offsetof(%s,%s)=%zu\n", #S, #F, offsetof(S,F))
int main(void){
P(VkApplicationInfo);P(VkInstanceCreateInfo);P(VkDeviceQueueCreateInfo);P(VkDeviceCreateInfo);
P(VkPhysicalDeviceFeatures);P(VkPhysicalDeviceProperties);P(VkQueueFamilyProperties);
P(VkMemoryAllocateInfo);P(VkBufferCreateInfo);P(VkMappedMemoryRange);
P(VkDescriptorSetLayoutBinding);P(VkDescriptorSetLayoutCreateInfo);P(VkDescriptorPoolSize);P(VkDescriptorPoolCreateInfo);
P(VkDescriptorSetAllocateInfo);P(VkDescriptorBufferInfo);P(VkWriteDescriptorSet);
P(VkPushConstantRange);P(VkPipelineLayoutCreateInfo);P(VkShaderModuleCreateInfo);
P(VkComputePipelineCreateInfo);P(VkCommandPoolCreateInfo);P(VkCommandBufferAllocateInfo);
P(VkCommandBufferBeginInfo);P(VkSubmitInfo);P(VkFenceCreateInfo);
P(VkBufferMemoryBarrier);P(VkMemoryBarrier);
P(VkImageMemoryBarrier);P(VkSamplerCreateInfo);P(VkBufferCopy);
P(VkPhysicalDeviceMemoryProperties);P(VkPhysicalDeviceLimits);
P(VkPipelineShaderStageCreateInfo);P(VkSpecializationInfo);P(VkSpecializationMapEntry);
P(VkBufferImageCopy);P(VkImageCreateInfo);P(VkImageViewCreateInfo);
P(VkDescriptorImageInfo);P(VkSamplerCreateInfo);
P(VkDebugUtilsMessengerCreateInfoEXT);P(VkValidationFeaturesEXT);
O(VkApplicationInfo,sType);O(VkInstanceCreateInfo,sType);O(VkDeviceCreateInfo,pQueueCreateInfos);
O(VkBufferCreateInfo,size);O(VkMemoryAllocateInfo,allocationSize);
O(VkWriteDescriptorSet,dstBinding);O(VkWriteDescriptorSet,descriptorType);
O(VkSubmitInfo,pCommandBuffers);O(VkComputePipelineCreateInfo,stage);
O(VkDescriptorPoolSize,type);O(VkDescriptorSetLayoutBinding,binding);
O(VkCommandBufferBeginInfo,flags);O(VkFenceCreateInfo,flags);
printf("layout_check: OK\n"); return 0; }
