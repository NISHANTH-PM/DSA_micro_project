#include <stdio.h>
#include <string.h>

#define MAX 50

// Structure for emergency request
struct Request {
    int id;
    char location[30];
    char category[30];
    int priority;
};

// Priority queue and dispatch history
struct Request pq[MAX], history[MAX];

int count = 0, hcount = 0;

// Add emergency request
void addRequest() {
    struct Request r;
    int choice;

    if (count == MAX) {
        printf("Priority Queue is full!\n");
        return;
    }

    printf("Enter Request ID: ");
    scanf("%d", &r.id);

    printf("Enter Location: ");
    scanf(" %29[^\n]", r.location);

    printf("\n1. Medical Emergency\n");
    printf("2. Fire Emergency\n");
    printf("3. Traffic Accident\n");
    printf("4. General Assistance\n");

    printf("Enter Category: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            strcpy(r.category, "Medical");
            r.priority = 1;
            break;

        case 2:
            strcpy(r.category, "Fire");
            r.priority = 2;
            break;

        case 3:
            strcpy(r.category, "Accident");
            r.priority = 3;
            break;

        case 4:
            strcpy(r.category, "General");
            r.priority = 4;
            break;

        default:
            printf("Invalid Category!\n");
            return;
    }

    // Insert according to priority
    int i = count - 1;

    while (i >= 0 && pq[i].priority > r.priority) {
        pq[i + 1] = pq[i];
        i--;
    }

    pq[i + 1] = r;
    count++;

    printf("Request Added Successfully!\n");
}

// Dispatch highest-priority request
void dispatchRequest() {
    if (count == 0) {
        printf("No Pending Requests!\n");
        return;
    }

    struct Request r = pq[0];

    printf("\nDispatched Request:\n");
    printf("ID: %d\n", r.id);
    printf("Location: %s\n", r.location);
    printf("Category: %s\n", r.category);
    printf("Priority: %d\n", r.priority);

    // Store in dispatch history
    history[hcount] = r;
    hcount++;

    // Remove dispatched request
    for (int i = 0; i < count - 1; i++) {
        pq[i] = pq[i + 1];
    }

    count--;
}

// Display pending requests
void displayPending() {
    if (count == 0) {
        printf("No Pending Requests!\n");
        return;
    }

    printf("\nPending Requests:\n");

    for (int i = 0; i < count; i++) {
        printf("\nID: %d", pq[i].id);
        printf("\nLocation: %s", pq[i].location);
        printf("\nCategory: %s", pq[i].category);
        printf("\nPriority: %d\n", pq[i].priority);
    }
}

// Display dispatch history
void displayHistory() {
    if (hcount == 0) {
        printf("No Dispatch History!\n");
        return;
    }

    printf("\nDispatch History:\n");

    for (int i = 0; i < hcount; i++) {
        printf("\nID: %d", history[i].id);
        printf("\nLocation: %s", history[i].location);
        printf("\nCategory: %s", history[i].category);
        printf("\nPriority: %d\n", history[i].priority);
    }
}

// Main function
int main() {
    int choice;

    while (1) {
        printf("\n===== CITY EMERGENCY DISPATCH =====\n");
        printf("1. Add Emergency Request\n");
        printf("2. Dispatch Request\n");
        printf("3. Display Pending Requests\n");
        printf("4. Display Dispatch History\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addRequest();
                break;

            case 2:
                dispatchRequest();
                break;

            case 3:
                displayPending();
                break;

            case 4:
                displayHistory();
                break;

            case 5:
                printf("Exiting Application...\n");
                return 0;

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}