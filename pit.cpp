#include "pit.h"
#include "ioports.h"
#include "idt.h"
#include "multitask.h"

extern "C" void isr_stub_0();

extern "C" void irq0_handler(unsigned int esp) {
    outb(0x20, 0x20);       // إرسال EOI
    schedule(esp);          // استدعاء الجدولة مع المكدس الصحيح
}

void init_pit(unsigned int freq) {
    register_interrupt_handler(32, (void*)isr_stub_0);
    unsigned int div = 1193180 / freq;
    outb(0x43, 0x36);
    outb(0x40, div & 0xFF);
    outb(0x40, div >> 8);
}