#!/usr/bin/env python3
import glob, re, sys
structs=[]
for path in sorted(glob.glob('src/vk/*.blood')):
    s=open(path).read()
    for m in re.finditer(r'@repr\(C\)\s*(?:pub\s+)?struct\s+(\w+)\s*\{(.*?)\}', s, re.S):
        name=m.group(1); body=m.group(2)
        fields=[fm.group(1) for fm in re.finditer(r'pub\s+(\w+)\s*:\s*', body)]
        structs.append((name,fields))
print(f"discovered={len(structs)}")
if len(structs)==0:
    print('FAIL: zero structs discovered'); sys.exit(1)
# checked set must be provided by generated sentinel checker output
checked=set()
try:
    for line in open('docs/evidence/layout_checked.txt'):
        line=line.strip()
        if line: checked.add(line)
except FileNotFoundError:
    pass
unchecked=[n for n,_ in structs if n not in checked]
print(f"checked={len(checked)} unchecked={len(unchecked)}")
if unchecked:
    print('FAIL: unchecked structs:')
    for u in unchecked: print(' -',u)
    sys.exit(2)
print('layout_discovery: OK')
