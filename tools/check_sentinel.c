#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include <vulkan/vulkan.h>

static int bad(const char *msg){ fprintf(stderr,"BAD: %s\n", msg); return 1; }

static int check_submit(const char *path){
    uint8_t buf[256]; FILE *f=fopen(path,"rb"); if(!f) return bad("open");
    size_t n=fread(buf,1,sizeof(buf),f); fclose(f);
    if(n < sizeof(VkSubmitInfo)*2) return bad("size");
    VkSubmitInfo a; memcpy(&a, buf, sizeof(a));
    if(a.sType != 1) return bad("sType");
    if((uint64_t)(uintptr_t)a.pNext != 0x1122334455667788ULL) return bad("pNext");
    if(a.waitSemaphoreCount != 3) return bad("waitSemaphoreCount");
    if((uint64_t)(uintptr_t)a.pWaitSemaphores != 0xA1A2A3A4A5A6A7A8ULL) return bad("pWaitSemaphores");
    if((uint64_t)(uintptr_t)a.pWaitDstStageMask != 0xB1B2B3B4B5B6B7B8ULL) return bad("pWaitDstStageMask");
    if(a.commandBufferCount != 7) return bad("commandBufferCount");
    if((uint64_t)(uintptr_t)a.pCommandBuffers != 0xC1C2C3C4C5C6C7C8ULL) return bad("pCommandBuffers");
    if(a.signalSemaphoreCount != 9) return bad("signalSemaphoreCount");
    if((uint64_t)(uintptr_t)a.pSignalSemaphores != 0xD1D2D3D4D5D6D7D8ULL) return bad("pSignalSemaphores");
    memcpy(&a, buf + sizeof(VkSubmitInfo), sizeof(a));
    if(a.sType != 11) return bad("sType[1]");
    if(a.commandBufferCount != 77) return bad("commandBufferCount[1]");
    printf("VkSubmitInfo OK size=%zu stride=%zu\n", sizeof(VkSubmitInfo), sizeof(VkSubmitInfo));
    return 0;
}

int main(int argc,char**argv){
    if(argc!=3){ fprintf(stderr,"usage: %s <struct> <file>\n",argv[0]); return 2; }
    if(strcmp(argv[1],"VkSubmitInfo")==0) return check_submit(argv[2]);
    fprintf(stderr,"unknown struct\n"); return 2;
}
