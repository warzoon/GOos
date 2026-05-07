#ifndef MULTITASK_H
#define MULTITASK_H

#define MAX_TASKS 16

typedef struct {
    unsigned int esp;
    unsigned int ebp;
    unsigned int eip;
    unsigned int cr3;
    char name[32];
    int active;
    int state;
} task_t;

void init_multitasking();
int create_task(const char* name, void (*entry)());
void yield();
void schedule(unsigned int saved_esp);
void start_multitasking();
task_t* get_task_list(int* count);

#endif