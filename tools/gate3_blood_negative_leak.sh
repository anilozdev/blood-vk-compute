#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BLOOD="${BLOOD:-$HOME/.blood/toolchains/v0.0.26/blood}"
CC_BIN="${CC:-clang}"
VK_CFLAGS="${VK_CFLAGS:-}"
VK_LDFLAGS="${VK_LDFLAGS:--lvulkan}"
if [ -z "$VK_CFLAGS" ]; then
  if [ -f /usr/include/vulkan/vulkan.h ]; then VK_CFLAGS=""; elif [ -f src/vulkan_include/vulkan/vulkan.h ]; then VK_CFLAGS="-Isrc/vulkan_include"; elif [ -f tools/layout_check/vk_hdr/include/vulkan/vulkan.h ]; then VK_CFLAGS="-Itools/layout_check/vk_hdr/include"; fi
fi
LVP_ICD="${LVP_ICD:-/usr/share/vulkan/icd.d/lvp_icd.json}"

TMP="/tmp/gate3_blood_neg_leak_$$"
rm -rf "$TMP"
cp -R "$ROOT" "$TMP"

# Add a leaky memory-growth test (leaks 64KB host memory per cycle in Blood).
cat >> "$TMP/gate3_blood_neg_leak_test.blood" << 'BLOOD'
namespace blood_vk_compute

test "gate3 blood negative mem_leak lavapipe" {
    let __vk_dispatch = provide { Dl } { vk_load_default() }
    provide { std.Unsafe } {
    provide { VulkanRaw, VulkanHelpers, LibC, VulkanFFI.Loaded(__vk_dispatch) } {
        let idx = probe_device_index("llvmpipe")?
        assert idx >= 0
        let di = idx.to_u32()
        // warmup
        let w: u32 = 0
        while w < 100 {
            let ctx = create_context_with_options(ContextOptions { validation: false, validation_required: false, debug_utils: false, api_version: VK_API_VERSION_1_3 })?
            let dev = create_compute_device_by_index(ctx, di, DeviceOptions { queue_preference: QueuePreference.DefaultCompute, features: DeviceFeatures {} })?
            destroy_device(move dev)
            destroy_context(move ctx)
            // INTENTIONAL LEAK (negative control): leak 64KB host memory per cycle
            VulkanFFI.bv_leak_bytes(65536)
            w = w + 1
        }
        let rss0 = VulkanFFI.bv_vmrss_kb()
        let i: u32 = 0
        while i < 1000 {
            let ctx = create_context_with_options(ContextOptions { validation: false, validation_required: false, debug_utils: false, api_version: VK_API_VERSION_1_3 })?
            let dev = create_compute_device_by_index(ctx, di, DeviceOptions { queue_preference: QueuePreference.DefaultCompute, features: DeviceFeatures {} })?
            destroy_device(move dev)
            destroy_context(move ctx)
            VulkanFFI.bv_leak_bytes(65536)
            i = i + 1
        }
        let rss1 = VulkanFFI.bv_vmrss_kb()
        let j: u32 = 1000
        while j < 10000 {
            let ctx = create_context_with_options(ContextOptions { validation: false, validation_required: false, debug_utils: false, api_version: VK_API_VERSION_1_3 })?
            let dev = create_compute_device_by_index(ctx, di, DeviceOptions { queue_preference: QueuePreference.DefaultCompute, features: DeviceFeatures {} })?
            destroy_device(move dev)
            destroy_context(move ctx)
            VulkanFFI.bv_leak_bytes(65536)
            j = j + 1
        }
        let rss2 = VulkanFFI.bv_vmrss_kb()
        VulkanFFI.bv_print_rss(rss0, rss1, rss2)
    }
    }
}
BLOOD

mkdir -p /tmp/gate3
$CC_BIN -O2 -Wall -Wextra -Werror "$ROOT/tools/gate3_mem_baseline.c" -o /tmp/gate3/mem_baseline $VK_CFLAGS $VK_LDFLAGS
VK_DRIVER_FILES="$LVP_ICD" /tmp/gate3/mem_baseline 1000 10000 "llvmpipe" > /tmp/gate3/neg_leak_c.txt 2>&1
c_delta=$(grep "C_BASELINE_DELTA_KB=" /tmp/gate3/neg_leak_c.txt | tail -1 | cut -d= -f2)

cd "$TMP"
set +e
VK_DRIVER_FILES="$LVP_ICD" "$BLOOD" test --engine native --timeout 1200 --show-output -k "gate3 blood negative mem_leak lavapipe" > /tmp/gate3_blood_neg_leak.out 2>&1
rc=$?
set -e
echo "NEGATIVE_LEAK_EXIT=$rc"
tail -40 /tmp/gate3_blood_neg_leak.out || true
if [ "$rc" -ne 0 ]; then
  echo "NEGATIVE_CONTROL_BAD: leaky test crashed/failed to run (not a memory-threshold failure)"
  exit 1
fi
b_rss1=$(grep "BLOOD_RSS1_KB=" /tmp/gate3_blood_neg_leak.out | tail -1 | cut -d= -f2)
b_rss2=$(grep "BLOOD_RSS2_KB=" /tmp/gate3_blood_neg_leak.out | tail -1 | cut -d= -f2)
b_delta=$(grep "BLOOD_DELTA_KB=" /tmp/gate3_blood_neg_leak.out | tail -1 | cut -d= -f2)
echo "C_BASELINE_DELTA_KB=${c_delta}"
echo "BLOOD_LEAK_RSS1_KB=${b_rss1} BLOOD_LEAK_RSS2_KB=${b_rss2} BLOOD_LEAK_DELTA_KB=${b_delta}"
if [ -z "$b_delta" ] || [ -z "$c_delta" ]; then
  echo "NEGATIVE_CONTROL_BAD: could not parse deltas"
  exit 1
fi
diff=$((b_delta - c_delta))
echo "BLOOD_MINUS_C_DELTA_KB=${diff} (threshold 4096)"
if [ "$diff" -gt 4096 ]; then
  echo "NEGATIVE_CONTROL_OK: leaky Blood run exceeds threshold (${diff}kB > 4096kB) => item 3 would FAIL (right reason: memory growth)"
  exit 0
fi
echo "NEGATIVE_CONTROL_BAD: leaky run did not exceed threshold (${diff}kB)"
exit 1
