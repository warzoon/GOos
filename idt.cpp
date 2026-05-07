#include "idt.h"
#include <stdint.h>

#pragma pack(push, 1)
struct idt_entry {
    uint16_t base_low;
    uint16_t selector;
    uint8_t  zero;
    uint8_t  flags;
    uint16_t base_high;
};

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
};
#pragma pack(pop)

extern "C" void load_idt(uint32_t ptr_addr);

static idt_entry idt[256];

void idt_set_gate(int num, void* handler, uint16_t sel, uint8_t flags) {
    uint32_t addr = (uint32_t)handler;
    idt[num].base_low = addr & 0xFFFF;
    idt[num].selector = sel;
    idt[num].zero = 0;
    idt[num].flags = flags;
    idt[num].base_high = addr >> 16;
}

void init_idt() {
    idt_ptr ptr;
    ptr.limit = sizeof(idt) - 1;
    ptr.base = (uint32_t)&idt;
    load_idt((uint32_t)&ptr);
}

void register_interrupt_handler(int n, void* handler) {
    idt_set_gate(n, handler, 0x08, 0x8E);
}