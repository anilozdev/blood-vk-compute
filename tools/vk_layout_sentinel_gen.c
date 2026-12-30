#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include <vulkan/vulkan.h>
static int g_fail=0;
static void bad(const char*m){ fprintf(stderr,"BAD: %s\n",m); g_fail=1; }
int check_VkApplicationInfo(const uint8_t *p0, const uint8_t *p1){
  VkApplicationInfo a; VkApplicationInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkApplicationInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkApplicationInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkApplicationInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkApplicationInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkApplicationInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkApplicationInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkApplicationInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkApplicationInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkApplicationInfo,p_application_name), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkApplicationInfo.p_application_name"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkApplicationInfo,p_application_name), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkApplicationInfo.p_application_name[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkApplicationInfo,application_version), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkApplicationInfo.application_version"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkApplicationInfo,application_version), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkApplicationInfo.application_version[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkApplicationInfo,p_engine_name), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkApplicationInfo.p_engine_name"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkApplicationInfo,p_engine_name), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkApplicationInfo.p_engine_name[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkApplicationInfo,engine_version), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkApplicationInfo.engine_version"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkApplicationInfo,engine_version), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkApplicationInfo.engine_version[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkApplicationInfo,api_version), sizeof(v)); if(v != (uint32_t)(4102)) bad("VkApplicationInfo.api_version"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkApplicationInfo,api_version), sizeof(v)); if(v != (uint32_t)(4358)) bad("VkApplicationInfo.api_version[1]"); }
  printf("VkApplicationInfo OK size=%zu\n", sizeof(VkApplicationInfo)); return g_fail; }
int check_VkInstanceCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkInstanceCreateInfo a; VkInstanceCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkInstanceCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkInstanceCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkInstanceCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkInstanceCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkInstanceCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkInstanceCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkInstanceCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkInstanceCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkInstanceCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkInstanceCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkInstanceCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkInstanceCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkInstanceCreateInfo,p_application_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkInstanceCreateInfo.p_application_info"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkInstanceCreateInfo,p_application_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkInstanceCreateInfo.p_application_info[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkInstanceCreateInfo,enabled_layer_count), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkInstanceCreateInfo.enabled_layer_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkInstanceCreateInfo,enabled_layer_count), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkInstanceCreateInfo.enabled_layer_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkInstanceCreateInfo,pp_enabled_layer_names), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5)) bad("VkInstanceCreateInfo.pp_enabled_layer_names"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkInstanceCreateInfo,pp_enabled_layer_names), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261)) bad("VkInstanceCreateInfo.pp_enabled_layer_names[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkInstanceCreateInfo,enabled_extension_count), sizeof(v)); if(v != (uint32_t)(4102)) bad("VkInstanceCreateInfo.enabled_extension_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkInstanceCreateInfo,enabled_extension_count), sizeof(v)); if(v != (uint32_t)(4358)) bad("VkInstanceCreateInfo.enabled_extension_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkInstanceCreateInfo,pp_enabled_extension_names), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7)) bad("VkInstanceCreateInfo.pp_enabled_extension_names"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkInstanceCreateInfo,pp_enabled_extension_names), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263)) bad("VkInstanceCreateInfo.pp_enabled_extension_names[1]"); }
  printf("VkInstanceCreateInfo OK size=%zu\n", sizeof(VkInstanceCreateInfo)); return g_fail; }
int check_VkDeviceQueueCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkDeviceQueueCreateInfo a; VkDeviceQueueCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceQueueCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkDeviceQueueCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceQueueCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkDeviceQueueCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceQueueCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDeviceQueueCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceQueueCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDeviceQueueCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceQueueCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDeviceQueueCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceQueueCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDeviceQueueCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceQueueCreateInfo,queue_family_index), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDeviceQueueCreateInfo.queue_family_index"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceQueueCreateInfo,queue_family_index), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDeviceQueueCreateInfo.queue_family_index[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceQueueCreateInfo,queue_count), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkDeviceQueueCreateInfo.queue_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceQueueCreateInfo,queue_count), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkDeviceQueueCreateInfo.queue_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceQueueCreateInfo,p_queue_priorities), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5)) bad("VkDeviceQueueCreateInfo.p_queue_priorities"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceQueueCreateInfo,p_queue_priorities), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261)) bad("VkDeviceQueueCreateInfo.p_queue_priorities[1]"); }
  printf("VkDeviceQueueCreateInfo OK size=%zu\n", sizeof(VkDeviceQueueCreateInfo)); return g_fail; }
int check_VkDeviceCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkDeviceCreateInfo a; VkDeviceCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkDeviceCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkDeviceCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDeviceCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDeviceCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDeviceCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDeviceCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,queue_create_info_count), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDeviceCreateInfo.queue_create_info_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,queue_create_info_count), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDeviceCreateInfo.queue_create_info_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,p_queue_create_infos), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkDeviceCreateInfo.p_queue_create_infos"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,p_queue_create_infos), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkDeviceCreateInfo.p_queue_create_infos[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,enabled_layer_count), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkDeviceCreateInfo.enabled_layer_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,enabled_layer_count), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkDeviceCreateInfo.enabled_layer_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,pp_enabled_layer_names), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6)) bad("VkDeviceCreateInfo.pp_enabled_layer_names"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,pp_enabled_layer_names), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262)) bad("VkDeviceCreateInfo.pp_enabled_layer_names[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,enabled_extension_count), sizeof(v)); if(v != (uint32_t)(4103)) bad("VkDeviceCreateInfo.enabled_extension_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,enabled_extension_count), sizeof(v)); if(v != (uint32_t)(4359)) bad("VkDeviceCreateInfo.enabled_extension_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,pp_enabled_extension_names), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8)) bad("VkDeviceCreateInfo.pp_enabled_extension_names"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,pp_enabled_extension_names), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264)) bad("VkDeviceCreateInfo.pp_enabled_extension_names[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDeviceCreateInfo,p_enabled_features), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 9)) bad("VkDeviceCreateInfo.p_enabled_features"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDeviceCreateInfo,p_enabled_features), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 265)) bad("VkDeviceCreateInfo.p_enabled_features[1]"); }
  printf("VkDeviceCreateInfo OK size=%zu\n", sizeof(VkDeviceCreateInfo)); return g_fail; }
int check_VkQueueFamilyProperties(const uint8_t *p0, const uint8_t *p1){
  VkQueueFamilyProperties a; VkQueueFamilyProperties b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueueFamilyProperties,queue_flags), sizeof(v)); if(v != (uint32_t)(4096)) bad("VkQueueFamilyProperties.queue_flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueueFamilyProperties,queue_flags), sizeof(v)); if(v != (uint32_t)(4352)) bad("VkQueueFamilyProperties.queue_flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueueFamilyProperties,queue_count), sizeof(v)); if(v != (uint32_t)(4097)) bad("VkQueueFamilyProperties.queue_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueueFamilyProperties,queue_count), sizeof(v)); if(v != (uint32_t)(4353)) bad("VkQueueFamilyProperties.queue_count[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueueFamilyProperties,timestamp_valid_bits), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkQueueFamilyProperties.timestamp_valid_bits"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueueFamilyProperties,timestamp_valid_bits), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkQueueFamilyProperties.timestamp_valid_bits[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueueFamilyProperties,min_image_transfer_granularity_width), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_width"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueueFamilyProperties,min_image_transfer_granularity_width), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_width[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueueFamilyProperties,min_image_transfer_granularity_height), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_height"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueueFamilyProperties,min_image_transfer_granularity_height), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_height[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueueFamilyProperties,min_image_transfer_granularity_depth), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_depth"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueueFamilyProperties,min_image_transfer_granularity_depth), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkQueueFamilyProperties.min_image_transfer_granularity_depth[1]"); }
  printf("VkQueueFamilyProperties OK size=%zu\n", sizeof(VkQueueFamilyProperties)); return g_fail; }
