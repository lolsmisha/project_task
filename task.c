#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "utils.h"

void initTaskList(TaskList *list) {
    list->size = 0;
    list->capacity = INITIAL_CAPACITY;

    list->tasks = malloc(list->capacity * sizeof(Task));
}

void ensureCapacity(TaskList *list) {
    if (list->size < list->capacity) {
        return;
    }

    size_t newCapacity = list->capacity * 2;
    Task *newTasks = realloc(list->tasks, newCapacity * sizeof(Task));

    list->tasks = newTasks;
    list->capacity = newCapacity;
}

void freeTaskList(TaskList *list) {
    for (size_t i = 0; i < list->size; i++) {
        free(list->tasks[i].title);
    }

    free(list->tasks);

    list->tasks = NULL;
    list->size = 0;
    list->capacity = 0;
}


void addTask(TaskList *list) {
    char buffer[256];
    int priority;

    printf("Введите название задачи: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';

    printf("Введите приоритет (%d-%d): ", MIN_PRIORITY, MAX_PRIORITY);
    scanf("%d", &priority);
    getchar();

    if (priority < MIN_PRIORITY || priority > MAX_PRIORITY) {
        printf("Некорректный приоритет\n");
        return;
    }

    ensureCapacity(list);

    Task *task = &list->tasks[list->size];

    task->id = (int)list->size + 1;
    task->priority = priority;
    task->completed = 0;

    task->title = malloc(strlen(buffer) + 1);

    strcpy(task->title, buffer);
    list->size++;
}

void printTasks(const TaskList *list) {
    if (list->size == 0) {
        printf("Список задач пуст\n");
        return;
    }

    for (size_t i = 0; i < list->size; i++) {
        Task *t = &list->tasks[i];
        printf("[%d] %s | Приоритет: %d | %s\n",
               t->id,
               t->title,
               t->priority,
               t->completed ? "Выполнено" : "Не выполнено");
    }
}

void removeTask(TaskList *list, int id) {
    size_t index = list->size;

    for (size_t i = 0; i < list->size; i++) {
        if (list->tasks[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == list->size) {
        printf("Задача не найдена\n");
        return;
    }

    free(list->tasks[index].title);

    for (size_t i = index; i + 1 < list->size; i++) {
        list->tasks[i] = list->tasks[i + 1];
    }

    list->size--;
}

void markTaskCompleted(TaskList *list, int id) {
    for (size_t i = 0; i < list->size; i++) {
        if (list->tasks[i].id == id) {
            list->tasks[i].completed = 1;
            return;
        }
    }

    printf("Задача не найдена\n");
}