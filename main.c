#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "task.h"

#define DATA_FILE "tasks.txt"

void show_help() {
    puts("Task_48 命令列表：");
    puts("  list            列出任务");
    puts("  add             添加任务");
    puts("  del <id>        删除任务");
    puts("  done <id>       标记完成");
    puts("  undone <id>     标记未完成");
    puts("  edit <id>       编辑任务");
    puts("  save            保存到 tasks.txt");
    puts("  help            帮助");
    puts("  exit            退出程序");
}

int main() {
    Task *head = load_tasks(DATA_FILE);
    printf("Task_48 项目启动。\n");

    char cmd[64];
    show_help();

    while (1) {
        printf("\n> ");
        if (!fgets(cmd, sizeof(cmd), stdin)) break;

        char *p = strtok(cmd, " \t\r\n");
        if (!p) continue;

        if (!strcmp(p, "list")) list_tasks(head);

        else if (!strcmp(p, "add")) {
            char title[256], desc[512];
            printf("标题: "); fgets(title, 256, stdin);
            printf("描述: "); fgets(desc, 512, stdin);
            title[strcspn(title,"\n")] = '\0';
            desc[strcspn(desc,"\n")] = '\0';
            add_task(&head, title, desc);
        }

        else if (!strcmp(p, "del")) {
            int id = atoi(strtok(NULL, " \t\r\n"));
            delete_task(&head, id);
        }

        else if (!strcmp(p, "done")) {
            int id = atoi(strtok(NULL, " \t\r\n"));
            mark_task_done(head, id, 1);
        }

        else if (!strcmp(p, "undone")) {
            int id = atoi(strtok(NULL, " \t\r\n"));
            mark_task_done(head, id, 0);
        }

        else if (!strcmp(p, "edit")) {
            int id = atoi(strtok(NULL, " \t\r\n"));
            char title[256], desc[512];
            printf("新标题: "); fgets(title, 256, stdin);
            printf("新描述: "); fgets(desc, 512, stdin);
            title[strcspn(title,"\n")] = '\0';
            desc[strcspn(desc,"\n")] = '\0';
            edit_task(head, id, title, desc);
        }

        else if (!strcmp(p, "save")) {
            save_tasks(DATA_FILE, head);
        }

        else if (!strcmp(p, "exit")) break;

        else show_help();
    }

    save_tasks(DATA_FILE, head);
    free_tasks(head);
    return 0;
}
