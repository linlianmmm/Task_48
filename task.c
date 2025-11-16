#include "task.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_BUF 1024

Task* load_tasks(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return NULL;

    Task *head = NULL, *tail = NULL;
    char line[LINE_BUF];

    while (fgets(line, sizeof(line), f)) {
        char *p = strchr(line, '\n');
        if (p) *p = '\0';

        char *s = strdup(line);
        char *tok = strtok(s, "|");

        int id = atoi(tok);
        tok = strtok(NULL, "|");
        int done = tok ? atoi(tok) : 0;
        tok = strtok(NULL, "|");
        char *title = tok ? strdup(tok) : strdup("");
        tok = strtok(NULL, "|");
        char *desc = tok ? strdup(tok) : strdup("");

        Task *t = malloc(sizeof(Task));
        t->id = id;
        t->done = done;
        t->next = NULL;
        strncpy(t->title, title, sizeof(t->title));
        strncpy(t->desc, desc, sizeof(t->desc));

        if (!head) head = tail = t;
        else { tail->next = t; tail = t; }

        free(title); free(desc); free(s);
    }
    fclose(f);
    return head;
}

int save_tasks(const char *filename, Task *head) {
    FILE *f = fopen(filename, "w");
    if (!f) return -1;

    int cnt = 0;
    for (Task *p = head; p; p = p->next) {
        fprintf(f, "%d|%d|%s|%s\n", p->id, p->done, p->title, p->desc);
        cnt++;
    }
    fclose(f);
    return cnt;
}

Task* add_task(Task **head, const char *title, const char *desc) {
    Task *t = malloc(sizeof(Task));
    t->id = next_task_id(*head);
    t->done = false;
    t->next = NULL;
    strncpy(t->title, title, sizeof(t->title));
    strncpy(t->desc, desc, sizeof(t->desc));

    if (!(*head)) *head = t;
    else {
        Task *p = *head;
        while (p->next) p = p->next;
        p->next = t;
    }
    return t;
}

Task* find_task(Task *head, int id) {
    for (Task *p = head; p; p = p->next)
        if (p->id == id) return p;
    return NULL;
}

int delete_task(Task **head, int id) {
    Task *p = *head, *prev = NULL;
    while (p) {
        if (p->id == id) {
            if (prev) prev->next = p->next;
            else *head = p->next;
            free(p);
            return 1;
        }
        prev = p;
        p = p->next;
    }
    return 0;
}

int mark_task_done(Task *head, int id, int done_flag) {
    Task *t = find_task(head, id);
    if (!t) return 0;
    t->done = done_flag;
    return 1;
}

int edit_task(Task *head, int id, const char *new_title, const char *new_desc) {
    Task *t = find_task(head, id);
    if (!t) return 0;
    if (new_title) strcpy(t->title, new_title);
    if (new_desc) strcpy(t->desc, new_desc);
    return 1;
}

void list_tasks(Task *head) {
    printf("ID | 状态 | 标题\n");
    for (Task *p = head; p; p = p->next) {
        printf("%d | %s | %s\n", p->id, p->done ? "done" : "todo", p->title);
        if (p->desc[0]) printf("     描述: %s\n", p->desc);
    }
}

void free_tasks(Task *head) {
    while (head) {
        Task *n = head->next;
        free(head);
        head = n;
    }
}

int next_task_id(Task *head) {
    int max = 0;
    for (Task *p = head; p; p = p->next)
        if (p->id > max) max = p->id;
    return max + 1;
}
