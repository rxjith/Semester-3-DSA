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

void merge(int start, int mid, int end) {
    int n1 = mid - start + 1;
    int n2 = end - mid;

    int L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[start + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + j + 1];

    int i = 0, j = 0, k = start;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(int start, int end) {
    if (start < end) {
        int mid = start + (end - start) / 2;
        mergeSort(start, mid);
        mergeSort(mid + 1, end);
        merge(start, mid, end);
    }
}

int main(void) {
    int choice;

    printf("Merge Sort Implementation:\n");
    while (1) {
        printf("--------------------------------\n");
        printf("1. Read elements into array\n");
        printf("2. Run merge sort algorithm\n");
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
                mergeSort(0, MAX - 1);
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
