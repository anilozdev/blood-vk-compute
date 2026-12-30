#!/usr/bin/env python3
import glob, re, sys

structs = []
for path in sorted(glob.glob('src/vk/*.blood')):
    src = open(path).read()
    for m in re.finditer(r'@repr\(C\)\s*(?:pub\s+)?struct\s+(\w+)\s*\{(.*?)\}', src, re.S):
        name = m.group(1); body = m.group(2)
        fields = [fm.group(1) for fm in re.finditer(r'pub\s+(\w+)\s*:\s*', body)]
        structs.append((name, fields))

total_fields = sum(len(f) for _,f in structs)
print(f"discovered={len(structs)}")
print(f"discovered_fields={total_fields}")
if len(structs) == 0:
    print('FAIL: zero structs discovered')
    sys.exit(1)

checked = set()
try:
    for line in open('docs/evidence/layout_checked.txt'):
        line=line.strip()
        if line: checked.add(line)
except FileNotFoundError:
    pass

unchecked = [n for n,_ in structs if n not in checked]
checked_fields = sum(len(f) for n,f in structs if n in checked)
print(f"checked={len(checked)} unchecked={len(unchecked)}")
print(f"checked_fields={checked_fields}")
if len(structs) != len(checked) or unchecked:
    print('FAIL: unchecked structs:')
    for u in unchecked: print(' -',u)
    sys.exit(2)
if checked_fields != total_fields:
    print(f'FAIL: field count mismatch discovered_fields={total_fields} checked_fields={checked_fields}')
    sys.exit(3)
print('layout_discovery: OK')
