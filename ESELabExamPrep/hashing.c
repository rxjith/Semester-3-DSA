#include <stdio.h>
#include <stdlib.h>

#define MAXIMUM 100
#define MAX 10

int arr[MAXIMUM], arrayValid = 0, n;
int hashTable[MAX];

void readArr(void) {
    printf("Enter %d elements into array:\n", n);
    printf("--------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("Element [%d]: ", i + 1); scanf("%d", &arr[i]);
    }
    arrayValid = 1;
    printf("%d elements read successfully!\n", n);
}

int H(int key, int i) {
    return ((key % MAX) + i) % MAX;
}

int hash(void) {
    int count = 0;
    for (int j = 0; j < n && count < MAX; j++) {
        int i = 0;
        int index;

        while (i < MAX) {
            index = H(arr[j], i);

            if (hashTable[index] == 0) {
                hashTable[index] = arr[j];
                count++;
                break;
            }
            i++;
        }
    }
    return count;
}

void displayArr(void) {
    for (int i = 0; i < MAX; i++) {
        printf("%d ", hashTable[i]);
    } printf("\n");
}

int main(void) {
    int choice;

    printf("Hashing Program:\n");
    while (1) {
        printf("--------------------------\n");
        printf("1. Read array of elements to hash\n");
        printf("2. Hash using division method and linear probing\n");
        printf("3. Display hash table\n");
        printf("4. Exit\n");
        printf("--------------------------\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        printf("--------------------------\n");

        switch (choice) {
            case 1:
                printf("Enter number of elements you wanna hash: ");
                scanf("%d", &n);

                if (n > MAXIMUM) {
                    printf("Please enter a value less than %d.\n", MAXIMUM);
                    break;
                }

                if (n > MAX) {
                    printf("Warning: Not all elements entered may be hashed!\n");
                    printf("Note: For the best results, number of elements should be less than %d.\n", MAX);
                }

                readArr();
                break;

            case 2:
                if (!arrayValid) {
                    printf("Enter elements to hash in option (1) first!\n");
                    break;
                }

                int hashed = hash();
                printf("%d/%d elements were hashed successfully!\n", hashed, n);
                break;

            case 3:
                printf("Hash table: ");
                displayArr();
                break;

            case 4:
                printf("Program complete!\n");
                printf("--------------------------\n");
                exit(EXIT_SUCCESS);

            default:
                printf("Invalid choice, please choose from 1-4 only!\n");
        }
    }
}
