#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "tasks.txt"
#define MAX_TASK 100
#define MAX_LEN 200

typedef struct {
    int id;
    char title[MAX_LEN];
    int completed;
} Task;

void addTask() {
    FILE *fp = fopen(FILE_NAME, "a");
    Task t;

    if (!fp) {
        printf("File error!\n");
        return;
    }

    printf("Enter Task ID: ");
    scanf("%d", &t.id);
    getchar();

    printf("Enter Task Title: ");
    fgets(t.title, MAX_LEN, stdin);
    t.title[strcspn(t.title, "\n")] = 0;

    t.completed = 0;
    fprintf(fp, "%d|%s|%d\n", t.id, t.title, t.completed);
    fclose(fp);

    printf("Task Added Successfully.\n");
}

void viewTasks() {
    FILE *fp = fopen(FILE_NAME, "r");
    Task t;

    if (!fp) {
        printf("No tasks found.\n");
        return;
    }

    printf("\nID\tStatus\tTitle\n");
    printf("-------------------------\n");

    while (fscanf(fp, "%d|%[^|]|%d\n", &t.id, t.title, &t.completed) != EOF) {
        printf("%d\t%s\t%s\n", t.id,
               t.completed ? "Done" : "Pending",
               t.title);
    }

    fclose(fp);
}

void markComplete() {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    Task t;
    int id, found = 0;

    if (!fp || !temp) {
        printf("File error!\n");
        return;
    }

    printf("Enter Task ID to mark complete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%[^|]|%d\n", &t.id, t.title, &t.completed) != EOF) {
        if (t.id == id) {
            t.completed = 1;
            found = 1;
        }
        fprintf(temp, "%d|%s|%d\n", t.id, t.title, t.completed);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        printf("Task Updated.\n");
    else
        printf("Task Not Found.\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n--- TASK MANAGER ---\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Mark Task Complete\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: markComplete(); break;
            case 4: exit(0);
            default: printf("Invalid Choice\n");
        }
    }
    return 0;
}