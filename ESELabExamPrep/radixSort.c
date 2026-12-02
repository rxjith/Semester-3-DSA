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

void countingSortByDigits(int arr[], int exp) {
    int output[MAX] = {0}, count[10] = {0};
    for (int i = 0; i < MAX; i++) {
        int d = (arr[i] / exp) % 10;
        count[d]++;
    }
    for (int d = 1; d < 10; d++) {
        count[d] += count[d - 1];
    }
    for (int x = MAX - 1; x >= 0; x--) {
        int d = (arr[x] / exp) % 10;
        count[d]--;
        output[count[d]] = arr[x];
    }
    for (int i = 0; i < MAX; i++) {
        arr[i] = output[i];
    }
}

void radixSort(void) {
    int max = arr[0];
    for (int i = 1; i < MAX; i++) {
        if (arr[i] > max) max = arr[i];
    }
    int exp = 1;
    while ((max / exp) > 0) {
        countingSortByDigits(arr, exp);
        exp *= 10;
    }
}

int main(void) {
    int choice;

    printf("Radix Sort Implementation:\n");
    while (1) {
        printf("--------------------------------\n");
        printf("1. Read elements into array\n");
        printf("2. Run radix sort algorithm\n");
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
                radixSort();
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
