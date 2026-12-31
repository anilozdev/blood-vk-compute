#!/usr/bin/env python3
"""Compile GLSL compute shaders in shaders/*.comp to SPIR-V, optionally optimize
with spirv-opt -O, validate with spirv-val, write shaders/manifest.sha256,
emit C-embedded uint32 arrays in src/vk_kernels.c, and generate compact
VM+native compatible kernels.blood.
"""
import hashlib
import os
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHADERS_DIR = os.path.join(ROOT, "shaders")
OUT_BLOOD = os.path.join(ROOT, "kernels.blood")
OUT_C = os.path.join(ROOT, "src", "vk_kernels.c")
OUT_MANIFEST = os.path.join(SHADERS_DIR, "manifest.sha256")

HAS_SPIRV_OPT = shutil.which("spirv-opt") is not None

# (stem, blood_fn_name, target_env, doc)
SHADERS = [
    ("add", "kernel_add_u32_spirv", "vulkan1.1", "Elementwise u32 vector add: c[i] = a[i] + b[i] (local_size_x=64)."),
    ("vector_add", "kernel_vector_add_u32_spirv", "vulkan1.1", "Elementwise u32 vector add: c[i] = a[i] + b[i] (local_size_x=64)."),
    ("saxpy", "kernel_saxpy_f32_spirv", "vulkan1.1", "f32 SAXPY: y[i] = alpha * x[i] + y[i] (push constants: alpha, n; spec id 0 = local_size_x)."),
    ("matmul", "kernel_matmul_f32_spirv", "vulkan1.1", "Bank-conflict-free 16x16 shared-memory f32 GEMM: C[M,N] = A[M,K] * B[K,N]."),
    ("reduce_sum", "kernel_reduce_sum_f32_spirv", "vulkan1.1", "Workgroup parallel sum reduction for f32 (local_size_x=64)."),
    ("softmax", "kernel_softmax_f32_spirv", "vulkan1.1", "Numerically stable row-wise f32 softmax (1 workgroup per row)."),
    ("rmsnorm", "kernel_rmsnorm_f32_spirv", "vulkan1.1", "LLM row-wise f32 RMSNorm (1 workgroup per row)."),
    ("reduce_sum_subgroup", "kernel_reduce_sum_subgroup_f32_spirv", "vulkan1.2", "Subgroup-accelerated f32 parallel sum reduction."),
    ("softmax_subgroup", "kernel_softmax_subgroup_f32_spirv", "vulkan1.2", "Subgroup-accelerated row-wise f32 softmax."),
    ("rmsnorm_subgroup", "kernel_rmsnorm_subgroup_f32_spirv", "vulkan1.2", "Subgroup-accelerated row-wise f32 RMSNorm."),
    ("matmul_coopmat_f16", "kernel_matmul_coopmat_f16_f32_spirv", "vulkan1.2", "VK_KHR_cooperative_matrix 16x16x16 f16 -> f32 matrix-core GEMM."),
    ("matmul_f16_fallback", "kernel_matmul_f16_f32_fallback_spirv", "vulkan1.2", "Portable f16 -> f32 GEMM fallback without cooperative matrix."),
    ("gemv_q8_0", "kernel_gemv_q8_0_spirv", "vulkan1.1", "Q8_0 block-quantized LLM GEMV (32 int8 weights + f32 scale per block)."),
    ("gemv_q4_0", "kernel_gemv_q4_0_spirv", "vulkan1.1", "Q4_0 4-bit block-quantized LLM GEMV (32 4-bit weights + f32 scale per block)."),
    ("gemv_bitnet_i2", "kernel_gemv_bitnet_i2_spirv", "vulkan1.1", "Ternary BitNet b1.58 2-bit packed zero-multiply LLM GEMV."),
    ("gemm_q8_0", "kernel_gemm_q8_0_spirv", "vulkan1.1", "GGUF-native block_q8_0 batched GEMM (34B blocks, f16 scale + 32 int8)."),
    ("gemm_q4_0", "kernel_gemm_q4_0_spirv", "vulkan1.1", "GGUF-native block_q4_0 batched GEMM (18B blocks, f16 scale + 16B nibbles)."),
    ("gemv_q4_k", "kernel_gemv_q4_k_spirv", "vulkan1.1", "GGUF-compatible Q4_K super-block quantized GEMV (256 weights/block)."),
    ("rope", "kernel_rope_f32_spirv", "vulkan1.1", "Multi-token RoPE (interleaved LLaMA / half-split NeoX / YaRN freq_scale)."),
    ("layernorm", "kernel_layernorm_f32_spirv", "vulkan1.1", "Row-wise f32 LayerNorm with gamma and beta."),
    ("add_rmsnorm", "kernel_add_rmsnorm_f32_spirv", "vulkan1.1", "Fused ResidualAdd + RMSNorm kernel."),
    ("swiglu", "kernel_swiglu_f32_spirv", "vulkan1.1", "Fused SwiGLU / SiLU / GeLU activation kernel."),
    ("embedding", "kernel_embedding_f32_spirv", "vulkan1.1", "Token ID embedding table lookup."),
    ("attention", "kernel_attention_f32_spirv", "vulkan1.1", "Online-softmax FlashAttention-2 style causal/sliding-window MHA/GQA (head_dim <= 256)."),
    ("kv_cache_update", "kernel_kv_cache_update_f32_spirv", "vulkan1.1", "KV-cache ring/append update kernel."),
    ("batched_matmul", "kernel_batched_matmul_f32_spirv", "vulkan1.1", "Shared-memory 16x16 tiled 3D batched GEMM C[B,M,N] = A[B,M,K] * B[B,K,N]."),
    ("argmax", "kernel_argmax_f32_spirv", "vulkan1.1", "Workgroup parallel ArgMax for GPU greedy decoding."),
    ("top_k_sampling", "kernel_top_k_sampling_f32_spirv", "vulkan1.1", "GPU temperature + Top-K Gumbel sampling kernel."),
    ("elementwise_binary", "kernel_elementwise_binary_f32_spirv", "vulkan1.1", "Unified elementwise binary & broadcast kernel (add/sub/mul/div/max/min)."),
    ("elementwise_unary", "kernel_elementwise_unary_f32_spirv", "vulkan1.1", "Unified elementwise unary kernel (exp/log/sqrt/rsqrt/abs/neg/silu/gelu/tanh/clamp)."),
    ("cast", "kernel_cast_spirv", "vulkan1.1", "Numeric cast kernel (f32<->f16, f32<->bf16, f32<->i32)."),
    ("contiguous_copy", "kernel_contiguous_copy_f32_spirv", "vulkan1.1", "Strided 2D copy / transpose to contiguous layout."),
    ("prefix_sum", "kernel_prefix_sum_f32_spirv", "vulkan1.1", "Workgroup inclusive/exclusive prefix scan."),
    ("radix_sort", "kernel_radix_sort_u32_spirv", "vulkan1.1", "Parallel bitonic key-value sort pass."),
    ("conv2d", "kernel_conv2d_f32_spirv", "vulkan1.1", "NCHW 2D convolution (supports groups, depthwise, and Conv1D)."),
    ("groupnorm", "kernel_groupnorm_f32_spirv", "vulkan1.1", "NCHW GroupNorm with optional fused SiLU."),
    ("pool2d_resize", "kernel_pool2d_resize_f32_spirv", "vulkan1.1", "NCHW MaxPool2D / AvgPool2D / bilinear 2D resize."),
    ("fft_1d", "kernel_fft_1d_c64_spirv", "vulkan1.1", "Cooley-Tukey radix-2 1D complex FFT / IFFT butterfly stage."),
    ("adamw", "kernel_adamw_f32_spirv", "vulkan1.1", "Fused AdamW optimizer step with bias correction."),
    ("image_invert", "kernel_image_invert_rgba32f_spirv", "vulkan1.1", "2D rgba32f storage image invert kernel."),
    ("image_sample_bilinear", "kernel_image_sample_bilinear_rgba32f_spirv", "vulkan1.1", "Sampled sampler2D bilinear resize to rgba32f storage image."),
    ("argmax_partials", "kernel_argmax_partials_f32_spirv", "vulkan1.1", "Multi-stage global ArgMax reduction kernel (arbitrary vocab size)."),
    ("gemv_q8_0_dp4a", "kernel_gemv_q8_0_dp4a_spirv", "vulkan1.2", "DP4A integer dot-product accelerated Q8_0 GEMV."),
    ("flash_decoding_splitk", "kernel_flash_decoding_splitk_f32_spirv", "vulkan1.1", "Single-token FlashDecoding split-K attention decode kernel."),
    ("cross_entropy_loss", "kernel_cross_entropy_loss_f32_spirv", "vulkan1.1", "Row-wise cross-entropy loss (forward + backward dLogits)."),
    ("rmsnorm_backward", "kernel_rmsnorm_backward_f32_spirv", "vulkan1.1", "Row-wise RMSNorm backward pass w.r.t. input X."),
    ("flash_attention2", "kernel_flash_attention2_f32_spirv", "vulkan1.1", "Tiled FlashAttention-2 (LDS KV tiling + online softmax, head_dim <= 128)."),
    ("matmul_coopmat_tiled", "kernel_matmul_coopmat_tiled_f16_f32_spirv", "vulkan1.2", "Multi-subgroup LDS-tiled cooperative matrix f16->f32 GEMM (32x32 output tile, 4 subgroups)."),
]


