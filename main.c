#include <stdio.h>
#include "task.h"
#include "storage.h"

void showMenu() {
    printf("\nМеню:\n");
    printf("1. Добавить задачу\n");
    printf("2. Удалить задачу\n");
    printf("3. Отметить выполненной\n");
    printf("4. Показать задачи\n");
    printf("5. Сохранить в файл\n");
    printf("6. Загрузить из файла\n");
    printf("0. Выход\n");
    printf("Выбор: ");
}

int main() {
    TaskList list;
    int choice;
    int id;

    initTaskList(&list);
    loadTasksFromFile(&list);

    while (1) {
        showMenu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addTask(&list);
                break;
            case 2:
                printf("Введите ID задачи: ");
                scanf("%d", &id);
                getchar();
                removeTask(&list, id);
                break;
            case 3:
                printf("Введите ID задачи: ");
                scanf("%d", &id);
                getchar();
                markTaskCompleted(&list, id);
                break;
            case 4:
                printTasks(&list);
                break;
            case 5:
                saveTasksToFile(&list);
                break;
            case 6:
                freeTaskList(&list);
                initTaskList(&list);
                loadTasksFromFile(&list);
                break;
            case 0:
                saveTasksToFile(&list);
                freeTaskList(&list);
                return 0;
            default:
                printf("Неверный выбор\n");
        }
    }
}
