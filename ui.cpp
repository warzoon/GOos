#include "ui.h"
#include "keyboard.h"
// ... باقي التضمينات

void show_welcome_screen() {
    clear_screen();

    // عنوان ASCII art بلون سماوي
    const char* logo[] = {
        "   ____       ___  ____   _____ ",
        "  / ___| ___ / _ \\/ ___| / ____|",
        " | |  _ / _ \\ | | \\___ \\| (___  ",
        " | |_| | (_) | |_| |___) |\\___ \\ ",
        "  \\____|\\___/ \\___/|____/ _____) ",
        "        Advanced v2.0            "
    };
    for (int i = 0; i < 6; i++) {
        print_at(10, 5+i, logo[i], 0x0B);
    }

    // شريط تحميل
    print_at(10, 14, "Loading system...", 0x07);
    print_at(10, 16, "[                    ]", 0x07);
    for (int i = 0; i < 20; i++) {
        // رسم مربع ممتلئ متحرك
        print_at(11 + i, 16, "\xDB", 0x0A);
        for (volatile int j = 0; j < 2000000; j++);  // تأخير بسيط
    }
    print_at(10, 18, "Press any key to continue...", 0x0F);
    read_key_blocking();
}