#include "shell.h"
#include "keyboard.h"
#include "fat12.h"
#include "sysinfo.h"
#include "taskman.h"
#include "sound.h"
#include "acpi.h"
#include "ui.h"

static int strcmp(const char* a, const char* b) {
    while (*a && *b) { if (*a!=*b) return 1; a++; b++; }
    return *a - *b;
}
static int strncmp(const char* a, const char* b, int n) {
    for (int i=0; i<n; i++) {
        if (a[i]!=b[i] || !a[i]) return a[i]-b[i];
    }
    return 0;
}

static void read_line(char* buf, int max) {
    int i=0;
    while (i<max-1) {
        unsigned char c = read_key_blocking();
        if (c == '\n') { buf[i]=0; break; }
        else if (c == '\b' && i>0) {
            i--;
            char tmp[2]={' ','\0'};
            print_at(7+i,18,tmp,0x07); // erase char
        } else if (c >= ' ' && c <= '~') {
            buf[i++] = c;
            char tmp[2]={c,0};
            print_at(7+i-1,18,tmp,0x07);
        }
    }
}

void shell_run() {
    clear_screen();
    print_at(2,2,"Go OS Terminal",0x0F);
    print_at(2,3,"Type 'exit' to return",0x07);
    char cmd[128];
    while (1) {
        print_at(2,18,"GoOS> ",0x0A);
        read_line(cmd, 128);
        if (strcmp(cmd, "exit") == 0) break;
        else if (strcmp(cmd, "ls") == 0) {
            char buf[2048]; fat12_list(buf, 2048);
            print_at(2,19,buf,0x07);
        }
        else if (strncmp(cmd, "cat ",4)==0) {
            int fd = fat12_open(cmd+4);
            if (fd>0) {
                char buf[512]; int n = fat12_read(fd, buf, 512);
                buf[n]=0; print_at(2,19,buf,0x07);
                fat12_close(fd);
            } else print_at(2,19,"File not found",0x0C);
        }
        else if (strncmp(cmd,"rm ",3)==0) {
            fat12_delete(cmd+3); print_at(2,19,"Deleted",0x07);
        }
        else if (strcmp(cmd,"sysinfo")==0) show_system_info();
        else if (strcmp(cmd,"tasklist")==0) task_manager_show();
        else if (strcmp(cmd,"beep")==0) play_melody();
        else if (strcmp(cmd,"shutdown")==0) { acpi_shutdown(); while(1); }
        else { print_at(2,19,"Unknown command",0x0C); }
    }
}