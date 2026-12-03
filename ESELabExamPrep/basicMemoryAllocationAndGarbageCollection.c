#include <stdio.h>
#include <stdlib.h>

typedef struct Block {
    int id;
    int size;
    int isReachable;
    struct Block *prev;
    struct Block *next;
} Block;

Block *head = NULL;
Block *tail = NULL;

void allocateMemory(int id, int size) {
    Block *newBlock = malloc(sizeof(Block));

    if (newBlock == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newBlock->id = id;
    newBlock->size = size;
    newBlock->isReachable = 1;
    newBlock->prev = tail;
    newBlock->next = NULL;

    if (head == NULL) {
        head = newBlock;
    } else tail->next = newBlock;

    tail = newBlock;
    printf("Memory block %d was allocated successfully!\n", id);
}

void setReachability(int id, int status) {
    Block *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            temp->isReachable = status;
            printf("Block %d updated successfully!\n", id);
            return;
        } temp = temp->next;
    } printf("Block not found!\n");
}

void displayMemory(void) {
    Block *temp = head;

    if (head == NULL) {
        printf("No allocated memory blocks!\n");
        return;
    }

    printf("ID\tSize\tStatus\n");
    printf("-------------------------------\n");

    while (temp != NULL) {
        printf("%d\t%d\t%s\n", temp->id, temp->size, temp->isReachable ? "Reachable" : "Unreachable");
        temp = temp->next;
    }
}

void garbageCollector(void) {
    Block *temp = head;
    Block *nextNode;
    int collected = 0;

    while (temp != NULL) {
        nextNode = temp->next;

        if (!temp->isReachable) {
            if (temp->prev != NULL) {
                temp->prev->next = temp->next;
            } else {
                head = temp->next;
            }

            if (temp->next != NULL) {
                temp->next->prev = temp->prev;
            } else {
                tail = temp->prev;
            }

            printf("Garbage collected: Block %d (%d bytes)\n", temp->id, temp->size);
            free(temp);
            collected++;
        }

        temp = nextNode;
    }

    if (collected == 0) {
        printf("No garbage found!\n");
    } else {
        printf("Garbage collection completed. %d block(s) freed!\n", collected);
    }
}

void freeAllMemory() {
    Block *temp = head;
    while (head != NULL) {
        head = head->next;
        free(temp);
        temp = head;
    }
    head = tail = NULL;
}

int main(void) {
    int choice, id, size, status;

    printf("Memory Allocation & Garbage Collection Program\n");
    while (1) {
        printf("-------------------------------\n");
        printf("1. Allocate memory\n");
        printf("2. Change block reachability\n");
        printf("3. Display memory\n");
        printf("4. Garbage collection\n");
        printf("5. Exit\n");
        printf("-------------------------------\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);
        printf("-------------------------------\n");

        switch (choice) {
            case 1:
                printf("Enter block ID: "); scanf("%d", &id);
                printf("Enter size to allocate: "); scanf("%d", &size);

                if (size <= 0) {
                    printf("Invalid block size!\n");
                    break;
                }

                allocateMemory(id, size);
                break;

            case 2:
                printf("Enter block ID: "); scanf("%d", &id);
                printf("Enter reachability (1 -> Reachable, 0 -> Unreachable): "); scanf("%d", &status);

                if (status != 0 && status != 1) {
                    printf("Invalid status!\n");
                    break;
                }

                setReachability(id, status);
                break;

            case 3:
                displayMemory();
                break;

            case 4:
                garbageCollector();
                break;

            case 5:
                freeAllMemory();
                printf("All memory blocks were freed!\n");
                printf("Program complete!\n");
                printf("-------------------------------\n");
                exit(EXIT_SUCCESS);

            default:
                printf("Invalid choice!\n");
        }
    }
}
