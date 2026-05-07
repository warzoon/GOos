#include "sound.h"
#include "ioports.h"

void init_sound() {}

static void sound_beep(unsigned int freq) {
    unsigned int div = 1193180 / freq;
    outb(0x43, 0xB6);
    outb(0x42, div & 0xFF);
    outb(0x42, div >> 8);
    outb(0x61, inb(0x61) | 3);
}
static void sound_off() { outb(0x61, inb(0x61) & 0xFC); }

void play_melody() {
    unsigned int notes[] = {262, 294, 330, 349, 392, 440, 494, 523};
    for (int i=0; i<8; i++) {
        sound_beep(notes[i]);
        for(volatile int j=0; j<1000000; j++);
    }
    sound_off();
}