#ifndef FAT12_H
#define FAT12_H
#include <stddef.h>
void init_fat12(void* image);
int fat12_open(const char* name);
int fat12_read(int fd, void* buf, unsigned int size);
void fat12_close(int fd);
int fat12_delete(const char* name);
int fat12_list(char* buf, unsigned int max);
#endif