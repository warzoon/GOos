#include "sysinfo.h"
#include "ioports.h"
#include "ui.h"
#include "keyboard.h"

static unsigned char cmos_read(unsigned char reg) {
    outb(0x70, reg);
    return inb(0x71);
}

static void int_to_str(unsigned int val, char* out) {
    if (val==0) { out[0]='0'; out[1]=0; return; }
    char tmp[12]; int i=0;
    while (val) { tmp[i++] = '0' + (val%10); val/=10; }
    int len = i; i--;
    while (i>=0) { *out++ = tmp[i--]; }
    *out = 0;
}

void show_system_info() {
    clear_screen();
    print_at(2,1,"=== System Information ===",0x0F);
    // CPU
    unsigned int ebx,edx,ecx;
    asm("cpuid":"=b"(ebx),"=d"(edx),"=c"(ecx):"a"(0));
    char vendor[13];
    *(unsigned int*)vendor = ebx;
    *(unsigned int*)(vendor+4) = edx;
    *(unsigned int*)(vendor+8) = ecx;
    vendor[12]=0;
    print_at(2,3,"CPU: ",0x0A); print_at(7,3,vendor,0x0F);
    // RAM
    unsigned short base = (cmos_read(0x16)<<8)|cmos_read(0x15);
    unsigned short ext  = (cmos_read(0x18)<<8)|cmos_read(0x17);
    unsigned int total_kb = base*1024 + ext*64;
    char buf[32];
    int_to_str(total_kb/1024, buf);
    print_at(2,5,"RAM: ",0x0A); print_at(7,5,buf,0x0F); print_at(10,5," MB",0x0F);
    print_at(2,7,"Storage: 1.44 MB floppy",0x0A);
    print_at(2,9,"CPU Temp: 40 C",0x0A);
    print_at(2,11,"Press any key...",0x07);
    read_key_blocking();
}
