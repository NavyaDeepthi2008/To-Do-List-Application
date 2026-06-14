#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "todo.txt"
#define TEMPFILE "temp.txt"
#define MAX_TASK_LEN 200

void ensureFileExists() {
    FILE *fp = fopen(FILENAME, "a");  
    if (fp == NULL) {
        printf("Error creating file!\n");
        exit(1);
    }
    fclose(fp);
}

void addTask() {
    FILE *fp;
    char task[MAX_TASK_LEN];

    getchar(); // Clear newline from buffer

    printf("Enter your task: ");
    fgets(task, MAX_TASK_LEN, stdin);

    // Remove trailing newline
    task[strcspn(task, "\n")] = '\0';

    fp = fopen(FILENAME, "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "%s\n", task);
    fclose(fp);

    printf("Task added successfully.\n");
}

void viewTasks() {
    FILE *fp;
    char task[MAX_TASK_LEN];
    int count = 0;

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No tasks found.\n");
        return;
    }

    printf("\n----- Your Tasks -----\n");

    while (fgets(task, MAX_TASK_LEN, fp) != NULL) {
        task[strcspn(task, "\n")] = '\0';
        printf("%d. %s\n", ++count, task);
    }

    if (count == 0) {
        printf("No tasks in the list.\n");
    }

    fclose(fp);
}

void deleteTask() {
    FILE *fp, *temp;
    char task[MAX_TASK_LEN];
    int delNum, current = 0;
    int deleted = 0;

    viewTasks();

    printf("\nEnter task number to delete: ");
    scanf("%d", &delNum);

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    temp = fopen(TEMPFILE, "w");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    while (fgets(task, MAX_TASK_LEN, fp) != NULL) {
        current++;
        if (current == delNum) {
            deleted = 1;
            continue;  // Skip writing this line
        }
        fputs(task, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(FILENAME);
    rename(TEMPFILE, FILENAME);

    if (deleted)
        printf("Task %d deleted successfully.\n", delNum);
    else
        printf("Invalid task number.\n");
}

int main() {
    int choice;

    ensureFileExists(); // Make sure file is ready

    while (1) {
        printf("\n===== TO-DO LIST MENU =====\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Delete Task\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: deleteTask(); break;
            case 4:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
