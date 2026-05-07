#include "taskman.h"
#include "multitask.h"
#include "ui.h"
#include "keyboard.h"

void task_manager_show() {
    clear_screen();
    print_at(2,1,"Task Manager",0x0F);
    int count;
    task_t* tasks = get_task_list(&count);
    for (int i=0; i<count; i++) {
        if (tasks[i].active)
            print_at(2, 3+i, tasks[i].name, 0x07);
    }
    print_at(2, 20, "Press any key...");
    read_key_blocking();
}