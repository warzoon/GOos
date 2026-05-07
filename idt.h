#ifndef IDT_H
#define IDT_H
void init_idt();
void register_interrupt_handler(int n, void* handler);
#endif