int check_VkMemoryRequirements(const uint8_t *p0, const uint8_t *p1){
  VkMemoryRequirements a; VkMemoryRequirements b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryRequirements,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0)) bad("VkMemoryRequirements.size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryRequirements,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256)) bad("VkMemoryRequirements.size[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryRequirements,alignment), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkMemoryRequirements.alignment"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryRequirements,alignment), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkMemoryRequirements.alignment[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryRequirements,memory_type_bits), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkMemoryRequirements.memory_type_bits"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryRequirements,memory_type_bits), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkMemoryRequirements.memory_type_bits[1]"); }
  printf("VkMemoryRequirements OK size=%zu\n", sizeof(VkMemoryRequirements)); return g_fail; }
int check_VkBufferCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkBufferCreateInfo a; VkBufferCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkBufferCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkBufferCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkBufferCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkBufferCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkBufferCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkBufferCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCreateInfo,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkBufferCreateInfo.size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCreateInfo,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkBufferCreateInfo.size[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCreateInfo,usage), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkBufferCreateInfo.usage"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCreateInfo,usage), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkBufferCreateInfo.usage[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCreateInfo,sharing_mode), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkBufferCreateInfo.sharing_mode"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCreateInfo,sharing_mode), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkBufferCreateInfo.sharing_mode[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCreateInfo,queue_family_index_count), sizeof(v)); if(v != (uint32_t)(4102)) bad("VkBufferCreateInfo.queue_family_index_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCreateInfo,queue_family_index_count), sizeof(v)); if(v != (uint32_t)(4358)) bad("VkBufferCreateInfo.queue_family_index_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCreateInfo,p_queue_family_indices), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7)) bad("VkBufferCreateInfo.p_queue_family_indices"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCreateInfo,p_queue_family_indices), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263)) bad("VkBufferCreateInfo.p_queue_family_indices[1]"); }
  printf("VkBufferCreateInfo OK size=%zu\n", sizeof(VkBufferCreateInfo)); return g_fail; }
int check_VkMemoryAllocateInfo(const uint8_t *p0, const uint8_t *p1){
  VkMemoryAllocateInfo a; VkMemoryAllocateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryAllocateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkMemoryAllocateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryAllocateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkMemoryAllocateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryAllocateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkMemoryAllocateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryAllocateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkMemoryAllocateInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryAllocateInfo,allocation_size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkMemoryAllocateInfo.allocation_size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryAllocateInfo,allocation_size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkMemoryAllocateInfo.allocation_size[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryAllocateInfo,memory_type_index), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkMemoryAllocateInfo.memory_type_index"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryAllocateInfo,memory_type_index), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkMemoryAllocateInfo.memory_type_index[1]"); }
  printf("VkMemoryAllocateInfo OK size=%zu\n", sizeof(VkMemoryAllocateInfo)); return g_fail; }
int check_VkMemoryAllocateFlagsInfo(const uint8_t *p0, const uint8_t *p1){
  VkMemoryAllocateFlagsInfo a; VkMemoryAllocateFlagsInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryAllocateFlagsInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkMemoryAllocateFlagsInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryAllocateFlagsInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkMemoryAllocateFlagsInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryAllocateFlagsInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkMemoryAllocateFlagsInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryAllocateFlagsInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkMemoryAllocateFlagsInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryAllocateFlagsInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkMemoryAllocateFlagsInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryAllocateFlagsInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkMemoryAllocateFlagsInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryAllocateFlagsInfo,device_mask), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkMemoryAllocateFlagsInfo.device_mask"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryAllocateFlagsInfo,device_mask), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkMemoryAllocateFlagsInfo.device_mask[1]"); }
  printf("VkMemoryAllocateFlagsInfo OK size=%zu\n", sizeof(VkMemoryAllocateFlagsInfo)); return g_fail; }
int check_VkMappedMemoryRange(const uint8_t *p0, const uint8_t *p1){
  VkMappedMemoryRange a; VkMappedMemoryRange b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMappedMemoryRange,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkMappedMemoryRange.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMappedMemoryRange,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkMappedMemoryRange.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMappedMemoryRange,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkMappedMemoryRange.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMappedMemoryRange,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkMappedMemoryRange.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMappedMemoryRange,memory), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkMappedMemoryRange.memory"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMappedMemoryRange,memory), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkMappedMemoryRange.memory[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMappedMemoryRange,offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkMappedMemoryRange.offset"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMappedMemoryRange,offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkMappedMemoryRange.offset[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMappedMemoryRange,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkMappedMemoryRange.size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMappedMemoryRange,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkMappedMemoryRange.size[1]"); }
  printf("VkMappedMemoryRange OK size=%zu\n", sizeof(VkMappedMemoryRange)); return g_fail; }
int check_VkShaderModuleCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkShaderModuleCreateInfo a; VkShaderModuleCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkShaderModuleCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkShaderModuleCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkShaderModuleCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkShaderModuleCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkShaderModuleCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkShaderModuleCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkShaderModuleCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkShaderModuleCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkShaderModuleCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkShaderModuleCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkShaderModuleCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkShaderModuleCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkShaderModuleCreateInfo,code_size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkShaderModuleCreateInfo.code_size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkShaderModuleCreateInfo,code_size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkShaderModuleCreateInfo.code_size[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkShaderModuleCreateInfo,p_code), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkShaderModuleCreateInfo.p_code"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkShaderModuleCreateInfo,p_code), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkShaderModuleCreateInfo.p_code[1]"); }
  printf("VkShaderModuleCreateInfo OK size=%zu\n", sizeof(VkShaderModuleCreateInfo)); return g_fail; }
int check_VkPipelineCacheCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkPipelineCacheCreateInfo a; VkPipelineCacheCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineCacheCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkPipelineCacheCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineCacheCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkPipelineCacheCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineCacheCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkPipelineCacheCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineCacheCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkPipelineCacheCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineCacheCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkPipelineCacheCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineCacheCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkPipelineCacheCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineCacheCreateInfo,initial_data_size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkPipelineCacheCreateInfo.initial_data_size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineCacheCreateInfo,initial_data_size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkPipelineCacheCreateInfo.initial_data_size[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineCacheCreateInfo,p_initial_data), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkPipelineCacheCreateInfo.p_initial_data"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineCacheCreateInfo,p_initial_data), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkPipelineCacheCreateInfo.p_initial_data[1]"); }
  printf("VkPipelineCacheCreateInfo OK size=%zu\n", sizeof(VkPipelineCacheCreateInfo)); return g_fail; }
int check_VkDescriptorSetLayoutBinding(const uint8_t *p0, const uint8_t *p1){
  VkDescriptorSetLayoutBinding a; VkDescriptorSetLayoutBinding b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutBinding,binding), sizeof(v)); if(v != (uint32_t)(4096)) bad("VkDescriptorSetLayoutBinding.binding"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutBinding,binding), sizeof(v)); if(v != (uint32_t)(4352)) bad("VkDescriptorSetLayoutBinding.binding[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutBinding,descriptor_type), sizeof(v)); if(v != (uint32_t)(4097)) bad("VkDescriptorSetLayoutBinding.descriptor_type"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutBinding,descriptor_type), sizeof(v)); if(v != (uint32_t)(4353)) bad("VkDescriptorSetLayoutBinding.descriptor_type[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutBinding,descriptor_count), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDescriptorSetLayoutBinding.descriptor_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutBinding,descriptor_count), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDescriptorSetLayoutBinding.descriptor_count[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutBinding,stage_flags), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDescriptorSetLayoutBinding.stage_flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutBinding,stage_flags), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDescriptorSetLayoutBinding.stage_flags[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutBinding,p_immutable_samplers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkDescriptorSetLayoutBinding.p_immutable_samplers"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutBinding,p_immutable_samplers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkDescriptorSetLayoutBinding.p_immutable_samplers[1]"); }
  printf("VkDescriptorSetLayoutBinding OK size=%zu\n", sizeof(VkDescriptorSetLayoutBinding)); return g_fail; }
int check_VkDescriptorSetLayoutCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkDescriptorSetLayoutCreateInfo a; VkDescriptorSetLayoutCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkDescriptorSetLayoutCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkDescriptorSetLayoutCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDescriptorSetLayoutCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDescriptorSetLayoutCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDescriptorSetLayoutCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDescriptorSetLayoutCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutCreateInfo,binding_count), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDescriptorSetLayoutCreateInfo.binding_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutCreateInfo,binding_count), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDescriptorSetLayoutCreateInfo.binding_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetLayoutCreateInfo,p_bindings), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkDescriptorSetLayoutCreateInfo.p_bindings"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetLayoutCreateInfo,p_bindings), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkDescriptorSetLayoutCreateInfo.p_bindings[1]"); }
  printf("VkDescriptorSetLayoutCreateInfo OK size=%zu\n", sizeof(VkDescriptorSetLayoutCreateInfo)); return g_fail; }
int check_VkDescriptorPoolSize(const uint8_t *p0, const uint8_t *p1){
  VkDescriptorPoolSize a; VkDescriptorPoolSize b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorPoolSize,type_), sizeof(v)); if(v != (uint32_t)(4096)) bad("VkDescriptorPoolSize.type_"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorPoolSize,type_), sizeof(v)); if(v != (uint32_t)(4352)) bad("VkDescriptorPoolSize.type_[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorPoolSize,descriptor_count), sizeof(v)); if(v != (uint32_t)(4097)) bad("VkDescriptorPoolSize.descriptor_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorPoolSize,descriptor_count), sizeof(v)); if(v != (uint32_t)(4353)) bad("VkDescriptorPoolSize.descriptor_count[1]"); }
  printf("VkDescriptorPoolSize OK size=%zu\n", sizeof(VkDescriptorPoolSize)); return g_fail; }
int check_VkDescriptorPoolCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkDescriptorPoolCreateInfo a; VkDescriptorPoolCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorPoolCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkDescriptorPoolCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorPoolCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkDescriptorPoolCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorPoolCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDescriptorPoolCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorPoolCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDescriptorPoolCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorPoolCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDescriptorPoolCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorPoolCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDescriptorPoolCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorPoolCreateInfo,max_sets), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDescriptorPoolCreateInfo.max_sets"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorPoolCreateInfo,max_sets), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDescriptorPoolCreateInfo.max_sets[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorPoolCreateInfo,pool_size_count), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkDescriptorPoolCreateInfo.pool_size_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorPoolCreateInfo,pool_size_count), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkDescriptorPoolCreateInfo.pool_size_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorPoolCreateInfo,p_pool_sizes), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5)) bad("VkDescriptorPoolCreateInfo.p_pool_sizes"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorPoolCreateInfo,p_pool_sizes), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261)) bad("VkDescriptorPoolCreateInfo.p_pool_sizes[1]"); }
  printf("VkDescriptorPoolCreateInfo OK size=%zu\n", sizeof(VkDescriptorPoolCreateInfo)); return g_fail; }
int check_VkDescriptorSetAllocateInfo(const uint8_t *p0, const uint8_t *p1){
  VkDescriptorSetAllocateInfo a; VkDescriptorSetAllocateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetAllocateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkDescriptorSetAllocateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetAllocateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkDescriptorSetAllocateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetAllocateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDescriptorSetAllocateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetAllocateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDescriptorSetAllocateInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetAllocateInfo,descriptor_pool), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkDescriptorSetAllocateInfo.descriptor_pool"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetAllocateInfo,descriptor_pool), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkDescriptorSetAllocateInfo.descriptor_pool[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetAllocateInfo,descriptor_set_count), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDescriptorSetAllocateInfo.descriptor_set_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetAllocateInfo,descriptor_set_count), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDescriptorSetAllocateInfo.descriptor_set_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorSetAllocateInfo,p_set_layouts), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkDescriptorSetAllocateInfo.p_set_layouts"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorSetAllocateInfo,p_set_layouts), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkDescriptorSetAllocateInfo.p_set_layouts[1]"); }
  printf("VkDescriptorSetAllocateInfo OK size=%zu\n", sizeof(VkDescriptorSetAllocateInfo)); return g_fail; }
int check_VkDescriptorBufferInfo(const uint8_t *p0, const uint8_t *p1){
  VkDescriptorBufferInfo a; VkDescriptorBufferInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorBufferInfo,buffer), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0)) bad("VkDescriptorBufferInfo.buffer"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorBufferInfo,buffer), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256)) bad("VkDescriptorBufferInfo.buffer[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorBufferInfo,offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDescriptorBufferInfo.offset"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorBufferInfo,offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDescriptorBufferInfo.offset[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorBufferInfo,range), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkDescriptorBufferInfo.range"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorBufferInfo,range), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkDescriptorBufferInfo.range[1]"); }
  printf("VkDescriptorBufferInfo OK size=%zu\n", sizeof(VkDescriptorBufferInfo)); return g_fail; }
int check_VkWriteDescriptorSet(const uint8_t *p0, const uint8_t *p1){
  VkWriteDescriptorSet a; VkWriteDescriptorSet b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkWriteDescriptorSet.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkWriteDescriptorSet.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkWriteDescriptorSet.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkWriteDescriptorSet.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,dst_set), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkWriteDescriptorSet.dst_set"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,dst_set), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkWriteDescriptorSet.dst_set[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,dst_binding), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkWriteDescriptorSet.dst_binding"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,dst_binding), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkWriteDescriptorSet.dst_binding[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,dst_array_element), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkWriteDescriptorSet.dst_array_element"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,dst_array_element), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkWriteDescriptorSet.dst_array_element[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,descriptor_count), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkWriteDescriptorSet.descriptor_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,descriptor_count), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkWriteDescriptorSet.descriptor_count[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,descriptor_type), sizeof(v)); if(v != (uint32_t)(4102)) bad("VkWriteDescriptorSet.descriptor_type"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,descriptor_type), sizeof(v)); if(v != (uint32_t)(4358)) bad("VkWriteDescriptorSet.descriptor_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,p_image_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7)) bad("VkWriteDescriptorSet.p_image_info"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,p_image_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263)) bad("VkWriteDescriptorSet.p_image_info[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,p_buffer_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8)) bad("VkWriteDescriptorSet.p_buffer_info"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,p_buffer_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264)) bad("VkWriteDescriptorSet.p_buffer_info[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkWriteDescriptorSet,p_texel_buffer_view), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 9)) bad("VkWriteDescriptorSet.p_texel_buffer_view"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkWriteDescriptorSet,p_texel_buffer_view), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 265)) bad("VkWriteDescriptorSet.p_texel_buffer_view[1]"); }
  printf("VkWriteDescriptorSet OK size=%zu\n", sizeof(VkWriteDescriptorSet)); return g_fail; }
int check_VkPushConstantRange(const uint8_t *p0, const uint8_t *p1){
  VkPushConstantRange a; VkPushConstantRange b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPushConstantRange,stage_flags), sizeof(v)); if(v != (uint32_t)(4096)) bad("VkPushConstantRange.stage_flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPushConstantRange,stage_flags), sizeof(v)); if(v != (uint32_t)(4352)) bad("VkPushConstantRange.stage_flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPushConstantRange,offset), sizeof(v)); if(v != (uint32_t)(4097)) bad("VkPushConstantRange.offset"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPushConstantRange,offset), sizeof(v)); if(v != (uint32_t)(4353)) bad("VkPushConstantRange.offset[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPushConstantRange,size), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkPushConstantRange.size"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPushConstantRange,size), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkPushConstantRange.size[1]"); }
  printf("VkPushConstantRange OK size=%zu\n", sizeof(VkPushConstantRange)); return g_fail; }
int check_VkPipelineLayoutCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkPipelineLayoutCreateInfo a; VkPipelineLayoutCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineLayoutCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkPipelineLayoutCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineLayoutCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkPipelineLayoutCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineLayoutCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkPipelineLayoutCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineLayoutCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkPipelineLayoutCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineLayoutCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkPipelineLayoutCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineLayoutCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkPipelineLayoutCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineLayoutCreateInfo,set_layout_count), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkPipelineLayoutCreateInfo.set_layout_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineLayoutCreateInfo,set_layout_count), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkPipelineLayoutCreateInfo.set_layout_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineLayoutCreateInfo,p_set_layouts), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkPipelineLayoutCreateInfo.p_set_layouts"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineLayoutCreateInfo,p_set_layouts), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkPipelineLayoutCreateInfo.p_set_layouts[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineLayoutCreateInfo,push_constant_range_count), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkPipelineLayoutCreateInfo.push_constant_range_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineLayoutCreateInfo,push_constant_range_count), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkPipelineLayoutCreateInfo.push_constant_range_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineLayoutCreateInfo,p_push_constant_ranges), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6)) bad("VkPipelineLayoutCreateInfo.p_push_constant_ranges"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineLayoutCreateInfo,p_push_constant_ranges), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262)) bad("VkPipelineLayoutCreateInfo.p_push_constant_ranges[1]"); }
  printf("VkPipelineLayoutCreateInfo OK size=%zu\n", sizeof(VkPipelineLayoutCreateInfo)); return g_fail; }
