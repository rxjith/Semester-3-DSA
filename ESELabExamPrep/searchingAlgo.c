#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int arr[MAX];

void readArray(void) {
    printf("Enter %d elements into array:\n", MAX);
    printf("---------------------------------\n");
    for (int i = 0; i < MAX; i++) {
        printf("Enter element %d: ", i+1);
        scanf("%d", &arr[i]);
    }
}

void bubbleSort(void) {
    int temp;
    for (int i = 0; i < MAX - 1; i++) {
        for (int j = 0; j < MAX - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binarySearch(int key, int low, int high) {
    if (low > high) return -1;

    int mid = low + (high - low) / 2;

    if (arr[mid] == key) return mid;
    else if (key < arr[mid]) return binarySearch(key, low, mid - 1);
    else return binarySearch(key, mid + 1, high);
}

int main(void) {
    int choice, key;

    printf("Binary search program:\n");

    while (1) {
        printf("---------------------------------\n");
        printf("1. Read elements into array\n");
        printf("2. Search for an element\n");
        printf("3. Exit\n");
        printf("---------------------------------\n");
        printf("Enter your choice (1/2/3): ");
        scanf("%d", &choice);
        printf("---------------------------------\n");

        switch (choice) {
            case 1:
                readArray();
                bubbleSort();
                printf("Elements read into array and sorted successfully!\n");
                break;
            case 2:
                printf("Enter element to search for: ");
                scanf("%d", &key);
                int index = binarySearch(key, 0, MAX - 1);
                if (index == -1) printf("%d was not found in the array!\n", key);
                else {
                    printf("%d was found in the array at index %d!\n", key, index);
                }
                break;
            case 3:
                printf("Program complete!\n");
                printf("---------------------------------\n");
                exit(EXIT_SUCCESS);
                break;
            default:
                printf("Invalid choice, please choose from 1-3 only!\n");
        }
    }
}
