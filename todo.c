#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Task {
    int id;
    char title[100];
    char priority[10];
    int completed;
};

struct Task tasks[MAX];
int count = 0;

// Load tasks from file
void loadTasks() {
    FILE *file = fopen("tasks.txt", "r");
    if (file == NULL) return;

    while (fscanf(file, "%d,%[^,],%[^,],%d\n",
                  &tasks[count].id,
                  tasks[count].title,
                  tasks[count].priority,
                  &tasks[count].completed) != EOF) {
        count++;
    }

    fclose(file);
}

// Save tasks to file
void saveTasks() {
    FILE *file = fopen("tasks.txt", "w");

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%s,%d\n",
                tasks[i].id,
                tasks[i].title,
                tasks[i].priority,
                tasks[i].completed);
    }

    fclose(file);
}

// Add task
void addTask() {
    printf("Enter task title: ");
    getchar();
    fgets(tasks[count].title, 100, stdin);

    tasks[count].title[strcspn(tasks[count].title, "\n")] = 0;

    printf("Enter priority (High/Medium/Low): ");
    scanf("%s", tasks[count].priority);

    tasks[count].id = count + 1;
    tasks[count].completed = 0;

    count++;
    saveTasks();

    printf("Task added successfully!\n");
}

// View tasks
void viewTasks() {
    printf("\n--- Task List ---\n");

    for (int i = 0; i < count; i++) {
        printf("%d. %s [%s] [%s]\n",
               tasks[i].id,
               tasks[i].title,
               tasks[i].priority,
               tasks[i].completed ? "Done" : "Pending");
    }
}

// Mark complete
void completeTask() {
    int id;
    printf("Enter task ID to mark complete: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (tasks[i].id == id) {
            tasks[i].completed = 1;
            saveTasks();
            printf("Task marked as complete!\n");
            return;
        }
    }

    printf("Task not found!\n");
}

// Delete task
void deleteTask() {
    int id;
    printf("Enter task ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (tasks[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                tasks[j] = tasks[j + 1];
            }
            count--;
            saveTasks();
            printf("Task deleted!\n");
            return;
        }
    }

    printf("Task not found!\n");
}

// Main menu
int main() {
    int choice;

    loadTasks();

    while (1) {
        printf("\n--- To-Do List ---\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Mark Complete\n");
        printf("4. Delete Task\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: completeTask(); break;
            case 4: deleteTask(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}
