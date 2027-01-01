# Troubleshooting

## `blood check` fails

- Run from the repository root.
- Ensure the Blood toolchain is `0.0.26`.
- Confirm tests are under `tests/` and the package batches in `package.blood` still include `tests/*_tests.blood`.
- Do not edit generated files by hand; regenerate shaders with
  `python3 tools/compile_shaders.py`.

## No GPU is found

- Set `VK_DRIVER_FILES` to the correct ICD JSON file.
- Use lavapipe for CI or machines without a discrete GPU:
  `VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json`.
- Verify the device with `vulkaninfo --summary`.

## Validation errors

- Run with `VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation`.
- Inspect the ring buffer with `VulkanFFI.bv_debug_print_all()` in tests.
- Validation errors are counted by `validation_error_count()` and must be zero
  for passing gates.
- Call `query_device_fault_info` only after a Vulkan call returns
  `VkErrorKind.DeviceLost`. Calling it on a healthy device trips
  `VUID-vkGetDeviceFaultInfoEXT-device-07336`.

## Out-of-memory errors

- `create_buffer` performs a pre-check against
  `dev.info.max_memory_allocation_size`.
- Reduce allocation size or use `MemoryPool` for sub-allocation.
- OOM returns `VkErrorKind.OutOfDeviceMemory`.

## Timeout errors

- Increase the `--timeout` value for large dispatches.
- Ensure the process is not competing with another GPU workload.
- Runs are intended to be headless, compute-only, and sequential.

## Timeline semaphores on lavapipe

- lavapipe does not support timeline semaphores. Tests that require them are
  skipped there and run on the RX 9070 XT.
