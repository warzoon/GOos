#include "netutils.h"
#include "ui.h"
#include "keyboard.h"

void net_tools() {
    clear_screen();
    print_at(2,2,"Network Tools (simulated)",0x0F);
    print_at(2,4,"Ping 10.0.2.2... ");
    print_at(2,6,"Reply from 10.0.2.2: time=1ms");
    print_at(2,8,"Press any key...");
    read_key_blocking();
}