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

int partition(int p, int r) {
    int x = arr[r];
    int i = p - 1;

    for (int j = p; j < r; j++) {
        if (arr[j] <= x) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[r];
    arr[r] = temp;
    return i + 1;
}

void quickSort(int p, int r) {
    if (p < r) {
        int q = partition(p, r);
        quickSort(p, q - 1);
        quickSort(q + 1, r);
    }
}

int main(void) {
    int choice;

    printf("Quick Sort Implementation:\n");
    while (1) {
        printf("--------------------------------\n");
        printf("1. Read elements into array\n");
        printf("2. Run quick sort algorithm\n");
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
                quickSort(0, MAX - 1);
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
