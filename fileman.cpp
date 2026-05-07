#include "fileman.h"
#include "fat12.h"
#include "keyboard.h"
#include "ui.h"

static int strcmp(const char* a, const char* b) {
    while (*a && *b) { if (*a!=*b) return 1; a++; b++; }
    return *a - *b;
}

void file_manager_run() {
    char listbuf[2048];
    fat12_list(listbuf, 2048);
    // parse list into array of names
    char files[128][13];
    int count = 0;
    int pos = 0;
    while (listbuf[pos] && count < 128) {
        int j=0;
        while (listbuf[pos] != '\n' && listbuf[pos] && j<12) {
            files[count][j++] = listbuf[pos++];
        }
        files[count][j] = '\0';
        if (listbuf[pos]=='\n') pos++;
        count++;
    }
    int sel = 0;
    while (1) {
        clear_screen();
        print_at(2,1,"File Manager - Up/Down: arrows, Enter: view, D: delete, Q: quit",0x0F);
        for (int i=0; i<count; i++) {
            char line[20];
            line[0] = (i==sel) ? '>' : ' ';
            line[1] = ' ';
            for (int k=0; k<12; k++) line[2+k] = files[i][k];
            line[14] = '\0';
            print_at(2, 3+i, line, (i==sel)?0x0F:0x07);
        }
        unsigned char key = read_key_blocking();
        if (key == 'q' || key == 'Q') break;
        else if (key == KEY_UP && sel>0) sel--;
        else if (key == KEY_DOWN && sel<count-1) sel++;
        else if (key == '\n') {
            int fd = fat12_open(files[sel]);
            if (fd>0) {
                char content[512];
                int len = fat12_read(fd, content, 512);
                fat12_close(fd);
                clear_screen();
                print_at(2,2,"File: ",0x0F); print_at(8,2,files[sel],0x0F);
                int x=2,y=4;
                for (int i=0; i<len; i++) {
                    if (content[i]=='\n') { x=2; y++; }
                    else {
                        char ch[2]={content[i],0};
                        print_at(x,y,ch,0x07);
                        x++; if (x>=78) { x=2; y++; }
                    }
                    if (y>=24) break;
                }
                print_at(2,23,"Press any key...",0x0A);
                read_key_blocking();
            }
        }
        else if (key == 'd' || key == 'D') {
            fat12_delete(files[sel]);
            // rebuild list
            fat12_list(listbuf,2048);
            count=0; pos=0;
            while (listbuf[pos] && count<128) {
                int j=0;
                while (listbuf[pos]!='\n' && listbuf[pos] && j<12) files[count][j++]=listbuf[pos++];
                files[count][j]=0;
                if (listbuf[pos]=='\n') pos++;
                count++;
            }
            if (sel >= count) sel = count > 0 ? count-1 : 0;
        }
    }
}