#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BLOOD="${BLOOD:-$(command -v blood 2>/dev/null || echo "$HOME/.blood/toolchains/v0.0.26/blood")}"
TMP="/tmp/opencode/gate2-neg"
rm -rf "$TMP"
mkdir -p "$TMP"
cp -R "$ROOT/." "$TMP/repo"
rm -rf "$TMP/repo/tools/layout_check/layout_check" "$TMP/repo/tools/layout_check/vk_hdr" "$TMP/repo/src/vulkan_include" "$TMP/repo/blood_vk_compute"
cd "$TMP/repo"
ROOT_NEG="$TMP/repo"
bash tools/ensure_vulkan_headers.sh >/tmp/neg_hdr.txt 2>&1
mkdir -p docs/evidence

echo "== negative control: unchecked new struct =="
cp src/vk/ffi.blood /tmp/ffi.bak
cat >> src/vk/ffi.blood << 'BLOOD'

@repr(C)
pub struct VkUncheckedSentinel {
    pub a: u32
    pub b: u64
}
BLOOD
python3 tools/check_vk_layout.py > docs/evidence/neg_unchecked_struct.txt 2>&1 && { echo "FAIL: unchecked struct should have failed"; exit 1; } || true
if grep -q "FAIL" docs/evidence/neg_unchecked_struct.txt; then echo "NEGATIVE_CONTROL_FAIL_DETECTED" >> docs/evidence/neg_unchecked_struct.txt; echo "ok"; else echo "missing FAIL marker"; exit 1; fi
cp /tmp/ffi.bak src/vk/ffi.blood

run_sentinel_expect_fail() {
  local name="$1"
  python3 tools/gen_layout_sentinel.py >/tmp/gen_${name}.txt 2>&1
  if ! (cd tools/layout_check && "$BLOOD" build >/tmp/build_${name}.txt 2>&1); then
    echo "BUILD FAILED (expected for negative control)" > "$ROOT_NEG/docs/evidence/neg_${name}.txt"
    tail -20 /tmp/build_${name}.txt >> "$ROOT_NEG/docs/evidence/neg_${name}.txt" || true
    echo "NEGATIVE_CONTROL_FAIL_DETECTED" >> "$ROOT_NEG/docs/evidence/neg_${name}.txt"
    echo "ok (build failed as expected)"
    return 0
  fi
  (cd tools/layout_check && ./layout_check > "$ROOT_NEG/docs/evidence/neg_${name}.txt" 2>&1) || true
  if grep -q "BAD:\|SENTINEL_FAIL" "$ROOT_NEG/docs/evidence/neg_${name}.txt"; then
    echo "NEGATIVE_CONTROL_FAIL_DETECTED" >> "$ROOT_NEG/docs/evidence/neg_${name}.txt"
    echo "ok"
  else
    echo "FAIL: ${name} did not fail"
    tail -20 "$ROOT_NEG/docs/evidence/neg_${name}.txt" || true
    exit 1
  fi
}

echo "== negative control: swapped fields =="
cp src/vk/ffi.blood /tmp/ffi.bak
python3 - <<'PY'
s=open('src/vk/ffi.blood').read()
old='''@repr(C)
pub struct VkSubmitInfo {
    pub s_type: i32
    pub p_next: u64
    pub wait_semaphore_count: u32
    pub p_wait_semaphores: u64
    pub p_wait_dst_stage_mask: u64
    pub command_buffer_count: u32
    pub p_command_buffers: u64
    pub signal_semaphore_count: u32
    pub p_signal_semaphores: u64
}'''
new='''@repr(C)
pub struct VkSubmitInfo {
    pub s_type: i32
    pub wait_semaphore_count: u32
    pub p_next: u64
    pub p_wait_semaphores: u64
    pub p_wait_dst_stage_mask: u64
    pub command_buffer_count: u32
    pub p_command_buffers: u64
    pub signal_semaphore_count: u32
    pub p_signal_semaphores: u64
}'''
assert old in s
open('src/vk/ffi.blood','w').write(s.replace(old,new))
print('patched')
PY
run_sentinel_expect_fail swapped_fields
cp /tmp/ffi.bak src/vk/ffi.blood

echo "== negative control: shifted field type =="
cp src/vk/ffi.blood /tmp/ffi.bak
python3 - <<'PY'
s=open('src/vk/ffi.blood').read()
old='''@repr(C)
pub struct VkSubmitInfo {
    pub s_type: i32
    pub p_next: u64
    pub wait_semaphore_count: u32
    pub p_wait_semaphores: u64
    pub p_wait_dst_stage_mask: u64
    pub command_buffer_count: u32
    pub p_command_buffers: u64
    pub signal_semaphore_count: u32
    pub p_signal_semaphores: u64
}'''
new='''@repr(C)
pub struct VkSubmitInfo {
    pub s_type: i32
    pub p_next: u32
    pub wait_semaphore_count: u32
    pub p_wait_semaphores: u64
    pub p_wait_dst_stage_mask: u64
    pub command_buffer_count: u32
    pub p_command_buffers: u64
    pub signal_semaphore_count: u32
    pub p_signal_semaphores: u64
}'''
assert old in s
open('src/vk/ffi.blood','w').write(s.replace(old,new))
print('patched')
PY
run_sentinel_expect_fail shifted_type
cp /tmp/ffi.bak src/vk/ffi.blood

echo "== negative control: extra trailing field =="
cp src/vk/ffi.blood /tmp/ffi.bak
python3 - <<'PY'
s=open('src/vk/ffi.blood').read()
old='''@repr(C)
pub struct VkSubmitInfo {
    pub s_type: i32
    pub p_next: u64
    pub wait_semaphore_count: u32
    pub p_wait_semaphores: u64
    pub p_wait_dst_stage_mask: u64
    pub command_buffer_count: u32
    pub p_command_buffers: u64
    pub signal_semaphore_count: u32
    pub p_signal_semaphores: u64
}'''
new='''@repr(C)
pub struct VkSubmitInfo {
    pub s_type: i32
    pub p_next: u64
    pub wait_semaphore_count: u32
    pub p_wait_semaphores: u64
    pub p_wait_dst_stage_mask: u64
    pub command_buffer_count: u32
    pub p_command_buffers: u64
    pub signal_semaphore_count: u32
    pub p_signal_semaphores: u64
    pub trailing: u64
}'''
assert old in s
open('src/vk/ffi.blood','w').write(s.replace(old,new))
print('patched')
PY
run_sentinel_expect_fail extra_trailing_field
cp /tmp/ffi.bak src/vk/ffi.blood

python3 tools/gen_layout_sentinel.py >/tmp/gen_clean.txt 2>&1

cp docs/evidence/neg_unchecked_struct.txt "$ROOT/docs/evidence/neg_unchecked_struct.txt"
cp docs/evidence/neg_swapped_fields.txt "$ROOT/docs/evidence/neg_swapped_fields.txt"
cp docs/evidence/neg_shifted_type.txt "$ROOT/docs/evidence/neg_shifted_type.txt"
cp docs/evidence/neg_extra_trailing_field.txt "$ROOT/docs/evidence/neg_extra_trailing_field.txt"

echo "negative_controls: OK"
