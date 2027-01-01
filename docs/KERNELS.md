# Kernel Reference

All 48 shaders in `shaders/` are compiled via `python3 tools/compile_shaders.py` (`glslangValidator` -> `spirv-opt -O` -> `spirv-val`). SHA-256 hashes are tracked in `shaders/manifest.sha256`. Generated accessors live in `kernels.blood`. `src/vk_kernels.c` holds the matching C arrays for baseline tools.

| Category | Kernels |
| :--- | :--- |
| **Core GPGPU** | `add`, `vector_add`, `saxpy`, `matmul` (bank-conflict-free 16x16), `batched_matmul` (tiled 16x16), `reduce_sum`, `reduce_sum_subgroup`, `prefix_sum`, `radix_sort` |
| **Elementwise / Shape** | `elementwise_binary` (add/sub/mul/div/max/min + broadcast), `elementwise_unary` (exp/log/sqrt/rsqrt/abs/neg/silu/gelu/tanh/clamp), `cast` (f32<->f16/bf16/i32), `contiguous_copy` |
| **LLM / Transformer** | `rmsnorm`, `rmsnorm_subgroup`, `add_rmsnorm`, `layernorm`, `softmax`, `softmax_subgroup`, `rope` (multi-token LLaMA/NeoX + YaRN), `swiglu`, `embedding`, `attention` (FlashAttention-2 style, `head_dim <= 256`, causal/sliding window), `flash_attention2` (tiled FlashAttention-2, `head_dim <= 128`), `flash_decoding_splitk`, `kv_cache_update`, `argmax`, `argmax_partials`, `top_k_sampling` |
| **Matrix Cores / Quantized** | `matmul_coopmat_f16` (predicated arbitrary M/N/K), `matmul_coopmat_tiled` (32x32 output tile, 4 subgroups), `matmul_f16_fallback`, `gemv_q8_0`, `gemv_q8_0_dp4a`, `gemv_q4_0`, `gemv_bitnet_i2`, `gemm_q8_0` (GGUF 34B blocks), `gemm_q4_0` (GGUF 18B blocks), `gemv_q4_k` (144B super-blocks) |
| **Vision / Audio / Training** | `conv2d`, `groupnorm`, `pool2d_resize`, `fft_1d`, `adamw`, `cross_entropy_loss`, `rmsnorm_backward`, `image_invert`, `image_sample_bilinear` |
