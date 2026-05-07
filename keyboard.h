#ifndef KEYBOARD_H
#define KEYBOARD_H
void init_keyboard();
char kgetchar();
unsigned char read_key_blocking();
#define KEY_UP    0x80
#define KEY_DOWN  0x81
#endif