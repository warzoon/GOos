#include "editor.h"
#include "ui.h"
#include "keyboard.h"

void editor_run() {
    clear_screen();
    print_at(2,2,"Simple Text Editor (press Enter to exit)",0x0F);
    char buf[80] = {0};
    int i=0;
    while (1) {
        unsigned char c = read_key_blocking();
        if (c == '\n') break;
        else if (c == '\b' && i>0) {
            i--;
            print_at(2+i,4," ",0x07);
        } else if (c >= ' ' && c <= '~' && i<79) {
            buf[i++]=c;
            char tmp[2]={c,0};
            print_at(2+i-1,4,tmp,0x07);
        }
    }
    // save to file? (not implemented)
}