int check_VkSpecializationInfo(const uint8_t *p0, const uint8_t *p1){
  VkSpecializationInfo a; VkSpecializationInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSpecializationInfo,map_entry_count), sizeof(v)); if(v != (uint32_t)(4096)) bad("VkSpecializationInfo.map_entry_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSpecializationInfo,map_entry_count), sizeof(v)); if(v != (uint32_t)(4352)) bad("VkSpecializationInfo.map_entry_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSpecializationInfo,p_map_entries), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkSpecializationInfo.p_map_entries"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSpecializationInfo,p_map_entries), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkSpecializationInfo.p_map_entries[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSpecializationInfo,data_size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkSpecializationInfo.data_size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSpecializationInfo,data_size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkSpecializationInfo.data_size[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSpecializationInfo,p_data), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkSpecializationInfo.p_data"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSpecializationInfo,p_data), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkSpecializationInfo.p_data[1]"); }
  printf("VkSpecializationInfo OK size=%zu\n", sizeof(VkSpecializationInfo)); return g_fail; }
int check_VkPipelineShaderStageCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkPipelineShaderStageCreateInfo a; VkPipelineShaderStageCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineShaderStageCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkPipelineShaderStageCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineShaderStageCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkPipelineShaderStageCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineShaderStageCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkPipelineShaderStageCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineShaderStageCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkPipelineShaderStageCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineShaderStageCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkPipelineShaderStageCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineShaderStageCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkPipelineShaderStageCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineShaderStageCreateInfo,stage), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkPipelineShaderStageCreateInfo.stage"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineShaderStageCreateInfo,stage), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkPipelineShaderStageCreateInfo.stage[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineShaderStageCreateInfo,module), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkPipelineShaderStageCreateInfo.module"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineShaderStageCreateInfo,module), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkPipelineShaderStageCreateInfo.module[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineShaderStageCreateInfo,p_name), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5)) bad("VkPipelineShaderStageCreateInfo.p_name"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineShaderStageCreateInfo,p_name), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261)) bad("VkPipelineShaderStageCreateInfo.p_name[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkPipelineShaderStageCreateInfo,p_specialization_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6)) bad("VkPipelineShaderStageCreateInfo.p_specialization_info"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkPipelineShaderStageCreateInfo,p_specialization_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262)) bad("VkPipelineShaderStageCreateInfo.p_specialization_info[1]"); }
  printf("VkPipelineShaderStageCreateInfo OK size=%zu\n", sizeof(VkPipelineShaderStageCreateInfo)); return g_fail; }
int check_VkComputePipelineCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkComputePipelineCreateInfo a; VkComputePipelineCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkComputePipelineCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkComputePipelineCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkComputePipelineCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkComputePipelineCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkComputePipelineCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkComputePipelineCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkComputePipelineCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkComputePipelineCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkComputePipelineCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkComputePipelineCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkComputePipelineCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkComputePipelineCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkComputePipelineCreateInfo,stage), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkComputePipelineCreateInfo.stage"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkComputePipelineCreateInfo,stage), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkComputePipelineCreateInfo.stage[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkComputePipelineCreateInfo,layout), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkComputePipelineCreateInfo.layout"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkComputePipelineCreateInfo,layout), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkComputePipelineCreateInfo.layout[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkComputePipelineCreateInfo,base_pipeline_handle), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5)) bad("VkComputePipelineCreateInfo.base_pipeline_handle"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkComputePipelineCreateInfo,base_pipeline_handle), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261)) bad("VkComputePipelineCreateInfo.base_pipeline_handle[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkComputePipelineCreateInfo,base_pipeline_index), sizeof(v)); if(v != (int32_t)(4102)) bad("VkComputePipelineCreateInfo.base_pipeline_index"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkComputePipelineCreateInfo,base_pipeline_index), sizeof(v)); if(v != (int32_t)(4358)) bad("VkComputePipelineCreateInfo.base_pipeline_index[1]"); }
  printf("VkComputePipelineCreateInfo OK size=%zu\n", sizeof(VkComputePipelineCreateInfo)); return g_fail; }
int check_VkCommandPoolCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkCommandPoolCreateInfo a; VkCommandPoolCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandPoolCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkCommandPoolCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandPoolCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkCommandPoolCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandPoolCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkCommandPoolCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandPoolCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkCommandPoolCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandPoolCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkCommandPoolCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandPoolCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkCommandPoolCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandPoolCreateInfo,queue_family_index), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkCommandPoolCreateInfo.queue_family_index"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandPoolCreateInfo,queue_family_index), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkCommandPoolCreateInfo.queue_family_index[1]"); }
  printf("VkCommandPoolCreateInfo OK size=%zu\n", sizeof(VkCommandPoolCreateInfo)); return g_fail; }
int check_VkCommandBufferAllocateInfo(const uint8_t *p0, const uint8_t *p1){
  VkCommandBufferAllocateInfo a; VkCommandBufferAllocateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferAllocateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkCommandBufferAllocateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferAllocateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkCommandBufferAllocateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferAllocateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkCommandBufferAllocateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferAllocateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkCommandBufferAllocateInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferAllocateInfo,command_pool), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkCommandBufferAllocateInfo.command_pool"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferAllocateInfo,command_pool), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkCommandBufferAllocateInfo.command_pool[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferAllocateInfo,level), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkCommandBufferAllocateInfo.level"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferAllocateInfo,level), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkCommandBufferAllocateInfo.level[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferAllocateInfo,command_buffer_count), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkCommandBufferAllocateInfo.command_buffer_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferAllocateInfo,command_buffer_count), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkCommandBufferAllocateInfo.command_buffer_count[1]"); }
  printf("VkCommandBufferAllocateInfo OK size=%zu\n", sizeof(VkCommandBufferAllocateInfo)); return g_fail; }
int check_VkCommandBufferBeginInfo(const uint8_t *p0, const uint8_t *p1){
  VkCommandBufferBeginInfo a; VkCommandBufferBeginInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferBeginInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkCommandBufferBeginInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferBeginInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkCommandBufferBeginInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferBeginInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkCommandBufferBeginInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferBeginInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkCommandBufferBeginInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferBeginInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkCommandBufferBeginInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferBeginInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkCommandBufferBeginInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkCommandBufferBeginInfo,p_inheritance_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkCommandBufferBeginInfo.p_inheritance_info"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkCommandBufferBeginInfo,p_inheritance_info), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkCommandBufferBeginInfo.p_inheritance_info[1]"); }
  printf("VkCommandBufferBeginInfo OK size=%zu\n", sizeof(VkCommandBufferBeginInfo)); return g_fail; }
int check_VkSubmitInfo(const uint8_t *p0, const uint8_t *p1){
  VkSubmitInfo a; VkSubmitInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkSubmitInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkSubmitInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkSubmitInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkSubmitInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,wait_semaphore_count), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSubmitInfo.wait_semaphore_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,wait_semaphore_count), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSubmitInfo.wait_semaphore_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,p_wait_semaphores), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkSubmitInfo.p_wait_semaphores"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,p_wait_semaphores), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkSubmitInfo.p_wait_semaphores[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,p_wait_dst_stage_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkSubmitInfo.p_wait_dst_stage_mask"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,p_wait_dst_stage_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkSubmitInfo.p_wait_dst_stage_mask[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,command_buffer_count), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkSubmitInfo.command_buffer_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,command_buffer_count), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkSubmitInfo.command_buffer_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,p_command_buffers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6)) bad("VkSubmitInfo.p_command_buffers"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,p_command_buffers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262)) bad("VkSubmitInfo.p_command_buffers[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,signal_semaphore_count), sizeof(v)); if(v != (uint32_t)(4103)) bad("VkSubmitInfo.signal_semaphore_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,signal_semaphore_count), sizeof(v)); if(v != (uint32_t)(4359)) bad("VkSubmitInfo.signal_semaphore_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSubmitInfo,p_signal_semaphores), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8)) bad("VkSubmitInfo.p_signal_semaphores"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSubmitInfo,p_signal_semaphores), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264)) bad("VkSubmitInfo.p_signal_semaphores[1]"); }
  printf("VkSubmitInfo OK size=%zu\n", sizeof(VkSubmitInfo)); return g_fail; }
