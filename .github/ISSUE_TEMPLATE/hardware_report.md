---
name: Hardware compatibility report
about: Report gate7/gate8 results on an untested GPU
title: "[Hardware] "
labels: hardware
assignees: ""
---

## Hardware
- GPU model:
- Vendor:
- Driver:
- Vulkan version (from `vulkaninfo`):

## OS
- OS / distro:
- Kernel:

## Gate results
Paste output of:
```sh
bash tools/gate7.sh local
bash tools/gate8.sh local
```

## blood check
```sh
~/.blood/toolchains/v0.0.26/blood check
```

## clang
```sh
clang -fsyntax-only -Wall -Wextra -Werror src/vk_helpers.c src/vk_kernels.c
```

## Notes
Any validation errors, crashes, or performance observations.