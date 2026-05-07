#include "multitask.h"
#include "memory.h"

static task_t tasks[MAX_TASKS];
static int num_tasks = 0;
static int current_task = 0;

static void idle_task() {
    while (1) __asm__("hlt");
}

void init_multitasking() {
    create_task("idle", idle_task);
    current_task = 0;
}

int create_task(const char* name, void (*entry)()) {
    if (num_tasks >= MAX_TASKS) return -1;
    task_t* t = &tasks[num_tasks];
    t->active = 1;
    t->state = 0;
    for (int i = 0; i < 31 && name[i]; i++) t->name[i] = name[i];
    t->name[31] = '\0';

    char* stack = (char*)kmalloc(4096) + 4096;
    unsigned int* stk = (unsigned int*)stack;

    *--stk = 0x202;               // EFLAGS (IF=1)
    *--stk = 0x08;                // CS
    *--stk = (unsigned int)entry; // EIP
    *--stk = 0; // EDI
    *--stk = 0; // ESI
    *--stk = 0; // EBP
    *--stk = 0; // ESP (يتجاهله popad)
    *--stk = 0; // EBX
    *--stk = 0; // EDX
    *--stk = 0; // ECX
    *--stk = 0; // EAX

    t->esp = (unsigned int)stk;
    t->ebp = 0;
    t->eip = (unsigned int)entry;
    t->cr3 = 0;

    num_tasks++;
    return num_tasks - 1;
}

task_t* get_task_list(int* count) {
    *count = num_tasks;
    return tasks;
}

void schedule(unsigned int saved_esp) {
    if (num_tasks == 0) return;
    task_t* old = &tasks[current_task];
    if (old->active) {
        old->esp = saved_esp;
    }

    int next = current_task;
    do {
        next = (next + 1) % num_tasks;
    } while (!tasks[next].active && next != current_task);
    current_task = next;

    task_t* new_task = &tasks[current_task];
    asm volatile("mov %0, %%esp" : : "r"(new_task->esp));
}

void start_multitasking() {
    task_t* first = &tasks[0]; // مهمة idle
    asm volatile("mov %0, %%esp; popad; iretd" : : "r"(first->esp));
}

void yield() {
    asm volatile("int $0x20");
}