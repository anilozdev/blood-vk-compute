#!/usr/bin/env python3
import glob, re, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VK_HDR = '/tmp/Vulkan-Headers/include'

def parse_structs():
    structs = []
    for path in sorted(glob.glob(os.path.join(ROOT, 'src/vk/*.blood'))):
        s = open(path).read()
        for m in re.finditer(r'@repr\(C\)\s*(?:pub\s+)?struct\s+(\w+)\s*\{(.*?)\}', s, re.S):
            name = m.group(1); body = m.group(2)
            fields = []
            for fm in re.finditer(r'pub\s+(\w+)\s*:\s*([A-Za-z0-9_]+)', body):
                fields.append((fm.group(1), fm.group(2).strip()))
            if not fields:
                print(f'FAIL: struct {name} has no parsed fields', file=sys.stderr)
                sys.exit(1)
            structs.append({'name': name, 'fields': fields, 'path': path})
    return structs

STRUCTS = parse_structs()
STRUCT_MAP = {s['name']: s for s in STRUCTS}

# sentinel values
def c_sentinel(ty, idx, elem):
    # elem 0 or 1
    base = idx + (0x100 if elem == 1 else 0)
    if ty == 'u32': return str(0x1000 + base)
    if ty == 'i32': return str(0x2000 + base) if elem == 0 else str(-(0x2000 + base))
    if ty == 'u64': return f'0x1122334455660000ULL + {base}ULL'
    if ty == 'f32': return f'{1.0 + idx + (1.0 if elem==1 else 0.0)}f'
    if ty == 'u16': return str(0x100 + base)
    if ty == 'i16': return str(0x80 + base)
    if ty == 'u8': return str(0x10 + (idx % 200))
    if ty == 'i8': return str(0x20 + (idx % 100))
    raise SystemExit(f'unknown type {ty}')

def blood_sentinel(ty, idx, elem):
    base = idx + (0x100 if elem == 1 else 0)
    if ty == 'u32': return hex(0x1000 + base)
    if ty == 'i32':
        v = 0x2000 + base
        return str(-v) if elem == 1 else str(v)
    if ty == 'u64': return hex(0x1122334455660000 + base)
    if ty == 'f32':
        v = 1.0 + idx + (1.0 if elem==1 else 0.0)
        return repr(v)
    if ty == 'u16': return hex(0x100 + base)
    if ty == 'i16': return str(0x80 + base)
    if ty == 'u8': return hex(0x10 + (idx % 200))
    if ty == 'i8': return str(0x20 + (idx % 100))
    raise SystemExit(f'unknown type {ty}')

# generate C
c = []
c.append('#include <stdint.h>')
c.append('#include <string.h>')
c.append('#include <stdio.h>')
c.append('#include <stddef.h>')
c.append('#include <vulkan/vulkan.h>')
c.append('')

def _snake_to_camel(name):
    parts = name.split('_')
    return parts[0] + ''.join(p.capitalize() for p in parts[1:])

# Emit C definitions for non-Vulkan-header structs (our own @repr(C) types)
for st in STRUCTS:
    if st['name'] == 'VkDispatch':
        fields_c = []
        for fn,ty in st['fields']:
            cty = {'u32':'uint32_t','i32':'int32_t','u64':'uint64_t','i64':'int64_t','u16':'uint16_t','i16':'int16_t','u8':'uint8_t','i8':'int8_t','f32':'float','f64':'double'}.get(ty,'uint64_t')
            fields_c.append(f'    {cty} {_snake_to_camel(fn)};')
        c.append(f'typedef struct {st["name"]} {{')
        c.extend(fields_c)
        c.append(f'}} {st["name"]};')
        c.append('')
c.append('static int g_fail = 0;')
c.append('static void bad(const char *m){ fprintf(stderr, "BAD: %s\\n", m); g_fail = 1; }')
c.append('')

def snake_to_camel(name):
    parts = name.split('_')
    # keep as lowerCamel: s_type -> sType, p_next -> pNext, pp_enabled... -> ppEnabled...
    return parts[0] + ''.join(p.capitalize() for p in parts[1:])

