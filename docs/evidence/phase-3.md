# Phase 3 Evidence (local)

## Environment
- Machine: local (AMD RX 9070 XT + lavapipe present)
- Mode: `local` (both devices required)

## Command
```bash
bash tools/gate3.sh local
```

## Output
```text
== GATE 3 (mode=local) ==
NOTE: A SKIP is never a pass. lavapipe mode prints LAVAPIPE PARTIAL (not GATE 3: PASS). Only local mode with both devices may print GATE 3: PASS.
MEMORY_GROWTH_THRESHOLD_KB=65536 (VmRSS kB, /proc/self/status, fixed before run)
== item 1: devices listed and explicitly selectable ==
PASS: lavapipe listed and explicitly selectable
DEVICE[0] name=AMD Radeon RX 9070 XT (RADV GFX1201) type=2
DEVICE[1] name=AMD Ryzen 9 9950X 16-Core Processor (RADV RAPHAEL_MENDOCINO) type=1
DEVICE[2] name=llvmpipe (LLVM 23.1.7, 256 bits) type=4
SELECTED name=llvmpipe (LLVM 23.1.7, 256 bits) qf=0
PASS: RX 9070 XT listed and explicitly selectable
DEVICE[0] name=AMD Radeon RX 9070 XT (RADV GFX1201) type=2
SELECTED name=AMD Radeon RX 9070 XT (RADV GFX1201) qf=0
== item 2: 1000 create/destroy cycles, zero validation errors ==
PASS: 1000 create/destroy cycles zero validation errors
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
cycles=1000 validation=1
CYCLES_OK=1000
VALIDATION_ERRORS=0
== item 3: no steady memory growth (1000 vs 10000, C baseline) ==
C_BASELINE_RSS0_KB=32864
C_BASELINE_RSS1_KB=32864
C_BASELINE_RSS2_KB=32864
C_BASELINE_DELTA_KB=0
C_BASELINE_N1=1000
C_BASELINE_N2=10000
PASS: no steady memory growth (C baseline delta=0kB <= 65536kB)
== item 4: failure at each creation step cleans up correctly ==
PASS: failure at each creation step cleans up correctly
WARNING: radv is not a conformant Vulkan implementation, testing use only.
WARNING: radv is not a conformant Vulkan implementation, testing use only.
STEP1_BAD_LAYER rc=-6 (expected failure)
STEP2_BAD_EXT rc=-7 (expected failure)
STEP3_BAD_DEVICE_EXT rc=-7 (expected failure)
STEP4_OK
VALIDATION_ERRORS=0
CLEANUP_OK
== item 5: negative control (skip one destroy => gate fails) ==
PASS: negative control: skipping one destroy makes gate fail (right reason)
== negative control: clean run (must pass) ==
CLEAN_RUN=PASS
WARNING: radv is not a conformant Vulkan implementation, testing use only.
VALIDATION_ERRORS=0
== negative control: skip one destroy (must fail for right reason) ==
SKIP_RUN_EXIT=10
WARNING: radv is not a conformant Vulkan implementation, testing use only.
[VK_VALIDATION] vkDestroyDevice(): VkDevice 0x559906644f80 has 1 leaked objects that have not been destroyed.
VkBuffer 0x20000000002
The Vulkan spec states: All child objects created on device that can be destroyed or freed must have been destroyed or freed prior to destroying device (https://docs.vulkan.org/spec/latest/chapters/devsandqueues.html#VUID-vkDestroyDevice-device-05137)
validation errors detected
SKIPPED_DESTROY_BUFFER=1
VALIDATION_ERRORS=1
NEGATIVE_CONTROL_OK validation_errors=1 (skip-destroy detected)
== SUMMARY ==
PASS=6 FAIL=0 SKIP_RX=0
GATE 3: PASS
EXIT:0
```
