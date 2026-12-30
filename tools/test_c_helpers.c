/* Standalone ASan/UBSan test harness for header-free src/vk_helpers.c */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern uint64_t bv_slice_ptr(const uint8_t *p, size_t n);
extern uint32_t bv_read_u32(const uint8_t *p, size_t n, uint64_t off);
extern uint64_t bv_read_u64(const uint8_t *p, size_t n, uint64_t off);
extern void     bv_write_u32(uint8_t *p, size_t n, uint64_t off, uint32_t v);
extern void     bv_write_u64(uint8_t *p, size_t n, uint64_t off, uint64_t v);
extern uint32_t bv_cstr_eq_at(const uint8_t *buf, size_t buf_n, uint64_t off, const uint8_t *needle, size_t needle_n);
extern uint32_t bv_cstr_len_at(const uint8_t *buf, size_t buf_n, uint64_t off, uint64_t max_scan);
extern void     bv_memcpy_u32_to_u64(uint64_t dst_addr, const uint32_t *src, size_t n);
extern uint64_t bv_mem_props_size(void);
extern uint64_t bv_mem_budget_props_size(void);
extern void     bv_mem_budget_init(uint8_t *p, size_t n, int32_t s_type);
extern uint64_t bv_mem_heap_budget(const uint8_t *p, size_t n, uint32_t idx);
extern uint64_t bv_mem_heap_usage(const uint8_t *p, size_t n, uint32_t idx);
extern void     bv_queue_lock(uint64_t queue);
extern void     bv_queue_unlock(uint64_t queue);
extern void     bv_cmd_set_in_flight(uint64_t cmd, uint32_t in_flight);
extern uint32_t bv_cmd_is_in_flight(uint64_t cmd);
extern void     bv_dev_track_obj(uint64_t dev, int32_t delta);
extern int32_t  bv_dev_live_objects(uint64_t dev);
extern uint64_t bv_alloc_callbacks_ptr(void);

int main(void) {
    uint8_t buf[16];
    memset(buf, 0, sizeof(buf));
    assert(bv_slice_ptr(NULL, 0) == 0);
    assert(bv_slice_ptr(buf, 0) == 0);
    assert(bv_slice_ptr(buf, sizeof(buf)) != 0);

    bv_write_u32(buf, sizeof(buf), 4, 0x12345678u);
    assert(bv_read_u32(buf, sizeof(buf), 4) == 0x12345678u);
    /* OOB writes/reads must safely no-op / return 0 */
    bv_write_u32(buf, sizeof(buf), 14, 0xDEADBEEFu);
    assert(bv_read_u32(buf, sizeof(buf), 14) == 0u);
    bv_write_u64(buf, sizeof(buf), UINT64_MAX, 1ULL);
    assert(bv_read_u64(buf, sizeof(buf), UINT64_MAX) == 0ULL);

    /* Overflow guard check */
    bv_memcpy_u32_to_u64(0x1000, NULL, SIZE_MAX);

    /* C-string helpers */
    const uint8_t str[] = "VK_KHR_test\0pad";
    assert(bv_cstr_eq_at(str, sizeof(str), 0, (const uint8_t *)"VK_KHR_test", 11) == 1);
    assert(bv_cstr_eq_at(str, sizeof(str), 0, (const uint8_t *)"VK_KHR_tes", 10) == 0);
    assert(bv_cstr_len_at(str, sizeof(str), 0, 32) == 11);

    /* Memory budget struct helpers */
    assert(bv_mem_props_size() == 520);
    assert(bv_mem_budget_props_size() == 272);
    uint8_t bbuf[272];
    bv_mem_budget_init(bbuf, sizeof(bbuf), 1000237000);
    assert(bv_mem_heap_budget(bbuf, sizeof(bbuf), 0) == 0);
    assert(bv_mem_heap_usage(bbuf, sizeof(bbuf), 0) == 0);
    assert(bv_mem_heap_budget(bbuf, sizeof(bbuf), 99) == 0);

    /* Queue lock / unlock */
    bv_queue_lock(0xABC0ULL);
    bv_queue_unlock(0xABC0ULL);

    /* In-flight command buffer tracking */
    assert(bv_cmd_is_in_flight(0xDEADULL) == 0);
    bv_cmd_set_in_flight(0xDEADULL, 1);
    assert(bv_cmd_is_in_flight(0xDEADULL) == 1);
    bv_cmd_set_in_flight(0xDEADULL, 0);
    assert(bv_cmd_is_in_flight(0xDEADULL) == 0);

    /* Live object tracking */
    bv_dev_track_obj(0xBEEFULL, 1);
    bv_dev_track_obj(0xBEEFULL, 1);
    assert(bv_dev_live_objects(0xBEEFULL) == 2);
    bv_dev_track_obj(0xBEEFULL, -2);
    assert(bv_dev_live_objects(0xBEEFULL) == 0);

    assert(bv_alloc_callbacks_ptr() != 0);
    printf("test_c_helpers: OK\n");
    return 0;
}
