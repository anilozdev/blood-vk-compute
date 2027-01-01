#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BLOOD="${BLOOD:-$HOME/.blood/toolchains/v0.0.26/blood}"
TMP="/tmp/gate3_blood_neg_destroy_$$"
rm -rf "$TMP"
cp -R "$ROOT" "$TMP"
# Inject a negative-control test that skips destroy_device (leaks device) then asserts zero validation errors.
cat >> "$TMP/gate3_blood_neg_destroy_test.blood" << 'BLOOD'
namespace blood_vk_compute

test "gate3 blood negative skip_destroy" {
    let __vk_dispatch = provide { Dl } { vk_load_default() }
    provide { std.Unsafe } {
    provide { VulkanRaw, VulkanHelpers, LibC, VulkanFFI.Loaded(__vk_dispatch) } {
        VulkanFFI.bv_debug_msg_clear()
        let ctx = create_context_with_options(ContextOptions { validation: true, validation_required: true, debug_utils: true, api_version: VK_API_VERSION_1_3 })?
        let dev = create_compute_device(ctx)?
        // INTENTIONAL BUG (negative control): skip destroy_device
        destroy_context(move ctx)
        let e = validation_error_count()
        if e != 0 { VulkanFFI.bv_debug_print_all() }
        // This assert must fail because skipping destroy_device leaks the VkDevice (validation error).
        assert e == 0
        // prevent unused warning if somehow reached
        destroy_device(move dev)
    }
    }
}
BLOOD
cd "$TMP"
set +e
VK_DRIVER_FILES="${VK_DRIVER_FILES:-/usr/share/vulkan/icd.d/lvp_icd.json}" "$BLOOD" test --engine native --timeout 120 --show-output -k "gate3 blood negative skip_destroy" > /tmp/gate3_blood_neg_destroy.out 2>&1
rc=$?
set -e
echo "NEGATIVE_DESTROY_EXIT=$rc"
tail -40 /tmp/gate3_blood_neg_destroy.out || true
# Must fail (non-zero) and for the right reason: validation/leak, not build error/crash.
if [ "$rc" -eq 0 ]; then
  echo "NEGATIVE_CONTROL_BAD: test passed but should have failed"
  exit 1
fi
if grep -qiE "VUID|validation|leak|Validation Error|error_count|VALIDATION_ERRORS|vkDestroyDevice|vkDestroyInstance" /tmp/gate3_blood_neg_destroy.out; then
  echo "NEGATIVE_CONTROL_OK: skip-destroy caused validation/leak failure (right reason)"
  exit 0
fi
# also accept assertion failure from the test as long as it's the validation-error-count assert (test ran)
if grep -qiE "assert|failed=1" /tmp/gate3_blood_neg_destroy.out && ! grep -qiE "build error|compile|parse error|syntax_error" /tmp/gate3_blood_neg_destroy.out; then
  echo "NEGATIVE_CONTROL_OK: test failed (assertion) after running Blood code; check output above for validation evidence"
  exit 0
fi
echo "NEGATIVE_CONTROL_BAD: failed but not for expected validation/leak reason"
exit 1
