#!/usr/bin/env python3
import re, glob, shutil

def get_dispatch_from_sig(sig):
    if re.search(r'\bdev\s*:\s*&?Device\b', sig): return 'dev.dispatch'
    if re.search(r'\bdevice\s*:\s*&?Device\b', sig) and not re.search(r'\bdevice\s*:\s*u64\b', sig): return 'device.dispatch'
    if re.search(r'\bctx\s*:\s*&?Context\b', sig): return 'ctx.dispatch'
    if re.search(r'\bself\b', sig): return 'self.dispatch'
    if 'dispatch: VkDispatch' in sig: return 'dispatch'
    return 'dispatch'

def collect_fn_sigs(lines):
    fns=[]; i=0
    while i < len(lines):
        m=re.match(r'\s*(?:pub\s+|priv\s+)?fn\s+(\w+)\s*\(', lines[i])
        if m:
            name=m.group(1); start=i; sig=''; j=i
            while j < len(lines):
                sig += lines[j]
                if ')' in lines[j]: break
                j+=1
            pm=re.search(r'\(([^)]*)\)', sig, re.S)
            params=pm.group(1) if pm else ''
            k=i+1
            while k < len(lines):
                if re.match(r'\s*(?:pub\s+|priv\s+)?fn\s+\w+\s*\(', lines[k]) or re.match(r'\s*(?:pub\s+)?struct\s+', lines[k]):
                    break
                k+=1
            fns.append((start,k,name,sig,params)); i=k
        else:
            i+=1
    return fns

# 1) apply generated ffi/wrappers
shutil.copy('tools/ffi_indirect.blood.generated','src/vk/ffi.blood')
shutil.copy('tools/dispatch_wrappers.blood.generated','src/vk/dispatch_wrappers.blood')

# 2) fix Unsafe/Dl wiring in tests
path='gpu_integration_tests.blood'
lines=open(path).readlines(); out=[]; i=0
while i < len(lines):
    line=lines[i]
    if line.rstrip() == '    provide { VulkanFFI } {':
        out.append('    provide { std.Unsafe } {\n')
        out.append('    provide { VulkanFFI, Dl } {\n')
        i+=1; depth=1; block=[]
        while i < len(lines) and depth>0:
            l=lines[i]
            for ch in l:
                if ch=='{': depth+=1
                if ch=='}': depth-=1
            block.append(l); i+=1
        out.extend(block); out.append('    }\n'); continue
    out.append(line); i+=1
open(path,'w').write(''.join(out))