int check_VkTimelineSemaphoreSubmitInfo(const uint8_t *p0, const uint8_t *p1){
  VkTimelineSemaphoreSubmitInfo a; VkTimelineSemaphoreSubmitInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkTimelineSemaphoreSubmitInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkTimelineSemaphoreSubmitInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkTimelineSemaphoreSubmitInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkTimelineSemaphoreSubmitInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkTimelineSemaphoreSubmitInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkTimelineSemaphoreSubmitInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkTimelineSemaphoreSubmitInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkTimelineSemaphoreSubmitInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkTimelineSemaphoreSubmitInfo,wait_semaphore_value_count), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkTimelineSemaphoreSubmitInfo.wait_semaphore_value_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkTimelineSemaphoreSubmitInfo,wait_semaphore_value_count), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkTimelineSemaphoreSubmitInfo.wait_semaphore_value_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkTimelineSemaphoreSubmitInfo,p_wait_semaphore_values), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkTimelineSemaphoreSubmitInfo.p_wait_semaphore_values"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkTimelineSemaphoreSubmitInfo,p_wait_semaphore_values), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkTimelineSemaphoreSubmitInfo.p_wait_semaphore_values[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkTimelineSemaphoreSubmitInfo,signal_semaphore_value_count), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkTimelineSemaphoreSubmitInfo.signal_semaphore_value_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkTimelineSemaphoreSubmitInfo,signal_semaphore_value_count), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkTimelineSemaphoreSubmitInfo.signal_semaphore_value_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkTimelineSemaphoreSubmitInfo,p_signal_semaphore_values), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5)) bad("VkTimelineSemaphoreSubmitInfo.p_signal_semaphore_values"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkTimelineSemaphoreSubmitInfo,p_signal_semaphore_values), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261)) bad("VkTimelineSemaphoreSubmitInfo.p_signal_semaphore_values[1]"); }
  printf("VkTimelineSemaphoreSubmitInfo OK size=%zu\n", sizeof(VkTimelineSemaphoreSubmitInfo)); return g_fail; }
int check_VkBufferCopy(const uint8_t *p0, const uint8_t *p1){
  VkBufferCopy a; VkBufferCopy b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCopy,src_offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0)) bad("VkBufferCopy.src_offset"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCopy,src_offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256)) bad("VkBufferCopy.src_offset[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCopy,dst_offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkBufferCopy.dst_offset"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCopy,dst_offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkBufferCopy.dst_offset[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferCopy,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkBufferCopy.size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferCopy,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkBufferCopy.size[1]"); }
  printf("VkBufferCopy OK size=%zu\n", sizeof(VkBufferCopy)); return g_fail; }
int check_VkMemoryBarrier(const uint8_t *p0, const uint8_t *p1){
  VkMemoryBarrier a; VkMemoryBarrier b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkMemoryBarrier.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkMemoryBarrier.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkMemoryBarrier.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkMemoryBarrier.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier,src_access_mask), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkMemoryBarrier.src_access_mask"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier,src_access_mask), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkMemoryBarrier.src_access_mask[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier,dst_access_mask), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkMemoryBarrier.dst_access_mask"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier,dst_access_mask), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkMemoryBarrier.dst_access_mask[1]"); }
  printf("VkMemoryBarrier OK size=%zu\n", sizeof(VkMemoryBarrier)); return g_fail; }
int check_VkBufferMemoryBarrier(const uint8_t *p0, const uint8_t *p1){
  VkBufferMemoryBarrier a; VkBufferMemoryBarrier b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkBufferMemoryBarrier.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkBufferMemoryBarrier.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkBufferMemoryBarrier.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkBufferMemoryBarrier.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,src_access_mask), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkBufferMemoryBarrier.src_access_mask"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,src_access_mask), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkBufferMemoryBarrier.src_access_mask[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,dst_access_mask), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkBufferMemoryBarrier.dst_access_mask"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,dst_access_mask), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkBufferMemoryBarrier.dst_access_mask[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,src_queue_family_index), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkBufferMemoryBarrier.src_queue_family_index"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,src_queue_family_index), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkBufferMemoryBarrier.src_queue_family_index[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,dst_queue_family_index), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkBufferMemoryBarrier.dst_queue_family_index"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,dst_queue_family_index), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkBufferMemoryBarrier.dst_queue_family_index[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,buffer), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6)) bad("VkBufferMemoryBarrier.buffer"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,buffer), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262)) bad("VkBufferMemoryBarrier.buffer[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 7)) bad("VkBufferMemoryBarrier.offset"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 263)) bad("VkBufferMemoryBarrier.offset[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferMemoryBarrier,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8)) bad("VkBufferMemoryBarrier.size"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferMemoryBarrier,size), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264)) bad("VkBufferMemoryBarrier.size[1]"); }
  printf("VkBufferMemoryBarrier OK size=%zu\n", sizeof(VkBufferMemoryBarrier)); return g_fail; }
int check_VkFenceCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkFenceCreateInfo a; VkFenceCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkFenceCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkFenceCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkFenceCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkFenceCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkFenceCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkFenceCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkFenceCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkFenceCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkFenceCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkFenceCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkFenceCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkFenceCreateInfo.flags[1]"); }
  printf("VkFenceCreateInfo OK size=%zu\n", sizeof(VkFenceCreateInfo)); return g_fail; }
int check_VkSemaphoreTypeCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkSemaphoreTypeCreateInfo a; VkSemaphoreTypeCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreTypeCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkSemaphoreTypeCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreTypeCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkSemaphoreTypeCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreTypeCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkSemaphoreTypeCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreTypeCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkSemaphoreTypeCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreTypeCreateInfo,semaphore_type), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSemaphoreTypeCreateInfo.semaphore_type"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreTypeCreateInfo,semaphore_type), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSemaphoreTypeCreateInfo.semaphore_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreTypeCreateInfo,initial_value), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkSemaphoreTypeCreateInfo.initial_value"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreTypeCreateInfo,initial_value), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkSemaphoreTypeCreateInfo.initial_value[1]"); }
  printf("VkSemaphoreTypeCreateInfo OK size=%zu\n", sizeof(VkSemaphoreTypeCreateInfo)); return g_fail; }
int check_VkSemaphoreCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkSemaphoreCreateInfo a; VkSemaphoreCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkSemaphoreCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkSemaphoreCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkSemaphoreCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkSemaphoreCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSemaphoreCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSemaphoreCreateInfo.flags[1]"); }
  printf("VkSemaphoreCreateInfo OK size=%zu\n", sizeof(VkSemaphoreCreateInfo)); return g_fail; }
int check_VkSemaphoreWaitInfo(const uint8_t *p0, const uint8_t *p1){
  VkSemaphoreWaitInfo a; VkSemaphoreWaitInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreWaitInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkSemaphoreWaitInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreWaitInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkSemaphoreWaitInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreWaitInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkSemaphoreWaitInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreWaitInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkSemaphoreWaitInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreWaitInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSemaphoreWaitInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreWaitInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSemaphoreWaitInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreWaitInfo,semaphore_count), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkSemaphoreWaitInfo.semaphore_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreWaitInfo,semaphore_count), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkSemaphoreWaitInfo.semaphore_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreWaitInfo,p_semaphores), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkSemaphoreWaitInfo.p_semaphores"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreWaitInfo,p_semaphores), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkSemaphoreWaitInfo.p_semaphores[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreWaitInfo,p_values), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5)) bad("VkSemaphoreWaitInfo.p_values"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreWaitInfo,p_values), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261)) bad("VkSemaphoreWaitInfo.p_values[1]"); }
  printf("VkSemaphoreWaitInfo OK size=%zu\n", sizeof(VkSemaphoreWaitInfo)); return g_fail; }