FIELD_MAP = {
  ('VkImageCreateInfo','extent_width'): 'extent.width',
  ('VkImageCreateInfo','extent_height'): 'extent.height',
  ('VkImageCreateInfo','extent_depth'): 'extent.depth',
  ('VkImageViewCreateInfo','comp_r'): 'components.r',
  ('VkImageViewCreateInfo','comp_g'): 'components.g',
  ('VkImageViewCreateInfo','comp_b'): 'components.b',
  ('VkImageViewCreateInfo','comp_a'): 'components.a',
  ('VkImageViewCreateInfo','aspect_mask'): 'subresourceRange.aspectMask',
  ('VkImageViewCreateInfo','base_mip_level'): 'subresourceRange.baseMipLevel',
  ('VkImageViewCreateInfo','level_count'): 'subresourceRange.levelCount',
  ('VkImageViewCreateInfo','base_array_layer'): 'subresourceRange.baseArrayLayer',
  ('VkImageViewCreateInfo','layer_count'): 'subresourceRange.layerCount',
  ('VkBufferImageCopy','aspect_mask'): 'imageSubresource.aspectMask',
  ('VkBufferImageCopy','mip_level'): 'imageSubresource.mipLevel',
  ('VkBufferImageCopy','base_array_layer'): 'imageSubresource.baseArrayLayer',
  ('VkBufferImageCopy','layer_count'): 'imageSubresource.layerCount',
  ('VkBufferImageCopy','offset_x'): 'imageOffset.x',
  ('VkBufferImageCopy','offset_y'): 'imageOffset.y',
  ('VkBufferImageCopy','offset_z'): 'imageOffset.z',
  ('VkBufferImageCopy','extent_width'): 'imageExtent.width',
  ('VkBufferImageCopy','extent_height'): 'imageExtent.height',
  ('VkBufferImageCopy','extent_depth'): 'imageExtent.depth',
  ('VkQueueFamilyProperties','min_image_transfer_granularity_width'): 'minImageTransferGranularity.width',
  ('VkQueueFamilyProperties','min_image_transfer_granularity_height'): 'minImageTransferGranularity.height',
  ('VkQueueFamilyProperties','min_image_transfer_granularity_depth'): 'minImageTransferGranularity.depth',
}

def snake_to_camel(name):
    parts = name.split('_')
    return parts[0] + ''.join(p.capitalize() for p in parts[1:])

def c_field_name(struct_name, fname):
    return FIELD_MAP.get((struct_name, fname), snake_to_camel(fname))

def emit_field_checks(st_name, prefix, fname, ty, idx, access):
    lines = []
    caccess = access # already C name
    if ty in STRUCT_MAP:
        # nested struct
        nested = STRUCT_MAP[ty]
        for j,(nf, nt) in enumerate(nested['fields']):
            lines.extend(emit_field_checks(st_name, prefix + fname + '.', nf, nt, idx*100+j, caccess + '.' + c_field_name(ty, nf)))
        return lines
    if ty == 'f32':
        for elem in (0,1):
            v = 1.0 + idx + (1.0 if elem==1 else 0.0)
            lo = v - 0.01; hi = v + 0.01
            lines.append(f'  {{ float v; memcpy(&v, (const uint8_t*)&{access}, sizeof(v)); if(!(v > {lo}f && v < {hi}f)) bad("{st_name}.{prefix}{fname}[{elem}]"); }}' if False else None)
        # actually need per element
        lines = []
        v0 = 1.0 + idx
        v1 = 1.0 + idx + 1.0
        lines.append(f'  {{ float v; memcpy(&v, (const uint8_t*)&a.{access}, sizeof(v)); if(!(v > {v0-0.01}f && v < {v0+0.01}f)) bad("{st_name}.{prefix}{fname}[0]"); }}')
        lines.append(f'  {{ float v; memcpy(&v, (const uint8_t*)&b.{access}, sizeof(v)); if(!(v > {v1-0.01}f && v < {v1+0.01}f)) bad("{st_name}.{prefix}{fname}[1]"); }}')
        return lines
    cty = {'u32':'uint32_t','i32':'int32_t','u64':'uint64_t','i64':'int64_t','u16':'uint16_t','i16':'int16_t','u8':'uint8_t','i8':'int8_t'}.get(ty)
    if not cty:
        raise SystemExit(f'unsupported field type {ty} in {st_name}.{fname}')
    v0 = c_sentinel(ty, idx, 0)
    v1 = c_sentinel(ty, idx, 1)
    lines.append(f'  {{ {cty} v; memcpy(&v, (const uint8_t*)&a.{access}, sizeof(v)); if(v != ({cty})({v0})) bad("{st_name}.{prefix}{fname}[0]"); }}')
    lines.append(f'  {{ {cty} v; memcpy(&v, (const uint8_t*)&b.{access}, sizeof(v)); if(v != ({cty})({v1})) bad("{st_name}.{prefix}{fname}[1]"); }}')
    return lines

for st in STRUCTS:
    n = st['name']
    c.append(f'int check_{n}(const {n} *arr){{')
    c.append(f'  {n} a; {n} b; memcpy(&a, &arr[0], sizeof(a)); memcpy(&b, &arr[1], sizeof(b));')
    c.append(f'  if(sizeof({n}) == 0) bad("{n}.sizeof");')
    for i,(fn,ty) in enumerate(st['fields']):
        c.extend(emit_field_checks(n, '', fn, ty, i, c_field_name(n, fn)))
    c.append(f'  if(!g_fail) printf("OK {n} size=%zu\\n", sizeof({n}));')
    c.append(f'  return g_fail ? 1 : 0;')
    c.append('}')
    c.append('')

# main that calls nothing (individual checks called from blood)
c.append('int sentinel_dummy(void){ return 0; }')