# 3) transform lib/infra/runtime_ext
for path,do_structs in [('lib.blood',True),('infra.blood',False),('runtime_ext.blood',False)]:
    s=open(path).read(); orig=s
    if do_structs:
        s=s.replace("""pub struct Context {
    priv instance: u64
    priv api_version: u32
    priv validation_enabled: bool
    priv debug_utils_enabled: bool
    priv debug_messenger: u64
    priv fn_destroy_debug_messenger: u64
    priv fn_get_coop_mat_props: u64
}""","""pub struct Context {
    priv instance: u64
    priv api_version: u32
    priv validation_enabled: bool
    priv debug_utils_enabled: bool
    priv debug_messenger: u64
    priv fn_destroy_debug_messenger: u64
    priv fn_get_coop_mat_props: u64
    pub dispatch: VkDispatch
}""")
        s=s.replace("""pub struct Device {
    priv device: u64
    priv physical_device: u64
    priv queue: u64
    priv queue_family: u32
    priv info: DeviceInfo
    priv bda_enabled: bool
    priv timeline_enabled: bool
    priv sync2_enabled: bool
    priv coop_mat_enabled: bool
    priv push_descriptor_enabled: bool
    priv fn_set_object_name: u64
    priv fn_cmd_begin_label: u64
    priv fn_cmd_end_label: u64
    priv fn_cmd_push_descriptor_set: u64
    priv fn_get_device_fault_info: u64
}""","""pub struct Device {
    priv device: u64
    priv physical_device: u64
    priv queue: u64
    priv queue_family: u32
    priv info: DeviceInfo
    priv bda_enabled: bool
    priv timeline_enabled: bool
    priv sync2_enabled: bool
    priv coop_mat_enabled: bool
    priv push_descriptor_enabled: bool
    priv fn_set_object_name: u64
    priv fn_cmd_begin_label: u64
    priv fn_cmd_end_label: u64
    priv fn_cmd_push_descriptor_set: u64
    priv fn_get_device_fault_info: u64
    pub dispatch: VkDispatch
}""")
        old = """/// Create a headless Vulkan instance with explicit API version and optional validation layers.
pub fn create_context_with_options(opts: ContextOptions) -> Context needs { VulkanFFI } fails { VkError } {
    let loader_ver: u32 = VK_API_VERSION_1_0
    let _vrc = VulkanFFI.vkEnumerateInstanceVersion(mut loader_ver)"""
        new = """/// Create a headless Vulkan instance with explicit API version and optional validation layers.
pub fn create_context_with_options(opts: ContextOptions) -> Context needs { VulkanFFI, Dl } fails { VkError } {
    // Load Vulkan loader via Blood dlopen/dlsym.
    let default_path: Vec<u8> = Vec.new<u8>()
    default_path.push(108u8); default_path.push(105u8); default_path.push(98u8); default_path.push(118u8); default_path.push(117u8); default_path.push(108u8); default_path.push(107u8); default_path.push(97u8); default_path.push(110u8); default_path.push(46u8); default_path.push(115u8); default_path.push(111u8); default_path.push(46u8); default_path.push(49u8); default_path.push(0u8)
    let dispatch = vk_load_dispatch(default_path.view_of())?
    let loader_ver: u32 = VK_API_VERSION_1_0
    let _vrc = vkEnumerateInstanceVersion(dispatch, mut loader_ver)"""
        if old in s: s=s.replace(old,new)
    lines=s.split('\n')
    fns=collect_fn_sigs(lines)
    line_dispatch={}
    for start,end,name,sig,params in fns:
        disp=get_dispatch_from_sig(sig)
        for ln in range(start,end): line_dispatch[ln]=disp
    out=[]
    for i,line in enumerate(lines):
        if 'VulkanFFI.vk' in line:
            disp=line_dispatch.get(i,'dispatch')
            line = re.sub(r'VulkanFFI\.(vk[A-Za-z0-9_]+)\(\)', lambda mo: f'{mo.group(1)}({disp})', line)
            line = re.sub(r'VulkanFFI\.(vk[A-Za-z0-9_]+)\(', lambda mo: f'{mo.group(1)}({disp}, ', line)
        out.append(line)
    s='\n'.join(out)
    # add dispatch params
    lines=s.split('\n'); fns=collect_fn_sigs(lines); need=set()
    for start,end,name,sig,params in fns:
        has_ctx = re.search(r'\bctx\s*:\s*&?Context\b', params)
        has_dev = re.search(r'\bdev\s*:\s*&?Device\b', params)
        has_device_struct = re.search(r'\bdevice\s*:\s*&?Device\b', params) and not re.search(r'\bdevice\s*:\s*u64\b', params)
        has_self = re.search(r'\bself\b', params)
        has_dispatch = 'dispatch: VkDispatch' in params
        block='\n'.join(lines[start:end])
        uses_dispatch = bool(re.search(r'\bvk[A-Za-z0-9_]+\(\s*dispatch\s*[,\)]', block))
        if uses_dispatch and not has_ctx and not has_dev and not has_device_struct and not has_self and not has_dispatch:
            need.add(start)
    out=[]
    for i,line in enumerate(lines):
        if i in need:
            m=re.match(r'(\s*(?:pub\s+|priv\s+)?fn\s+\w+\s*)\(([^)]*)\)(.*)', line, re.S)
            if m:
                prefix, params, suffix = m.groups()
                if params.strip()=='':
                    new_params='dispatch: VkDispatch'
                else:
                    new_params='dispatch: VkDispatch, ' + params
                line = prefix + '(' + new_params + ')' + suffix
            else:
                line=line.replace('(', '(dispatch: VkDispatch, ', 1)
        out.append(line)
    open(path,'w').write('\n'.join(out))
    print('transformed',path)

# caller updates
# (collect dispatch funcs)
def collect_all():
    dispatch_funcs=set()
    for path in glob.glob('*.blood') + glob.glob('src/vk/*.blood'):
        try: lines=open(path).readlines()
        except: continue
        for start,end,name,sig,params in collect_fn_sigs(lines):
            if re.match(r'\s*dispatch\s*:\s*VkDispatch\b', params.strip()): dispatch_funcs.add(name)
    return dispatch_funcs

dispatch_funcs=collect_all()
print('dispatch funcs',len(dispatch_funcs))
for path in glob.glob('*.blood') + glob.glob('examples/*.blood') + glob.glob('src/vk/*.blood'):
    try: lines=open(path).readlines()
    except: continue
    if path.endswith('dispatch_wrappers.blood.generated'): continue
    fns=collect_fn_sigs(lines); line_dispatch={}; fn_def_lines=set()
    for start,end,name,sig,params in fns:
        disp=get_dispatch_from_sig(sig); fn_def_lines.add(start)
        for ln in range(start,end): line_dispatch[ln]=disp
    changed=False; out=[]
    for i,line in enumerate(lines):
        if i in fn_def_lines: out.append(line); continue
        newline=line
        for fn in dispatch_funcs:
            if not re.search(r'\b'+re.escape(fn)+r'\(', newline): continue
            disp=line_dispatch.get(i,'dispatch')
            def sub(mo, fn=fn, disp=disp):
                after=newline[mo.end():mo.end()+120]
                for cand in [disp+',', disp+')', 'dispatch,', 'dispatch)', 'ctx.dispatch,','ctx.dispatch)','dev.dispatch,','dev.dispatch)','self.dispatch,','self.dispatch)','device.dispatch,','device.dispatch)']:
                    if after.startswith(cand): return mo.group(0)
                return fn+'('+disp+', '
            newline2=re.sub(r'\b'+re.escape(fn)+r'\(\)', fn+'('+disp+')', newline)
            if newline2!=newline: newline=newline2
            else: newline=re.sub(r'\b'+re.escape(fn)+r'\(', sub, newline)
        if newline!=line: changed=True
        out.append(newline)
    if changed:
        open(path,'w').write(''.join(out)); print('changed',path)

