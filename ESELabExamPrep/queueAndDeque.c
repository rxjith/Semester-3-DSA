#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int queue[MAX], qFront = -1, qRear = -1;

int isQueueEmpty(void);
int isQueueFull(void);

void enqueue(void);
void dequeue(void);
void displayQueue(void);

int deque[MAX], dFront = -1, dRear = -1;

int isDequeEmpty(void);
int isDequeFull(void);

void insertFront(void);
void insertRear(void);
void deleteFront(void);
void deleteRear(void);
void displayDeque(void);

int main(void) {
    int mainChoice, subChoice;

    printf("Queue and Deque Program\n");

    while (1) {
        printf("------------------------------\n");
        printf("1. Queue operations\n");
        printf("2. Deque operations\n");
        printf("3. Exit\n");
        printf("------------------------------\n");
        printf("Enter your choice (1/2/3): ");
        scanf("%d", &mainChoice);
        printf("------------------------------\n");

        switch (mainChoice) {
            case 1:
                printf("Queue operations\n");
                while (1) {
                    printf("------------------------------\n");
                    printf("1. Enqueue\n");
                    printf("2. Dequeue\n");
                    printf("3. Display queue\n");
                    printf("4. Return to main menu\n");
                    printf("------------------------------\n");
                    printf("Enter your choice (1-4): ");
                    scanf("%d", &subChoice);
                    printf("------------------------------\n");

                    if (subChoice == 1) enqueue();
                    else if (subChoice == 2) dequeue();
                    else if (subChoice == 3) displayQueue();
                    else if (subChoice == 4) {
                        printf("Returning to main menu...\n");
                        break;
                    } else {
                        printf("Invalid choice, please try again!\n");
                    }
                }
                break;
            case 2:
                printf("Deque Operations\n");
                while (1) {
                    printf("------------------------------\n");
                    printf("1. Insert at front\n");
                    printf("2. Insert at rear\n");
                    printf("3. Delete from front\n");
                    printf("4. Delete from rear\n");
                    printf("5. Display deque\n");
                    printf("6. Return to main menu\n");
                    printf("------------------------------\n");
                    printf("Enter your choice (1-6): ");
                    scanf("%d", &subChoice);
                    printf("------------------------------\n");

                    if (subChoice == 1) insertFront();
                    else if (subChoice == 2) insertRear();
                    else if (subChoice == 3) deleteFront();
                    else if (subChoice == 4) deleteRear();
                    else if (subChoice == 5) displayDeque();
                    else if (subChoice == 6) {
                        printf("Returning to main menu...\n");
                        break;
                    } else {
                        printf("Invalid choice, please try again!\n");
                    }
                }
                break;
            case 3:
                printf("Program complete!\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid choice, please try again!\n");
        }
    }
}

int isQueueEmpty(void) {
    return qRear == -1 || qFront > qRear;
}

int isQueueFull(void) {
    return qRear == MAX - 1;
}

void enqueue(void) {
    if (isQueueFull()) {
        printf("Queue overflow!\n");
        return;
    }
    if (isQueueEmpty()) {
        qFront++;
    }

    int val;
    printf("Enter value to enqueue: ");
    scanf("%d", &val);
    queue[++qRear] = val;

    printf("%d was enqueued successfully!\n", val);
    return;
}

void dequeue(void) {
    if (isQueueEmpty()) {
        printf("Queue underflow!\n");
        return;
    }

    int item = queue[qFront++];

    printf("Dequeued element: %d\n", item);

    if (qFront > qRear) qFront = qRear = -1;
}

void displayQueue(void) {
    if (isQueueEmpty()) {
        printf("Queue underflow!\n");
        return;
    }

    printf("Queue elements: ");
    for (int i = qFront; i <= qRear; i++) {
        printf("%d ", queue[i]);
    } printf("\n");
}

int isDequeEmpty(void) {
    return dFront == -1;
}

int isDequeFull(void) {
    return dFront == 0 && dRear == MAX - 1;
}

void insertFront(void) {
    if (dFront == 0) {
        printf("Insertion at front is not possible!\n");
        return;
    }

    int val;
    printf("Enter element to insert at the front: ");
    scanf("%d", &val);

    if (isDequeEmpty()) {
        dFront = dRear = 0;
    } else {
        dFront--;
    }

    deque[dFront] = val;
}

void insertRear(void) {
    if (dRear == MAX - 1) {
        printf("Insertion at rear is not possible!\n");
        return;
    }

    int val;
    printf("Enter element to insert at the rear: ");
    scanf("%d", &val);

    if (isDequeEmpty()) {
        dFront = dRear = 0;
    } else {
        dRear++;
    }

    deque[dRear] = val;
}

void deleteFront(void) {
    if (isDequeEmpty()) {
        printf("Deque underflow!\n");
        return;
    }

    int val = deque[dFront];

    if (dFront == dRear) dFront = dRear = -1;
    else dFront++;

    printf("%d deleted from the front of deque successfully!\n", val);
}

void deleteRear(void) {
    if (isDequeEmpty()) {
        printf("Deque underflow!\n");
        return;
    }

    int val = deque[dRear];

    if (dFront == dRear) dFront = dRear = -1;
    else dRear--;

    printf("%d deleted from the rear of deque successfully!\n", val);
}

void displayDeque(void) {
    if (isDequeEmpty()) {
        printf("Deque underflow!\n");
        return;
    }

    printf("Deque elements: ");
    for (int i = dFront; i <= dRear; i++) {
        printf("%d ", deque[i]);
    } printf("\n");
}