def compile_shader(stem: str, target_env: str) -> tuple[bytes, str, str]:
    comp = os.path.join(SHADERS_DIR, f"{stem}.comp")
    spv = os.path.join(SHADERS_DIR, f"{stem}.spv")
    spv_tmp = spv + ".raw"
    r = subprocess.run(
        ["glslc", f"--target-env={target_env}", "-O", comp, "-o", spv_tmp],
        capture_output=True,
        text=True,
    )
    if r.returncode != 0:
        print(f"glslc failed for {comp}:\n{r.stdout}{r.stderr}", file=sys.stderr)
        sys.exit(1)

    if HAS_SPIRV_OPT:
        ro = subprocess.run(
            ["spirv-opt", "-O", spv_tmp, "-o", spv],
            capture_output=True,
            text=True,
        )
        if ro.returncode != 0:
            # Fall back to unoptimized SPIR-V if optimizer rejects a driver extension.
            shutil.move(spv_tmp, spv)
        else:
            os.remove(spv_tmp)
    else:
        shutil.move(spv_tmp, spv)

    rv = subprocess.run(["spirv-val", "--target-env", target_env, spv], capture_output=True, text=True)
    if rv.returncode != 0:
        print(f"spirv-val failed for {spv}:\n{rv.stdout}{rv.stderr}", file=sys.stderr)
        sys.exit(1)

    comp_bytes = open(comp, "rb").read()
    data = open(spv, "rb").read()
    assert len(data) % 4 == 0
    return data, hashlib.sha256(comp_bytes).hexdigest(), hashlib.sha256(data).hexdigest()


