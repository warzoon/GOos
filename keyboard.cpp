#include "keyboard.h"
#include "ioports.h"
#include "idt.h"
extern "C" void isr_stub_1();

static const char scancode_ascii[] = {
    0,0,'1','2','3','4','5','6','7','8','9','0','-','=',0,
    0,'q','w','e','r','t','y','u','i','o','p','[',']',0,
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',0,
    0,'\\','z','x','c','v','b','n','m',',','.','/',0,
    '*',0,' ',0
};
#define BUF_SIZE 128
static unsigned char keybuf[BUF_SIZE];
static volatile int head=0, tail=0;
static int shift=0;

extern "C" void irq1_handler() {
    unsigned char code = inb(0x60);
    if (code == 0x2A || code == 0x36) shift = 1;
    else if (code == 0xAA || code == 0xB6) shift = 0;
    else if (code == 0x48) { // up
        int next = (head+1)%BUF_SIZE;
        if (next != tail) { keybuf[head] = KEY_UP; head = next; }
    }
    else if (code == 0x50) { // down
        int next = (head+1)%BUF_SIZE;
        if (next != tail) { keybuf[head] = KEY_DOWN; head = next; }
    }
    else if (code < 0x80 && code < sizeof(scancode_ascii)) {
        char c = scancode_ascii[code];
        if (c) {
            if (shift && c >= 'a' && c <= 'z') c -= 32;
            int next = (head+1)%BUF_SIZE;
            if (next != tail) { keybuf[head] = c; head = next; }
        }
    }
    outb(0x20, 0x20);
}

void init_keyboard() {
    register_interrupt_handler(33, (void*)isr_stub_1);
}

char kgetchar() {
    while (head == tail) asm("hlt");   // صحيح ولا يسبب أخطاء IntelliSense
    char c = keybuf[tail];
    tail = (tail + 1) % BUF_SIZE;
    return c;
}

unsigned char read_key_blocking() {
    return (unsigned char)kgetchar();
}