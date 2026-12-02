#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int arr[MAX];

void readArray(void) {
    printf("Enter 10 elements into array:\n");
    printf("--------------------------------\n");
    for (int i = 0; i < MAX; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &arr[i]);
    }
}

void displayArr(void) {
    for (int i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    } printf("\n");
}

void selectionSort(void) {
    for (int i = 0; i < MAX - 1; i++) {
        int min = i;

        for (int j = i + 1; j < MAX; j++) {
            if (arr[j] < arr[min]) min = j;
        }

        int temp = arr[i];
        arr[i] = arr[min];
        arr[min] = temp;
    }
}

int main(void) {
    int choice;

    printf("Selection Sort Implementation:\n");
    while (1) {
        printf("--------------------------------\n");
        printf("1. Read elements into array\n");
        printf("2. Run selection sort algorithm\n");
        printf("3. Exit\n");
        printf("--------------------------------\n");
        printf("Enter your choice (1/2/3): ");
        scanf("%d", &choice);
        printf("--------------------------------\n");

        switch (choice) {
            case 1:
                readArray();
                printf("Array elements were read successfully!\n");
                break;
            case 2:
                printf("Original Array: "); displayArr();
                selectionSort();
                printf("Sorted Array: "); displayArr();
                break;
            case 3:
                printf("Program complete!\n");
                printf("--------------------------------\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid choice, please choose from 1-3 only!\n");
        }
    }
}
