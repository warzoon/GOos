extern "C" void kernel_main();

#include "memory.h"
#include "gdt.h"
#include "idt.h"
#include "pit.h"
#include "keyboard.h"
#include "multitask.h"
#include "tasks.h"
#include "fat12.h"
#include "sound.h"
#include "ui.h"
#include "shell.h"

void shell_task_entry() {
    show_welcome_screen();
    show_menu();
    while (1) __asm__("hlt");
}

extern "C" void kernel_main() {
    init_memory((void*)0x40000);       // العنوان الصحيح للـ ramdisk
    init_gdt();
    init_idt();
    init_keyboard();
    init_fat12(get_ramdisk_start());
    init_sound();

    init_multitasking();               // تنشئ مهمة idle
    create_task("shell", shell_task_entry);

    init_pit(100);                     // تفعيل المؤقت 100 هرتز
    start_multitasking();              // القفز إلى idle وبدء الجدولة
}