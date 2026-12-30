#!/usr/bin/env python3
import re, subprocess, tempfile, os, sys

STRUCTS = {
    "VkApplicationInfo": [("sType","s_type","i32"),("pNext","p_next","u64"),("pApplicationName","p_application_name","u64"),("applicationVersion","application_version","u32"),("pEngineName","p_engine_name","u64"),("engineVersion","engine_version","u32"),("apiVersion","api_version","u32")],
    "VkInstanceCreateInfo": [("sType","s_type","i32"),("pNext","p_next","u64"),("flags","flags","u32"),("pApplicationInfo","p_application_info","u64"),("enabledLayerCount","enabled_layer_count","u32"),("ppEnabledLayerNames","pp_enabled_layer_names","u64"),("enabledExtensionCount","enabled_extension_count","u32"),("ppEnabledExtensionNames","pp_enabled_extension_names","u64")],
    "VkDeviceQueueCreateInfo": [("sType","s_type","i32"),("pNext","p_next","u64"),("flags","flags","u32"),("queueFamilyIndex","queue_family_index","u32"),("queueCount","queue_count","u32"),("pQueuePriorities","p_queue_priorities","u64")],
    "VkDeviceCreateInfo": [("sType","s_type","i32"),("pNext","p_next","u64"),("flags","flags","u32"),("queueCreateInfoCount","queue_create_info_count","u32"),("pQueueCreateInfos","p_queue_create_infos","u64"),("enabledLayerCount","enabled_layer_count","u32"),("ppEnabledLayerNames","pp_enabled_layer_names","u64"),("enabledExtensionCount","enabled_extension_count","u32"),("ppEnabledExtensionNames","pp_enabled_extension_names","u64"),("pEnabledFeatures","p_enabled_features","u64")],
    "VkSubmitInfo": [("sType","s_type","i32"),("pNext","p_next","u64"),("waitSemaphoreCount","wait_semaphore_count","u32"),("pWaitSemaphores","p_wait_semaphores","u64"),("pWaitDstStageMask","p_wait_dst_stage_mask","u64"),("commandBufferCount","command_buffer_count","u32"),("pCommandBuffers","p_command_buffers","u64"),("signalSemaphoreCount","signal_semaphore_count","u32"),("pSignalSemaphores","p_signal_semaphores","u64")],
}

def c_layout():
    inc = "/tmp/Vulkan-Headers/include"
    lines = ["#include <stdio.h>", "#include <stddef.h>", "#include <vulkan/vulkan.h>", "int main(void){"]
    for sname, fields in STRUCTS.items():
        lines.append(f'printf("STRUCT {sname} %zu\\n", sizeof({sname}));')
        for cn,bn,ty in fields:
            lines.append(f'printf("FIELD {sname} {cn} %zu\\n", offsetof({sname},{cn}));')
    lines.append('printf("layout_check: OK\\n"); return 0; }')
    src = "\n".join(lines) + "\n"
    with tempfile.TemporaryDirectory() as td:
        p=os.path.join(td,'a.c'); exe=os.path.join(td,'a')
        open(p,'w').write(src)
        subprocess.check_call(['gcc','-Wall','-Wextra','-Werror','-I'+inc,p,'-o',exe])
        out=subprocess.check_output([exe], text=True)
    res={}
    for line in out.splitlines():
        parts=line.split()
        if len(parts)==3 and parts[0]=='STRUCT': res.setdefault(parts[1],{})['sizeof']=int(parts[2])
        if len(parts)==4 and parts[0]=='FIELD': res.setdefault(parts[1],{}).setdefault('fields',{})[parts[2]]=int(parts[3])
    return res

def blood_layout():
    src=open('ffi.blood').read()
    res={}
    for name,fields in STRUCTS.items():
        m=re.search(r'@repr\(C\)\s*(?:pub\s+)?struct\s+'+re.escape(name)+r'\s*\{(.*?)\}', src, re.S)
        if not m: continue
        body=m.group(1)
        bfields=[]
        for fm in re.finditer(r'pub\s+(\w+)\s*:\s*([^,\n]+)', body):
            bfields.append((fm.group(1), fm.group(2).strip()))
        off=0; maxa=1; flayout={}
        def align(x,a): return (x + (a-1))//a*a
        def size_align(ty):
            ty=ty.strip()
            if ty in ('u32','i32','f32'): return 4,4
            if ty in ('u64','i64','f64','usize','isize'): return 8,8
            if ty in ('u16','i16'): return 2,2
            if ty in ('u8','i8','bool'): return 1,1
            return 8,8
        for fn,ty in bfields:
            sz,al=size_align(ty); off=align(off,al); flayout[fn]=off; off+=sz
            if al>maxa: maxa=al
        off=align(off,maxa)
        res[name]={'sizeof':off,'fields':flayout}
    return res

def main():
    c=c_layout(); b=blood_layout(); bad=False
    for name,fields in STRUCTS.items():
        if name not in c: print('MISSING C',name); bad=True; continue
        if name not in b: print('MISSING BLOOD',name); bad=True; continue
        if c[name]['sizeof']!=b[name]['sizeof']:
            print('SIZE MISMATCH',name,'c=',c[name]['sizeof'],'blood=',b[name]['sizeof']); bad=True
        for cn,bn,ty in fields:
            if cn not in c[name]['fields']: print('MISSING C FIELD',name,cn); bad=True; continue
            if bn not in b[name]['fields']: print('MISSING BLOOD FIELD',name,bn); bad=True; continue
            if c[name]['fields'][cn]!=b[name]['fields'][bn]:
                print('OFFSET MISMATCH',name,bn,'c=',c[name]['fields'][cn],'blood=',b[name]['fields'][bn]); bad=True
    if bad: sys.exit(1)
    print('layout_diff: OK (',len(STRUCTS),'structs)')

if __name__=='__main__': main()
