#ifndef TASK_H
#define TASK_H

#include <stdbool.h>

typedef struct Task {
    int id;
    char title[256];
    char desc[512];
    bool done;
    struct Task *next;
} Task;

Task* load_tasks(const char *filename);
int save_tasks(const char *filename, Task *head);

Task* add_task(Task **head, const char *title, const char *desc);
Task* find_task(Task *head, int id);
int delete_task(Task **head, int id);
int mark_task_done(Task *head, int id, int done_flag);
int edit_task(Task *head, int id, const char *new_title, const char *new_desc);
void list_tasks(Task *head);
void free_tasks(Task *head);
int next_task_id(Task *head);

#endif
