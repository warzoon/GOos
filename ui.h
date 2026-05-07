#ifndef UI_H
#define UI_H
void clear_screen();
void print_at(int x, int y, const char* str, char attr=0x0A);
void show_welcome_screen();
void show_menu();
unsigned char read_key_blocking();
#endif