# post-fix lib.blood construction
path='lib.blood'; s=open(path).read()
s=s.replace("""    Context {
        instance: instance,
        api_version: api_ver,
        validation_enabled: enable_val,
        debug_utils_enabled: enable_dbg,
        debug_messenger: debug_messenger,
        fn_destroy_debug_messenger: fn_destroy_dbg,
        fn_get_coop_mat_props: fn_coop_mat,
    }""","""    Context {
        instance: instance,
        api_version: api_ver,
        validation_enabled: enable_val,
        debug_utils_enabled: enable_dbg,
        debug_messenger: debug_messenger,
        fn_destroy_debug_messenger: fn_destroy_dbg,
        fn_get_coop_mat_props: fn_coop_mat,
        dispatch: dispatch,
    }""")
s=s.replace("""    let Context {
        instance: inst,
        api_version: _,
        validation_enabled: _,
        debug_utils_enabled: _,
        debug_messenger: dm,
        fn_destroy_debug_messenger: fn_ddm,
        fn_get_coop_mat_props: _,
    } = ctx
    if inst != 0 && dm != 0 && fn_ddm != 0 {
        VulkanFFI.bv_vk_destroy_debug_messenger(fn_ddm, inst, dm)
    }
    if inst != 0 {
        vkDestroyInstance(ctx.dispatch, inst, 0)
    }""","""    let Context {
        instance: inst,
        api_version: _,
        validation_enabled: _,
        debug_utils_enabled: _,
        debug_messenger: dm,
        fn_destroy_debug_messenger: fn_ddm,
        fn_get_coop_mat_props: _,
        dispatch: dispatch,
    } = ctx
    if inst != 0 && dm != 0 && fn_ddm != 0 {
        VulkanFFI.bv_vk_destroy_debug_messenger(fn_ddm, inst, dm)
    }
    if inst != 0 {
        vkDestroyInstance(dispatch, inst, 0)
    }""")
s=s.replace("""    Device {
        device: device,
        physical_device: pd,
        queue: queue,
        queue_family: qf,
        info: info,
        bda_enabled: enable_bda,
        timeline_enabled: enable_timeline,
        sync2_enabled: enable_sync2,
        coop_mat_enabled: enable_coop_mat,
        push_descriptor_enabled: has_push_desc_ext && fn_push_desc != 0,
        fn_set_object_name: fn_set_obj_name,
        fn_cmd_begin_label: fn_begin_lbl,
        fn_cmd_end_label: fn_end_lbl,
        fn_cmd_push_descriptor_set: fn_push_desc,
        fn_get_device_fault_info: fn_fault,
    }""","""    Device {
        device: device,
        physical_device: pd,
        queue: queue,
        queue_family: qf,
        info: info,
        bda_enabled: enable_bda,
        timeline_enabled: enable_timeline,
        sync2_enabled: enable_sync2,
        coop_mat_enabled: enable_coop_mat,
        push_descriptor_enabled: has_push_desc_ext && fn_push_desc != 0,
        fn_set_object_name: fn_set_obj_name,
        fn_cmd_begin_label: fn_begin_lbl,
        fn_cmd_end_label: fn_end_lbl,
        fn_cmd_push_descriptor_set: fn_push_desc,
        fn_get_device_fault_info: fn_fault,
        dispatch: ctx.dispatch,
    }""")
s=s.replace("""    let Device {
        device: d,
        physical_device: _,
        queue: _,
        queue_family: _,
        info: _,
        bda_enabled: _,
        timeline_enabled: _,
        sync2_enabled: _,
        coop_mat_enabled: _,
        push_descriptor_enabled: _,
        fn_set_object_name: _,
        fn_cmd_begin_label: _,
        fn_cmd_end_label: _,
        fn_cmd_push_descriptor_set: _,
        fn_get_device_fault_info: _,
    } = dev
    if d != 0 {
        let _ = vkDeviceWaitIdle(dev.dispatch, d)
        vkDestroyDevice(dev.dispatch, d, 0)
    }""","""    let Device {
        device: d,
        physical_device: _,
        queue: _,
        queue_family: _,
        info: _,
        bda_enabled: _,
        timeline_enabled: _,
        sync2_enabled: _,
        coop_mat_enabled: _,
        push_descriptor_enabled: _,
        fn_set_object_name: _,
        fn_cmd_begin_label: _,
        fn_cmd_end_label: _,
        fn_cmd_push_descriptor_set: _,
        fn_get_device_fault_info: _,
        dispatch: dispatch,
    } = dev
    if d != 0 {
        let _ = vkDeviceWaitIdle(dispatch, d)
        vkDestroyDevice(dispatch, d, 0)
    }""")
open(path,'w').write(s)
print('postfix')
