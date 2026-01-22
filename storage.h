#ifndef STORAGE_H
#define STORAGE_H

#include "task.h"

void saveTasksToFile(const TaskList *list);
void loadTasksFromFile(TaskList *list);

#endif