int check_VkSemaphoreSignalInfo(const uint8_t *p0, const uint8_t *p1){
  VkSemaphoreSignalInfo a; VkSemaphoreSignalInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreSignalInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkSemaphoreSignalInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreSignalInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkSemaphoreSignalInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreSignalInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkSemaphoreSignalInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreSignalInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkSemaphoreSignalInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreSignalInfo,semaphore), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkSemaphoreSignalInfo.semaphore"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreSignalInfo,semaphore), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkSemaphoreSignalInfo.semaphore[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSemaphoreSignalInfo,value), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkSemaphoreSignalInfo.value"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSemaphoreSignalInfo,value), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkSemaphoreSignalInfo.value[1]"); }
  printf("VkSemaphoreSignalInfo OK size=%zu\n", sizeof(VkSemaphoreSignalInfo)); return g_fail; }
int check_VkQueryPoolCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkQueryPoolCreateInfo a; VkQueryPoolCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueryPoolCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkQueryPoolCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueryPoolCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkQueryPoolCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueryPoolCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkQueryPoolCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueryPoolCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkQueryPoolCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueryPoolCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkQueryPoolCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueryPoolCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkQueryPoolCreateInfo.flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueryPoolCreateInfo,query_type), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkQueryPoolCreateInfo.query_type"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueryPoolCreateInfo,query_type), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkQueryPoolCreateInfo.query_type[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueryPoolCreateInfo,query_count), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkQueryPoolCreateInfo.query_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueryPoolCreateInfo,query_count), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkQueryPoolCreateInfo.query_count[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkQueryPoolCreateInfo,pipeline_statistics), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkQueryPoolCreateInfo.pipeline_statistics"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkQueryPoolCreateInfo,pipeline_statistics), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkQueryPoolCreateInfo.pipeline_statistics[1]"); }
  printf("VkQueryPoolCreateInfo OK size=%zu\n", sizeof(VkQueryPoolCreateInfo)); return g_fail; }
int check_VkBufferDeviceAddressInfo(const uint8_t *p0, const uint8_t *p1){
  VkBufferDeviceAddressInfo a; VkBufferDeviceAddressInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferDeviceAddressInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkBufferDeviceAddressInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferDeviceAddressInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkBufferDeviceAddressInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferDeviceAddressInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkBufferDeviceAddressInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferDeviceAddressInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkBufferDeviceAddressInfo.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferDeviceAddressInfo,buffer), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkBufferDeviceAddressInfo.buffer"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferDeviceAddressInfo,buffer), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkBufferDeviceAddressInfo.buffer[1]"); }
  printf("VkBufferDeviceAddressInfo OK size=%zu\n", sizeof(VkBufferDeviceAddressInfo)); return g_fail; }
int check_VkDescriptorImageInfo(const uint8_t *p0, const uint8_t *p1){
  VkDescriptorImageInfo a; VkDescriptorImageInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorImageInfo,sampler), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0)) bad("VkDescriptorImageInfo.sampler"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorImageInfo,sampler), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256)) bad("VkDescriptorImageInfo.sampler[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorImageInfo,image_view), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDescriptorImageInfo.image_view"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorImageInfo,image_view), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDescriptorImageInfo.image_view[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDescriptorImageInfo,image_layout), sizeof(v)); if(v != (int32_t)(4098)) bad("VkDescriptorImageInfo.image_layout"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDescriptorImageInfo,image_layout), sizeof(v)); if(v != (int32_t)(4354)) bad("VkDescriptorImageInfo.image_layout[1]"); }
  printf("VkDescriptorImageInfo OK size=%zu\n", sizeof(VkDescriptorImageInfo)); return g_fail; }
int check_VkImageCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkImageCreateInfo a; VkImageCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkImageCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkImageCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkImageCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkImageCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkImageCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkImageCreateInfo.flags[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,image_type), sizeof(v)); if(v != (int32_t)(4099)) bad("VkImageCreateInfo.image_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,image_type), sizeof(v)); if(v != (int32_t)(4355)) bad("VkImageCreateInfo.image_type[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,format), sizeof(v)); if(v != (int32_t)(4100)) bad("VkImageCreateInfo.format"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,format), sizeof(v)); if(v != (int32_t)(4356)) bad("VkImageCreateInfo.format[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,extent_width), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkImageCreateInfo.extent_width"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,extent_width), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkImageCreateInfo.extent_width[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,extent_height), sizeof(v)); if(v != (uint32_t)(4102)) bad("VkImageCreateInfo.extent_height"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,extent_height), sizeof(v)); if(v != (uint32_t)(4358)) bad("VkImageCreateInfo.extent_height[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,extent_depth), sizeof(v)); if(v != (uint32_t)(4103)) bad("VkImageCreateInfo.extent_depth"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,extent_depth), sizeof(v)); if(v != (uint32_t)(4359)) bad("VkImageCreateInfo.extent_depth[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,mip_levels), sizeof(v)); if(v != (uint32_t)(4104)) bad("VkImageCreateInfo.mip_levels"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,mip_levels), sizeof(v)); if(v != (uint32_t)(4360)) bad("VkImageCreateInfo.mip_levels[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,array_layers), sizeof(v)); if(v != (uint32_t)(4105)) bad("VkImageCreateInfo.array_layers"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,array_layers), sizeof(v)); if(v != (uint32_t)(4361)) bad("VkImageCreateInfo.array_layers[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,samples), sizeof(v)); if(v != (uint32_t)(4106)) bad("VkImageCreateInfo.samples"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,samples), sizeof(v)); if(v != (uint32_t)(4362)) bad("VkImageCreateInfo.samples[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,tiling), sizeof(v)); if(v != (int32_t)(4107)) bad("VkImageCreateInfo.tiling"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,tiling), sizeof(v)); if(v != (int32_t)(4363)) bad("VkImageCreateInfo.tiling[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,usage), sizeof(v)); if(v != (uint32_t)(4108)) bad("VkImageCreateInfo.usage"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,usage), sizeof(v)); if(v != (uint32_t)(4364)) bad("VkImageCreateInfo.usage[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,sharing_mode), sizeof(v)); if(v != (uint32_t)(4109)) bad("VkImageCreateInfo.sharing_mode"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,sharing_mode), sizeof(v)); if(v != (uint32_t)(4365)) bad("VkImageCreateInfo.sharing_mode[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,queue_family_index_count), sizeof(v)); if(v != (uint32_t)(4110)) bad("VkImageCreateInfo.queue_family_index_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,queue_family_index_count), sizeof(v)); if(v != (uint32_t)(4366)) bad("VkImageCreateInfo.queue_family_index_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,p_queue_family_indices), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 15)) bad("VkImageCreateInfo.p_queue_family_indices"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,p_queue_family_indices), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 271)) bad("VkImageCreateInfo.p_queue_family_indices[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageCreateInfo,initial_layout), sizeof(v)); if(v != (int32_t)(4112)) bad("VkImageCreateInfo.initial_layout"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageCreateInfo,initial_layout), sizeof(v)); if(v != (int32_t)(4368)) bad("VkImageCreateInfo.initial_layout[1]"); }
  printf("VkImageCreateInfo OK size=%zu\n", sizeof(VkImageCreateInfo)); return g_fail; }
