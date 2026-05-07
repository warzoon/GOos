#include "memory.h"
#define PAGE_SIZE 4096
static unsigned char* bitmap = (unsigned char*)0x300000;
static unsigned int total_pages = 0;
static unsigned int ramdisk_addr = 0;

void init_memory(void* ramdisk) {
    ramdisk_addr = (unsigned int)ramdisk;
    total_pages = (128 * 1024 * 1024) / PAGE_SIZE;  // 128 MB
    for (unsigned int i = 0; i < total_pages / 8; i++) bitmap[i] = 0;
    for (unsigned int i = 0; i < 256; i++) bitmap[i / 8] |= (1 << (i % 8)); // أول 1MB
}

void* kmalloc(size_t size) {
    unsigned int needed = (size + PAGE_SIZE - 1) / PAGE_SIZE;
    for (unsigned int start = 0; start < total_pages; start++) {
        int found = 1;
        for (unsigned int p = 0; p < needed; p++) {
            unsigned int idx = start + p;
            if (idx >= total_pages || (bitmap[idx / 8] & (1 << (idx % 8)))) {
                found = 0; break;
            }
        }
        if (found) {
            for (unsigned int p = 0; p < needed; p++) {
                unsigned int idx = start + p;
                bitmap[idx / 8] |= (1 << (idx % 8));
            }
            return (void*)(0x400000 + start * PAGE_SIZE);
        }
    }
    return 0;
}

void kfree(void*) {}
void* get_ramdisk_start() { return (void*)ramdisk_addr; }
size_t get_total_memory() { return total_pages * PAGE_SIZE; }