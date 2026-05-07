#include "gdt.h"
#include <stdint.h>

#pragma pack(push, 1)
struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_mid;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
};

struct gdt_ptr {
    uint16_t limit;
    uint32_t base;
};
#pragma pack(pop)

extern "C" void load_gdt(uint32_t ptr_addr);
extern "C" void reload_segments();

static gdt_entry gdt[3];

void init_gdt() {
    gdt[1] = {0xFFFF, 0, 0, 0x9A, 0xCF, 0};  // مقطع الكود
    gdt[2] = {0xFFFF, 0, 0, 0x92, 0xCF, 0};  // مقطع البيانات
    gdt_ptr ptr = {sizeof(gdt)-1, (uint32_t)&gdt};
    load_gdt((uint32_t)&ptr);
    reload_segments();
}