#include "basic.h"
#include "ui.h"
#include "keyboard.h"

static int strcmp(const char* a, const char* b) {
    while (*a && *b) { if (*a!=*b) return 1; a++; b++; }
    return *a - *b;
}
static int strncmp(const char* a, const char* b, int n) {
    for (int i=0; i<n; i++) { if (a[i]!=b[i] || !a[i]) return a[i]-b[i]; }
    return 0;
}

void basic_run() {
    clear_screen();
    print_at(2,2,"BASIC Interpreter - Type 'bye' to exit",0x0F);
    char line[128];
    int i;
    while (1) {
        print_at(2,4,"> ",0x0A);
        i=0;
        while (1) {
            char c = read_key_blocking();
            if (c == '\n') { line[i]=0; break; }
            if (c >= ' ' && i<127) {
                line[i++]=c;
                char tmp[2]={c,0};
                print_at(4+i-1,4,tmp,0x07);
            }
        }
        if (strcmp(line, "bye") == 0) break;
        else if (strncmp(line, "print ",6)==0) {
            print_at(2,6,line+6,0x07);
        } else {
            print_at(2,6,"? Syntax Error",0x0C);
        }
    }
}