def main() -> None:
    blood_lines = [
        "namespace blood_vk_compute",
        "",
        "// Auto-generated by tools/compile_shaders.py — do not edit by hand.",
        "",
        "priv fn k_push_u64_le(mut b: std.bytes.Bytes, v: u64) {",
        "    b.push_u64_le(v)",
        "}",
        "",
        "priv fn k_push_u32_le(mut b: std.bytes.Bytes, v: u32) {",
        "    b.push_u32_le(v)",
        "}",
        "",
    ]
    c_lines = [
        "/* Auto-generated by tools/compile_shaders.py — do not edit by hand. */",
        "#include <stdint.h>",
        "#include <stddef.h>",
        "#include <string.h>",
        "",
    ]
    manifest_lines = []

    for stem, fn_name, target_env, doc in SHADERS:
        data, comp_sha, spv_sha = compile_shader(stem, target_env)
        opt_tag = "opt" if HAS_SPIRV_OPT else "raw"
        print(f"Compiled {stem}.comp [{target_env}/{opt_tag}] -> {stem}.spv ({len(data)} bytes) [spirv-val OK]")
        manifest_lines.append(f"{comp_sha}  {spv_sha}  {target_env}  {stem}.comp")

        words = struct.unpack(f"<{len(data)//4}I", data)

        # Emit C static array + memcpy accessor.
        c_lines.append(f"static const uint32_t bv_spv_{stem}[] = {{")
        for i in range(0, len(words), 8):
            chunk = ", ".join(f"0x{w:08x}u" for w in words[i : i + 8])
            c_lines.append(f"    {chunk},")
        c_lines.append("};")
        c_lines.append(f"uint64_t bv_kernel_{stem}_size(void) {{ return (uint64_t){len(data)}; }}")
        c_lines.append(
            f"void bv_kernel_{stem}_copy(uint8_t *dst, size_t n) {{"
            f" if (dst != NULL && n >= {len(data)}) memcpy(dst, bv_spv_{stem}, {len(data)}); }}"
        )
        c_lines.append("")

        # Emit compact pure-Blood constructor (works in both VM and native with zero needs).
        blood_lines.append(f"/// {doc}")
        blood_lines.append(f"pub fn {fn_name}() -> std.bytes.Bytes {{")
        blood_lines.append(f"    let b = std.bytes.Bytes.with_capacity({len(data)})")
        qword_count = len(data) // 8
        for qi in range(qword_count):
            qv = struct.unpack_from("<Q", data, qi * 8)[0]
            blood_lines.append(f"    k_push_u64_le(mut b, {qv})")
        if len(data) % 8 == 4:
            dv = struct.unpack_from("<I", data, qword_count * 8)[0]
            blood_lines.append(f"    k_push_u32_le(mut b, {dv})")
        blood_lines.append("    b")
        blood_lines.append("}")
        blood_lines.append("")

    with open(OUT_BLOOD, "w", encoding="utf-8") as f:
        f.write("\n".join(blood_lines))
    with open(OUT_C, "w", encoding="utf-8") as f:
        f.write("\n".join(c_lines))
    with open(OUT_MANIFEST, "w", encoding="utf-8") as f:
        f.write("\n".join(manifest_lines) + "\n")
    print(f"Generated {OUT_BLOOD}, {OUT_C}, and {OUT_MANIFEST} ({len(SHADERS)} kernels)")


if __name__ == "__main__":
    main()
