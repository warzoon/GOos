#include "tasks.h"
#include "multitask.h"

static void clock_func() {
    int tick = 0;
    while(1) {
        char* v = (char*)0xB8000;
        v[158] = '0' + (tick % 10);
        v[159] = 0x0A;
        tick++;
        for(volatile int i=0; i<500000; i++);
    }
}
static void counter_func() {
    int cnt = 0;
    while(1) {
        char* v = (char*)0xB8000;
        v[160] = '0' + (cnt % 10);
        v[161] = 0x0C;
        cnt++;
        for(volatile int i=0; i<400000; i++);
    }
}

void create_clock_task() { create_task("clock", clock_func); }
void create_counter_task() { create_task("counter", counter_func); }