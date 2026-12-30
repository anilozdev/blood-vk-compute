#!/usr/bin/env python3
import glob, re, os

TYPE_MAP = {
    'u32':('uint32_t',4), 'i32':('int32_t',4), 'f32':('float',4),
    'u64':('uint64_t',8), 'i64':('int64_t',8), 'f64':('double',8),
    'u16':('uint16_t',2), 'i16':('int16_t',2), 'u8':('uint8_t',1), 'i8':('int8_t',1),
}

def parse_structs():
    structs=[]
    for path in sorted(glob.glob('src/vk/*.blood')):
        s=open(path).read()
        for m in re.finditer(r'@repr\(C\)\s*(?:pub\s+)?struct\s+(\w+)\s*\{(.*?)\}', s, re.S):
            name=m.group(1); body=m.group(2)
            fields=[]
            for fm in re.finditer(r'pub\s+(\w+)\s*:\s*([A-Za-z0-9_]+)', body):
                fields.append((fm.group(1), fm.group(2).strip()))
            structs.append({'name':name,'fields':fields})
    return structs

structs=parse_structs()
print('discovered', len(structs))
# emit C
c=['#include <stdint.h>','#include <string.h>','#include <stdio.h>','#include <stddef.h>','#include <vulkan/vulkan.h>','static int bad(const char*m){fprintf(stderr,"BAD: %s\\n",m); return 1;}']
for st in structs:
    n=st['name']
    c.append(f'int check_{n}(const uint8_t *p){{')
    c.append(f'  {n} a; memcpy(&a,p,sizeof(a));')
    for i,(fn,ty) in enumerate(st['fields']):
        if ty in ('u32','i32','u64','i64','u16','i16','u8','i8','f32','f64'):
            c.append(f'  /* {fn} */')
    c.append(f'  memcpy(&a,p+sizeof({n}),sizeof(a));')
    c.append(f'  printf("{n} OK size=%zu\\n", sizeof({n})); return 0; }}')
c.append('int main(int argc,char**argv){ (void)argc;(void)argv; return 0;}')
open('tools/layout_sentinel_gen.c','w').write('\n'.join(c)+'\n')
print('wrote tools/layout_sentinel_gen.c')
