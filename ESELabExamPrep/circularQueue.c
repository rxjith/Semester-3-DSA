#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int queue[MAX], qFront = -1, qRear = -1;

int isQueueEmpty(void);
int isQueueFull(void);

void enqueue(void);
void dequeue(void);
void displayQueue(void);

int main(void) {
    int choice;

    printf("Circular Queue Program:\n");

    while (1) {
        printf("---------------------------------\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display circular queue\n");
        printf("4. Exit\n");
        printf("---------------------------------\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        printf("---------------------------------\n");

        switch (choice) {
            case 1:
                enqueue();
                break;
            case 2:
                dequeue();
                break;
            case 3:
                displayQueue();
                break;
            case 4:
                printf("Program completed!\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid choice, please try again!\n");
        }
    }
}

int isQueueEmpty(void) {
    return (qFront == -1);
}

int isQueueFull(void) {
    return qFront == (qRear + 1) % MAX;
}

void enqueue(void) {
    if (isQueueFull()) {
        printf("Circular queue overflow!\n");
        return;
    }

    int item;
    printf("Enter element to enqueue: ");
    scanf("%d", &item);

    if (isQueueEmpty()) {
        qFront = qRear = 0;
    } else {
        qRear = (qRear + 1) % MAX;
    }

    queue[qRear] = item;

    printf("%d was enqueued successfully!\n", item);
    return;
}

void dequeue(void) {
    if (isQueueEmpty()) {
        printf("Circular queue underflow\n");
        return;
    }

    int item = queue[qFront];

    if (qFront == qRear) {
        qFront = qRear = -1;
    } else {
        qFront = (qFront + 1) % MAX;
    }

    printf("%d was dequeued successfully!\n", item);
    return;
}

void displayQueue(void) {
    if (isQueueEmpty()) {
        printf("Circular queue underflow!\n");
        return;
    }


    int i = qFront;
    printf("Circular queue elements: ");
    do {
        printf("%d ", queue[i]);
        i = (i + 1) % MAX;
    } while (i != (qRear + 1) % MAX);
    printf("\n");
    return;
}
