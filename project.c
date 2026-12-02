#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Task {
    char name[50];
    int priority; // 1 = Highest Priority, 2 = Medium, 3 = Low
    struct Task* next;
};

struct Task* head = NULL;

// Function to add a task in priority order
void addTask(char name[], int priority) {
    struct Task* newTask = (struct Task*)malloc(sizeof(struct Task));
    strcpy(newTask->name, name);
    newTask->priority = priority;
    newTask->next = NULL;

    // If queue is empty or new task has higher priority (smaller number)
    if (head == NULL || priority < head->priority) {
        newTask->next = head;
        head = newTask;
    } else {
        struct Task* temp = head;
        while (temp->next != NULL && temp->next->priority <= priority) {
            temp = temp->next;
        }
        newTask->next = temp->next;
        temp->next = newTask;
    }
    printf("\n[SUCCESS] Task '%s' added with Priority %d.\n", name, priority);
}

// Function to execute (remove) the highest priority task
void executeTask() {
    if (head == NULL) {
        printf("\n[EMPTY] No tasks pending to execute!\n");
        return;
    }
    struct Task* temp = head;
    printf("\n[EXECUTING] Task: '%s' (Priority: %d)\n", temp->name, temp->priority);
    head = head->next;
    free(temp);
}

// Function to display all tasks in priority order
void displayTasks() {
    if (head == NULL) {
        printf("\n[EMPTY] Task list is empty.\n");
        return;
    }
    struct Task* temp = head;
    printf("\n--- Pending Tasks (High to Low Priority) ---\n");
    int count = 1;
    while (temp != NULL) {
        printf("%d. [Priority %d] %s\n", count++, temp->priority, temp->name);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice, priority;
    char name[50];

    while (1) {
        printf("\n=== TASK & PRIORITY MANAGER (Priority Queue) ===\n");
        printf("1. Add New Task\n");
        printf("2. Execute Highest Priority Task\n");
        printf("3. View All Pending Tasks\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from input buffer

        switch (choice) {
            case 1:
                printf("Enter Task Name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove trailing newline
                printf("Enter Priority (1 = High, 2 = Medium, 3 = Low): ");
                scanf("%d", &priority);
                addTask(name, priority);
                break;
            case 2:
                executeTask();
                break;
            case 3:
                displayTasks();
                break;
            case 4:
                printf("\nExiting Task Manager. Goodbye!\n");
                return 0;
            default:
                printf("\n[ERROR] Invalid choice! Please try again.\n");
        }
    }
    return 0;
}