int check_VkImageViewCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkImageViewCreateInfo a; VkImageViewCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkImageViewCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkImageViewCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkImageViewCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkImageViewCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkImageViewCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkImageViewCreateInfo.flags[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,image), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkImageViewCreateInfo.image"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,image), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkImageViewCreateInfo.image[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,view_type), sizeof(v)); if(v != (int32_t)(4100)) bad("VkImageViewCreateInfo.view_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,view_type), sizeof(v)); if(v != (int32_t)(4356)) bad("VkImageViewCreateInfo.view_type[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,format), sizeof(v)); if(v != (int32_t)(4101)) bad("VkImageViewCreateInfo.format"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,format), sizeof(v)); if(v != (int32_t)(4357)) bad("VkImageViewCreateInfo.format[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,comp_r), sizeof(v)); if(v != (int32_t)(4102)) bad("VkImageViewCreateInfo.comp_r"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,comp_r), sizeof(v)); if(v != (int32_t)(4358)) bad("VkImageViewCreateInfo.comp_r[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,comp_g), sizeof(v)); if(v != (int32_t)(4103)) bad("VkImageViewCreateInfo.comp_g"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,comp_g), sizeof(v)); if(v != (int32_t)(4359)) bad("VkImageViewCreateInfo.comp_g[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,comp_b), sizeof(v)); if(v != (int32_t)(4104)) bad("VkImageViewCreateInfo.comp_b"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,comp_b), sizeof(v)); if(v != (int32_t)(4360)) bad("VkImageViewCreateInfo.comp_b[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,comp_a), sizeof(v)); if(v != (int32_t)(4105)) bad("VkImageViewCreateInfo.comp_a"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,comp_a), sizeof(v)); if(v != (int32_t)(4361)) bad("VkImageViewCreateInfo.comp_a[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,aspect_mask), sizeof(v)); if(v != (uint32_t)(4106)) bad("VkImageViewCreateInfo.aspect_mask"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,aspect_mask), sizeof(v)); if(v != (uint32_t)(4362)) bad("VkImageViewCreateInfo.aspect_mask[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,base_mip_level), sizeof(v)); if(v != (uint32_t)(4107)) bad("VkImageViewCreateInfo.base_mip_level"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,base_mip_level), sizeof(v)); if(v != (uint32_t)(4363)) bad("VkImageViewCreateInfo.base_mip_level[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,level_count), sizeof(v)); if(v != (uint32_t)(4108)) bad("VkImageViewCreateInfo.level_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,level_count), sizeof(v)); if(v != (uint32_t)(4364)) bad("VkImageViewCreateInfo.level_count[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,base_array_layer), sizeof(v)); if(v != (uint32_t)(4109)) bad("VkImageViewCreateInfo.base_array_layer"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,base_array_layer), sizeof(v)); if(v != (uint32_t)(4365)) bad("VkImageViewCreateInfo.base_array_layer[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkImageViewCreateInfo,layer_count), sizeof(v)); if(v != (uint32_t)(4110)) bad("VkImageViewCreateInfo.layer_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkImageViewCreateInfo,layer_count), sizeof(v)); if(v != (uint32_t)(4366)) bad("VkImageViewCreateInfo.layer_count[1]"); }
  printf("VkImageViewCreateInfo OK size=%zu\n", sizeof(VkImageViewCreateInfo)); return g_fail; }
int check_VkBufferImageCopy(const uint8_t *p0, const uint8_t *p1){
  VkBufferImageCopy a; VkBufferImageCopy b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,buffer_offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 0)) bad("VkBufferImageCopy.buffer_offset"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,buffer_offset), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 256)) bad("VkBufferImageCopy.buffer_offset[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,buffer_row_length), sizeof(v)); if(v != (uint32_t)(4097)) bad("VkBufferImageCopy.buffer_row_length"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,buffer_row_length), sizeof(v)); if(v != (uint32_t)(4353)) bad("VkBufferImageCopy.buffer_row_length[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,buffer_image_height), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkBufferImageCopy.buffer_image_height"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,buffer_image_height), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkBufferImageCopy.buffer_image_height[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,aspect_mask), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkBufferImageCopy.aspect_mask"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,aspect_mask), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkBufferImageCopy.aspect_mask[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,mip_level), sizeof(v)); if(v != (uint32_t)(4100)) bad("VkBufferImageCopy.mip_level"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,mip_level), sizeof(v)); if(v != (uint32_t)(4356)) bad("VkBufferImageCopy.mip_level[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,base_array_layer), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkBufferImageCopy.base_array_layer"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,base_array_layer), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkBufferImageCopy.base_array_layer[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,layer_count), sizeof(v)); if(v != (uint32_t)(4102)) bad("VkBufferImageCopy.layer_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,layer_count), sizeof(v)); if(v != (uint32_t)(4358)) bad("VkBufferImageCopy.layer_count[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,offset_x), sizeof(v)); if(v != (int32_t)(4103)) bad("VkBufferImageCopy.offset_x"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,offset_x), sizeof(v)); if(v != (int32_t)(4359)) bad("VkBufferImageCopy.offset_x[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,offset_y), sizeof(v)); if(v != (int32_t)(4104)) bad("VkBufferImageCopy.offset_y"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,offset_y), sizeof(v)); if(v != (int32_t)(4360)) bad("VkBufferImageCopy.offset_y[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,offset_z), sizeof(v)); if(v != (int32_t)(4105)) bad("VkBufferImageCopy.offset_z"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,offset_z), sizeof(v)); if(v != (int32_t)(4361)) bad("VkBufferImageCopy.offset_z[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,extent_width), sizeof(v)); if(v != (uint32_t)(4106)) bad("VkBufferImageCopy.extent_width"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,extent_width), sizeof(v)); if(v != (uint32_t)(4362)) bad("VkBufferImageCopy.extent_width[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,extent_height), sizeof(v)); if(v != (uint32_t)(4107)) bad("VkBufferImageCopy.extent_height"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,extent_height), sizeof(v)); if(v != (uint32_t)(4363)) bad("VkBufferImageCopy.extent_height[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkBufferImageCopy,extent_depth), sizeof(v)); if(v != (uint32_t)(4108)) bad("VkBufferImageCopy.extent_depth"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkBufferImageCopy,extent_depth), sizeof(v)); if(v != (uint32_t)(4364)) bad("VkBufferImageCopy.extent_depth[1]"); }
  printf("VkBufferImageCopy OK size=%zu\n", sizeof(VkBufferImageCopy)); return g_fail; }
int check_VkMemoryBarrier2(const uint8_t *p0, const uint8_t *p1){
  VkMemoryBarrier2 a; VkMemoryBarrier2 b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier2,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkMemoryBarrier2.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier2,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkMemoryBarrier2.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier2,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkMemoryBarrier2.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier2,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkMemoryBarrier2.p_next[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier2,src_stage_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 2)) bad("VkMemoryBarrier2.src_stage_mask"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier2,src_stage_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 258)) bad("VkMemoryBarrier2.src_stage_mask[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier2,src_access_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkMemoryBarrier2.src_access_mask"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier2,src_access_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkMemoryBarrier2.src_access_mask[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier2,dst_stage_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkMemoryBarrier2.dst_stage_mask"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier2,dst_stage_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkMemoryBarrier2.dst_stage_mask[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkMemoryBarrier2,dst_access_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 5)) bad("VkMemoryBarrier2.dst_access_mask"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkMemoryBarrier2,dst_access_mask), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 261)) bad("VkMemoryBarrier2.dst_access_mask[1]"); }
  printf("VkMemoryBarrier2 OK size=%zu\n", sizeof(VkMemoryBarrier2)); return g_fail; }
int check_VkDependencyInfo(const uint8_t *p0, const uint8_t *p1){
  VkDependencyInfo a; VkDependencyInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkDependencyInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkDependencyInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDependencyInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDependencyInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,dependency_flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkDependencyInfo.dependency_flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,dependency_flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkDependencyInfo.dependency_flags[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,memory_barrier_count), sizeof(v)); if(v != (uint32_t)(4099)) bad("VkDependencyInfo.memory_barrier_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,memory_barrier_count), sizeof(v)); if(v != (uint32_t)(4355)) bad("VkDependencyInfo.memory_barrier_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,p_memory_barriers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkDependencyInfo.p_memory_barriers"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,p_memory_barriers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkDependencyInfo.p_memory_barriers[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,buffer_memory_barrier_count), sizeof(v)); if(v != (uint32_t)(4101)) bad("VkDependencyInfo.buffer_memory_barrier_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,buffer_memory_barrier_count), sizeof(v)); if(v != (uint32_t)(4357)) bad("VkDependencyInfo.buffer_memory_barrier_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,p_buffer_memory_barriers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 6)) bad("VkDependencyInfo.p_buffer_memory_barriers"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,p_buffer_memory_barriers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 262)) bad("VkDependencyInfo.p_buffer_memory_barriers[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,image_memory_barrier_count), sizeof(v)); if(v != (uint32_t)(4103)) bad("VkDependencyInfo.image_memory_barrier_count"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,image_memory_barrier_count), sizeof(v)); if(v != (uint32_t)(4359)) bad("VkDependencyInfo.image_memory_barrier_count[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDependencyInfo,p_image_memory_barriers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 8)) bad("VkDependencyInfo.p_image_memory_barriers"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDependencyInfo,p_image_memory_barriers), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 264)) bad("VkDependencyInfo.p_image_memory_barriers[1]"); }
  printf("VkDependencyInfo OK size=%zu\n", sizeof(VkDependencyInfo)); return g_fail; }