os.makedirs(os.path.join(ROOT,'tools/layout_check'), exist_ok=True)
open(os.path.join(ROOT,'tools/layout_check/check.c'),'w').write('\n'.join(c)+'\n')

# generate Blood
b = []
b.append('namespace layout_check')
b.append('')
# Need struct definitions (copy from src/vk/ffi.blood) - easiest to import by duplicating defs.
# But easier to just include the same struct defs. We'll read them.
# Actually we can generate struct defs.
# Collect all struct defs from src/vk
struct_defs = []
for path in sorted(glob.glob(os.path.join(ROOT, 'src/vk/*.blood'))):
    s = open(path).read()
    # take all @repr(C) struct blocks
    for m in re.finditer(r'(@repr\(C\)\s*(?:pub\s+)?struct\s+\w+\s*\{.*?\})', s, re.S):
        struct_defs.append(m.group(1))
# Also need to make sure nested struct (VkPipelineShaderStageCreateInfo) is defined before use - it is in source order.

# But we also need the extern service declarations.
b.append('// generated sentinel layout check')
b.append('')
for sd in struct_defs:
    b.append(sd)
    b.append('')

b.append('extern service SentinelCheck {')
for st in STRUCTS:
    n = st['name']
    b.append(f'    fn check_{n}(@ptr arr: [{n}]) -> i32 = "check_{n}"')
b.append('}')
b.append('')

def blood_value(ty, idx, elem):
    if ty in STRUCT_MAP:
        nested = STRUCT_MAP[ty]
        parts = []
        for j,(nf,nt) in enumerate(nested['fields']):
            parts.append(f'{nf}: {blood_value(nt, idx*100+j, elem)}')
        return ty + ' { ' + ', '.join(parts) + ' }'
    if ty == 'f32':
        v = 1.0 + idx + (1.0 if elem==1 else 0.0)
        # Blood float literal
        return str(v)
    if ty == 'i32':
        base = 0x2000 + idx + (0x100 if elem==1 else 0)
        if elem == 1:
            return str(-base)
        return str(base)
    if ty == 'u32':
        base = 0x1000 + idx + (0x100 if elem==1 else 0)
        return str(base)
    if ty == 'u64':
        base = 0x1122334455660000 + idx + (0x100 if elem==1 else 0)
        return str(base)
    if ty == 'u16':
        base = 0x100 + idx + (0x100 if elem==1 else 0)
        return str(base)
    if ty == 'i16':
        base = 0x80 + idx + (0x100 if elem==1 else 0)
        return str(base)
    if ty == 'u8':
        base = 0x10 + (idx % 200)
        return str(base)
    if ty == 'i8':
        base = 0x20 + (idx % 100)
        return str(base)
    raise SystemExit(f'unknown type {ty}')

b.append('pub fn main() -> () needs { std.sys.Stdio } {')
b.append('    provide { SentinelCheck } {')
b.append('        let fail: i32 = 0')
for st in STRUCTS:
    n = st['name']
    # build two elements
    def make_struct(elem):
        parts = []
        for i,(fn,ty) in enumerate(st['fields']):
            parts.append(f'{fn}: {blood_value(ty, i, elem)}')
        return n + ' { ' + ', '.join(parts) + ' }'
    b.append(f'        let arr_{n}: Vec<{n}> = Vec.new<{n}>()')
    b.append(f'        arr_{n}.push({make_struct(0)})')
    b.append(f'        arr_{n}.push({make_struct(1)})')
    b.append(f'        let r_{n} = SentinelCheck.check_{n}(arr_{n}.view_of())')
    b.append(f'        if r_{n} != 0 {{ fail = 1 }}')
b.append('        if fail == 0 {')
b.append(f'            std.sys.Stdio.eprintln("SENTINEL_OK checked={len(STRUCTS)}")')
b.append('        } else {')
b.append('            std.sys.Stdio.eprintln("SENTINEL_FAIL")')
b.append('        }')
b.append('    }')
b.append('}')

open(os.path.join(ROOT,'tools/layout_check/main.blood'),'w').write('\n'.join(b)+'\n')

# package
pkg = f'''Package {{
  name: "layout_check"
  version: "0.1.0"
  entry: "layout_check.main"
  ffi: Ffi {{
    symbols: [{", ".join('"' + 'check_' + s['name'] + '"' for s in STRUCTS)}]
    common: Link {{ c_sources: ["check.c"], include_dirs: ["vk_hdr/include"] }}
  }}
}}
'''
open(os.path.join(ROOT,'tools/layout_check/package.blood'),'w').write(pkg)

# also write list of checked struct names
os.makedirs(os.path.join(ROOT,'docs/evidence'), exist_ok=True)
open(os.path.join(ROOT,'docs/evidence/layout_checked_expected.txt'),'w').write(''.join(s['name']+'\n' for s in STRUCTS))

print(f'generated: {len(STRUCTS)} structs')
for s in STRUCTS:
    print(' -', s['name'], f'({len(s["fields"])} fields)')
