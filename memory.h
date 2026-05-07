#ifndef MEMORY_H
#define MEMORY_H
#include <stddef.h>
void init_memory(void* ramdisk_addr);
void* kmalloc(size_t size);
void kfree(void* ptr);
void* get_ramdisk_start();
size_t get_total_memory();
#endif