int check_VkSamplerCreateInfo(const uint8_t *p0, const uint8_t *p1){
  VkSamplerCreateInfo a; VkSamplerCreateInfo b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkSamplerCreateInfo.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkSamplerCreateInfo.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkSamplerCreateInfo.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkSamplerCreateInfo.p_next[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4098)) bad("VkSamplerCreateInfo.flags"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,flags), sizeof(v)); if(v != (uint32_t)(4354)) bad("VkSamplerCreateInfo.flags[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,mag_filter), sizeof(v)); if(v != (int32_t)(4099)) bad("VkSamplerCreateInfo.mag_filter"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,mag_filter), sizeof(v)); if(v != (int32_t)(4355)) bad("VkSamplerCreateInfo.mag_filter[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,min_filter), sizeof(v)); if(v != (int32_t)(4100)) bad("VkSamplerCreateInfo.min_filter"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,min_filter), sizeof(v)); if(v != (int32_t)(4356)) bad("VkSamplerCreateInfo.min_filter[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,mipmap_mode), sizeof(v)); if(v != (int32_t)(4101)) bad("VkSamplerCreateInfo.mipmap_mode"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,mipmap_mode), sizeof(v)); if(v != (int32_t)(4357)) bad("VkSamplerCreateInfo.mipmap_mode[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,address_mode_u), sizeof(v)); if(v != (int32_t)(4102)) bad("VkSamplerCreateInfo.address_mode_u"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,address_mode_u), sizeof(v)); if(v != (int32_t)(4358)) bad("VkSamplerCreateInfo.address_mode_u[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,address_mode_v), sizeof(v)); if(v != (int32_t)(4103)) bad("VkSamplerCreateInfo.address_mode_v"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,address_mode_v), sizeof(v)); if(v != (int32_t)(4359)) bad("VkSamplerCreateInfo.address_mode_v[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,address_mode_w), sizeof(v)); if(v != (int32_t)(4104)) bad("VkSamplerCreateInfo.address_mode_w"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,address_mode_w), sizeof(v)); if(v != (int32_t)(4360)) bad("VkSamplerCreateInfo.address_mode_w[1]"); }
  { float v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,mip_lod_bias), 4); if(v < 0.9f || v > 1.1f) bad("VkSamplerCreateInfo.mip_lod_bias"); }
  { float v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,mip_lod_bias), 4); if(v < 1.9f || v > 2.1f) bad("VkSamplerCreateInfo.mip_lod_bias[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,anisotropy_enable), sizeof(v)); if(v != (uint32_t)(4106)) bad("VkSamplerCreateInfo.anisotropy_enable"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,anisotropy_enable), sizeof(v)); if(v != (uint32_t)(4362)) bad("VkSamplerCreateInfo.anisotropy_enable[1]"); }
  { float v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,max_anisotropy), 4); if(v < 0.9f || v > 1.1f) bad("VkSamplerCreateInfo.max_anisotropy"); }
  { float v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,max_anisotropy), 4); if(v < 1.9f || v > 2.1f) bad("VkSamplerCreateInfo.max_anisotropy[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,compare_enable), sizeof(v)); if(v != (uint32_t)(4108)) bad("VkSamplerCreateInfo.compare_enable"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,compare_enable), sizeof(v)); if(v != (uint32_t)(4364)) bad("VkSamplerCreateInfo.compare_enable[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,compare_op), sizeof(v)); if(v != (int32_t)(4109)) bad("VkSamplerCreateInfo.compare_op"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,compare_op), sizeof(v)); if(v != (int32_t)(4365)) bad("VkSamplerCreateInfo.compare_op[1]"); }
  { float v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,min_lod), 4); if(v < 0.9f || v > 1.1f) bad("VkSamplerCreateInfo.min_lod"); }
  { float v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,min_lod), 4); if(v < 1.9f || v > 2.1f) bad("VkSamplerCreateInfo.min_lod[1]"); }
  { float v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,max_lod), 4); if(v < 0.9f || v > 1.1f) bad("VkSamplerCreateInfo.max_lod"); }
  { float v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,max_lod), 4); if(v < 1.9f || v > 2.1f) bad("VkSamplerCreateInfo.max_lod[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,border_color), sizeof(v)); if(v != (int32_t)(4112)) bad("VkSamplerCreateInfo.border_color"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,border_color), sizeof(v)); if(v != (int32_t)(4368)) bad("VkSamplerCreateInfo.border_color[1]"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkSamplerCreateInfo,unnormalized_coordinates), sizeof(v)); if(v != (uint32_t)(4113)) bad("VkSamplerCreateInfo.unnormalized_coordinates"); }
  { uint32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkSamplerCreateInfo,unnormalized_coordinates), sizeof(v)); if(v != (uint32_t)(4369)) bad("VkSamplerCreateInfo.unnormalized_coordinates[1]"); }
  printf("VkSamplerCreateInfo OK size=%zu\n", sizeof(VkSamplerCreateInfo)); return g_fail; }
int check_VkDebugUtilsObjectNameInfoEXT(const uint8_t *p0, const uint8_t *p1){
  VkDebugUtilsObjectNameInfoEXT a; VkDebugUtilsObjectNameInfoEXT b; memcpy(&a,p0,sizeof(a)); memcpy(&b,p1,sizeof(b));
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDebugUtilsObjectNameInfoEXT,s_type), sizeof(v)); if(v != (int32_t)(4096)) bad("VkDebugUtilsObjectNameInfoEXT.s_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDebugUtilsObjectNameInfoEXT,s_type), sizeof(v)); if(v != (int32_t)(4352)) bad("VkDebugUtilsObjectNameInfoEXT.s_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDebugUtilsObjectNameInfoEXT,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 1)) bad("VkDebugUtilsObjectNameInfoEXT.p_next"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDebugUtilsObjectNameInfoEXT,p_next), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 257)) bad("VkDebugUtilsObjectNameInfoEXT.p_next[1]"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDebugUtilsObjectNameInfoEXT,object_type), sizeof(v)); if(v != (int32_t)(4098)) bad("VkDebugUtilsObjectNameInfoEXT.object_type"); }
  { int32_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDebugUtilsObjectNameInfoEXT,object_type), sizeof(v)); if(v != (int32_t)(4354)) bad("VkDebugUtilsObjectNameInfoEXT.object_type[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDebugUtilsObjectNameInfoEXT,object_handle), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 3)) bad("VkDebugUtilsObjectNameInfoEXT.object_handle"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDebugUtilsObjectNameInfoEXT,object_handle), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 259)) bad("VkDebugUtilsObjectNameInfoEXT.object_handle[1]"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&a)+offsetof(VkDebugUtilsObjectNameInfoEXT,p_object_name), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 4)) bad("VkDebugUtilsObjectNameInfoEXT.p_object_name"); }
  { uint64_t v; memcpy(&v, ((uint8_t*)&b)+offsetof(VkDebugUtilsObjectNameInfoEXT,p_object_name), sizeof(v)); if(v != (uint64_t)(0x1122334455660000ULL + 260)) bad("VkDebugUtilsObjectNameInfoEXT.p_object_name[1]"); }
  printf("VkDebugUtilsObjectNameInfoEXT OK size=%zu\n", sizeof(VkDebugUtilsObjectNameInfoEXT)); return g_fail; }
int main(void){ printf("checked=0\n"); return 0; }
