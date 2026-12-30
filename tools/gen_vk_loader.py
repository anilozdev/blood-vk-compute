#!/usr/bin/env python3
import re, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
hdr_path = os.path.join(ROOT, 'tools/layout_check/vk_hdr/include/vulkan/vulkan_core.h')
hdr = open(hdr_path).read()
ffi = open(os.path.join(ROOT,'src/vk/ffi.blood')).read()
names = sorted(set(re.findall(r'=\s*"(vk[A-Za-z0-9_]+)"', ffi)))

defs = []
for n in names:
    m = re.search(r'typedef\s+(.+?)\s*\(VKAPI_PTR \*PFN_' + re.escape(n) + r'\)\s*\(([^;]*)\);', hdr)
    if not m:
        print('MISSING', n); sys.exit(1)
    ret = ' '.join(m.group(1).split())
    args = ' '.join(m.group(2).split())
    defs.append((n, ret, args))

out = []
out.append(r'''#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <vulkan/vulkan.h>

#if defined(_WIN32)
#include <windows.h>
static HMODULE g_vk_lib = NULL;
static void *bv_dlsym(const char *name){ return (void*)GetProcAddress(g_vk_lib, name); }
static int bv_dlopen_path(const char *path){ g_vk_lib = LoadLibraryA(path); return g_vk_lib != NULL; }
static void bv_dlclose_lib(void){ if(g_vk_lib){ FreeLibrary(g_vk_lib); g_vk_lib=NULL; } }
#else
#include <dlfcn.h>
static void *g_vk_lib = NULL;
static void *bv_dlsym(const char *name){ return dlsym(g_vk_lib, name); }
static int bv_dlopen_path(const char *path){ g_vk_lib = dlopen(path, RTLD_NOW | RTLD_LOCAL); return g_vk_lib != NULL; }
static void bv_dlclose_lib(void){ if(g_vk_lib){ dlclose(g_vk_lib); g_vk_lib=NULL; } }
#endif

static char g_missing_symbol[256];
static int32_t g_load_status = 0; /* 0=not loaded, 1=loaded, -1000=loader missing, -1001=symbol missing */
static char g_load_path[1024];

const char *bv_vk_last_missing_symbol(void){ return g_missing_symbol; }
int32_t bv_vk_load_status(void){ return g_load_status; }

''')

# use PFN typedefs from vulkan.h
for n,ret,args in defs:
    out.append(f'static PFN_{n} pfn_{n} = NULL;')
out.append('')

# loader
out.append(r'''
static void bv_vk_clear(void){
''')
for n,ret,args in defs:
    out.append(f'    pfn_{n} = NULL;')
out.append(r'''}
''')

out.append(r'''
int32_t bv_vk_load(const char *path){
    const char *p = path;
    if(p == NULL || p[0] == '\0'){
#if defined(_WIN32)
        p = "vulkan-1.dll";
#elif defined(__APPLE__)
        p = "libvulkan.1.dylib";
#else
        p = "libvulkan.so.1";
#endif
    }
    strncpy(g_load_path, p, sizeof(g_load_path)-1);
    g_load_path[sizeof(g_load_path)-1] = '\0';
    bv_vk_clear();
    g_missing_symbol[0] = '\0';
    if(!bv_dlopen_path(g_load_path)){
        g_load_status = -1000;
        return -1000;
    }
''')

for n,ret,args in defs:
    out.append(f'    pfn_{n} = (PFN_{n})bv_dlsym("{n}");')
    out.append(f'    if(!pfn_{n}){{ strncpy(g_missing_symbol, "{n}", sizeof(g_missing_symbol)-1); g_missing_symbol[sizeof(g_missing_symbol)-1]=\'\\0\'; bv_dlclose_lib(); bv_vk_clear(); g_load_status = -1001; return -1001; }}')

out.append(r'''
    g_load_status = 1;
    return 0;
}

int32_t bv_vk_unload(void){
    bv_dlclose_lib();
    bv_vk_clear();
    g_load_status = 0;
    return 0;
}
''')

# forwarders
out.append('/* forwarding symbols (keep Vulkan ABI names for Blood extern service) */')
for n,ret,args in defs:
    # build arg names
    # parse args
    if args.strip() == 'void':
        call_args = ''
        params = 'void'
    else:
        # split by comma at top level
        parts = []
        depth=0; cur=''
        for ch in args:
            if ch=='(' : depth+=1
            if ch==')' : depth-=1
            if ch==',' and depth==0:
                parts.append(cur.strip()); cur=''
            else:
                cur+=ch
        if cur.strip(): parts.append(cur.strip())
        # extract param name (last token, remove arrays/pointers)
        names_list = []
        decls = []
        for i,p in enumerate(parts):
            p=p.strip()
            # handle function pointer params like void (*pfn)(...)
            mfp = re.search(r'\(\s*\*\s*(\w+)\s*\)\s*\(', p)
            if mfp:
                pname = mfp.group(1)
                names_list.append(pname)
                decls.append(p)
                continue
            # normal: type name
            # remove trailing array
            p2 = p
            m = re.match(r'(.*?)(\w+)\s*(\[[^\]]*\])?$', p2)
            if m:
                pname = m.group(2)
                # avoid keywords/types
                if pname in ('void','char','int','float','double','uint32_t','int32_t','uint64_t','int64_t','size_t'):
                    pname = f'arg{i}'
                    decls.append(p + ' ' + pname)
                    names_list.append(pname)
                    continue
                names_list.append(pname)
                decls.append(p)
            else:
                pname = f'arg{i}'
                decls.append(p + ' ' + pname)
                names_list.append(pname)
        params = ', '.join(decls)
        call_args = ', '.join(names_list)

    out.append(f'{ret} {n}({params}){{')
    if ret.strip() == 'void':
        out.append(f'    if(!pfn_{n}) return;')
        out.append(f'    pfn_{n}({call_args});')
    elif ret.strip() == 'VkResult':
        out.append(f'    if(g_load_status == 0) bv_vk_load(NULL);')
        out.append(f'    if(!pfn_{n}) return (VkResult)(-3);')
        out.append(f'    return pfn_{n}({call_args});')
    elif '*' in ret or ret.strip().endswith('PFN_vkVoidFunction'):
        out.append(f'    if(g_load_status == 0) bv_vk_load(NULL);')
        out.append(f'    if(!pfn_{n}) return 0;')
        out.append(f'    return pfn_{n}({call_args});')
    elif 'uint64_t' in ret or 'VkDeviceAddress' in ret or 'VkDeviceSize' in ret:
        out.append(f'    if(g_load_status == 0) bv_vk_load(NULL);')
        out.append(f'    if(!pfn_{n}) return 0;')
        out.append(f'    return pfn_{n}({call_args});')
    elif 'uint32_t' in ret:
        out.append(f'    if(g_load_status == 0) bv_vk_load(NULL);')
        out.append(f'    if(!pfn_{n}) return 0;')
        out.append(f'    return pfn_{n}({call_args});')
    elif 'Bool' in ret:
        out.append(f'    if(g_load_status == 0) bv_vk_load(NULL);')
        out.append(f'    if(!pfn_{n}) return 0;')
        out.append(f'    return pfn_{n}({call_args});')
    else:
        out.append(f'    if(g_load_status == 0) bv_vk_load(NULL);')
        out.append(f'    if(!pfn_{n}) return ({ret})0;')
        out.append(f'    return pfn_{n}({call_args});')
    out.append('}')
    out.append('')

open(os.path.join(ROOT,'src/vk_loader.c'),'w').write('\n'.join(out)+'\n')
print('ok', len(defs))
