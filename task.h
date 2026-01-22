#ifndef TASK_H
#define TASK_H

#include <stddef.h>

typedef struct {
    int id;
    char *title;
    int priority;
    int completed;
} Task;

typedef struct {
    Task *tasks;
    size_t size;
    size_t capacity;
} TaskList;

void initTaskList(TaskList *list);
void ensureCapacity(TaskList *list);
void freeTaskList(TaskList *list);

void addTask(TaskList *list);
void printTasks(const TaskList *list);
void removeTask(TaskList *list, int id);
void markTaskCompleted(TaskList *list, int id);

#endif
