#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int queue[MAX];
int qFront = -1, qRear = -1;

int deque[MAX];
int dFront = -1, dRear = -1;

int isQueueEmpty(void) {
    return (qRear == -1 || qFront > qRear);
}

int isQueueFull(void) {
    return (qRear == MAX - 1);
}

void enqueue(int val) {
    if (isQueueFull()) {
        printf("Queue full!\n");
        return;
    }

    if (isQueueEmpty()) {
        qFront = 0;
    }

    queue[++qRear] = val;
    printf("%d successfully enqueued!\n", val);
}

int dequeue(void){
    if (isQueueEmpty()) {
        printf("Queue empty!\n");
        return -1;
    }
    int val = queue[qFront++];

    if (qFront > qRear) qFront = qRear = -1;
    return val;
}

void displayQueue(void) {
    if (isQueueEmpty()) {
        printf("Queue empty, nothing to see here!\n");
        return;
    }

    int i = qFront;

    printf("Queue Contents: ");
    while(i <= qRear) {
        printf("%d ", queue[i++]);
    } printf("\n");
}

int isDequeEmpty(void) {
    return dFront == -1;
}

int isDequeFull(void) {
    return (dFront == 0 && dRear == MAX -1) || dFront == dRear - 1;
}

void insertFront(int val) {
    if (isDequeFull()) {
        printf("Queue full!\n");
        return;
    }

    if (isDequeEmpty()) dFront = 0;
    else if (dFront == 0) dFront = MAX - 1;

    deque[--dFront] = val;
    printf("%d was inserted at the front!\n", val);
}

void insertRear(int val) {
    if (isDequeFull()) {
        printf("Queue full!\n");
        return;
    }

    if (isDequeEmpty()) dFront = 0;
    deque[++dRear] = val;
    printf("%d was inserted at the rear!\n", val);
}

int deleteFront(void) {
    if (isDequeEmpty()) {
        printf("Deque empty!\n");
        return -1;
    }
    int val = deque[dFront++];
    if (dFront > dRear) dFront = dRear = -1;
    return val;
}

int deleteRear(void) {
    if (isDequeEmpty()) {
        printf("Deque empty!\n");
        return -1;
    }
    int val = deque[dRear--];
    if (dFront > dRear) dFront = dRear - 1;
    return val;
}

void displayDeque(void) {
    if (isDequeEmpty()) {
        printf("Deque empty, nothing to see here!\n");
        return;
    }

    printf("Deque Contents: ");
    for (int i = dFront; i <= dRear; i++) printf("%d ", deque[i]);
    printf("\n");
}

int main(void) {
    int mainChoice, subChoice, val, item;

    printf("Queue and Deque Implementation using Arrays:\n");

    while (1) {
        printf("--------------------------------------------\n");
        printf("1. Queue Operations\n");
        printf("2. Deque Operations\n");
        printf("3. Exit\n");
        printf("--------------------------------------------\n");
        printf("Enter your main choice (1-3): ");
        scanf("%d", &mainChoice);
        printf("--------------------------------------------\n");
        switch (mainChoice) {
            case 1: {
                do {
                    printf("Queue Menu:\n");
                    printf("--------------------------------------------\n");
                    printf("1. Enqueue\n");
                    printf("2. Deque\n");
                    printf("3. Display Queue\n");
                    printf("4. Back to main menu\n");
                    printf("--------------------------------------------\n");
                    printf("Enter your choice (1-4): ");
                    scanf("%d", &subChoice);
                    printf("--------------------------------------------\n");

                    if (subChoice == 1) {
                        printf("Enter value to enqueue: ");
                        scanf("%d", &val);
                        enqueue(val);
                    } else if (subChoice == 2) {
                        item = dequeue();
                        printf("%d dequeued!\n", item);
                    } else if (subChoice == 3) {
                        displayQueue();
                    } else if (subChoice == 4) break;
                    else {
                        printf("Invalid choice, please choose between 1-4!\n");
                    }
                } while (subChoice != 4);
                break;
            }
            case 2: {
                do {
                    printf("Deque Menu:\n");
                    printf("--------------------------------------------\n");
                    printf("1. Insert at front\n");
                    printf("2. Insert at rear (standard enqueue)\n");
                    printf("3. Delete from front (standard dequeue)\n");
                    printf("4. Delete from rear\n");
                    printf("5. Display Deque\n");
                    printf("6. Back to main menu\n");
                    printf("--------------------------------------------\n");
                    printf("Enter your choice (1-6): ");
                    scanf("%d", &subChoice);
                    printf("--------------------------------------------\n");

                    if (subChoice == 1) {
                        insertFront(val);
                    } else if (subChoice == 2) {
                        insertRear(val);
                    } else if (subChoice == 3) {
                        item = deleteFront();
                        printf("%d was deleted from the front successfully!\n", item);
                    } else if (subChoice == 4) {
                        item = deleteRear();
                        printf("%d was deleted from the rear successfully!\n", item);
                    } else if (subChoice == 5) {
                        displayDeque();
                    } else if (subChoice == 6) {
                        break;
                    } else printf("Invalid choice, please choose between 1-6\n");
                } while (subChoice != 6);
            }

            case 3:
                printf("Exiting program!\n");
                printf("--------------------------------------------\n");
                exit(0);

            default:
                printf("Invalid choice, please choose between 1-3!\n");
        }

    }
}
