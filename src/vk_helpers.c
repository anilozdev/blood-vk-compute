#include <stdint.h>
#include <stddef.h>
#include <string.h>

uint64_t bv_slice_ptr(const uint8_t *p, size_t n) {
    (void)n;
    return (uint64_t)(uintptr_t)p;
}

uint64_t bv_mut_slice_ptr(uint8_t *p, size_t n) {
    (void)n;
    return (uint64_t)(uintptr_t)p;
}

uint32_t bv_read_u32(const uint8_t *p, size_t n, uint64_t off) {
    (void)n;
    uint32_t v = 0;
    memcpy(&v, p + off, sizeof(v));
    return v;
}

uint64_t bv_read_u64(const uint8_t *p, size_t n, uint64_t off) {
    (void)n;
    uint64_t v = 0;
    memcpy(&v, p + off, sizeof(v));
    return v;
}

void bv_write_u32(uint8_t *p, size_t n, uint64_t off, uint32_t v) {
    (void)n;
    memcpy(p + off, &v, sizeof(v));
}

void bv_write_u64(uint8_t *p, size_t n, uint64_t off, uint64_t v) {
    (void)n;
    memcpy(p + off, &v, sizeof(v));
}

void bv_memcpy(uint8_t *dst, size_t dst_n, const uint8_t *src, size_t src_n) {
    size_t n = dst_n < src_n ? dst_n : src_n;
    memcpy(dst, src, n);
}

void bv_memcpy_from_u64(uint8_t *dst, size_t dst_n, uint64_t src_addr, uint64_t n) {
    (void)dst_n;
    memcpy(dst, (const void *)(uintptr_t)src_addr, (size_t)n);
}

void bv_memcpy_to_u64(uint64_t dst_addr, const uint8_t *src, size_t src_n) {
    memcpy((void *)(uintptr_t)dst_addr, src, src_n);
}

void bv_memcpy_f32_to_u64(uint64_t dst_addr, const float *src, size_t n) {
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(float));
}

void bv_memcpy_f32_from_u64(float *dst, size_t n, uint64_t src_addr) {
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(float));
}

void bv_memcpy_u32_to_u64(uint64_t dst_addr, const uint32_t *src, size_t n) {
    memcpy((void *)(uintptr_t)dst_addr, src, n * sizeof(uint32_t));
}

void bv_memcpy_u32_from_u64(uint32_t *dst, size_t n, uint64_t src_addr) {
    memcpy(dst, (const void *)(uintptr_t)src_addr, n * sizeof(uint32_t));
}
