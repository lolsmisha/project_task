#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"
#include "utils.h"

void saveTasksToFile(const TaskList *list) {
    FILE *file = fopen(DATA_FILE, "w");
    if (!file) {
        printf("Не удалось открыть файл для записи\n");
        return;
    }

    for (size_t i = 0; i < list->size; i++) {
        Task *t = &list->tasks[i];
        fprintf(file, "%d|%d|%d|%s\n",
                t->id,
                t->priority,
                t->completed,
                t->title);
    }

    fclose(file);
}

void loadTasksFromFile(TaskList *list) {
    FILE *file = fopen(DATA_FILE, "r");
    if (!file) {
        return;
    }

    char line[512];
    while (fgets(line, sizeof(line), file)) {
        ensureCapacity(list);

        Task *task = &list->tasks[list->size];

        char *token = strtok(line, "|");
        task->id = atoi(token);

        token = strtok(NULL, "|");
        task->priority = atoi(token);

        token = strtok(NULL, "|");
        task->completed = atoi(token);

        token = strtok(NULL, "\n");
        task->title = malloc(strlen(token) + 1);
        strcpy(task->title, token);

        list->size++;
    }

    fclose(file);
}
