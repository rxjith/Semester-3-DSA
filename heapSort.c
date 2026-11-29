
#include <stdio.h>

#define MAX 10

int arr[MAX] = {42, 17, 8, 93, 56, 31, 74, 2, 65, 28};

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void display(int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void heapify(int size, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && arr[left] > arr[largest]) {
        largest = left;
    }

    if (right < size && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {
        swap(&arr[i], &arr[largest]);

        heapify(size, largest);
    }
}

void buildHeap(void) {
    for (int i = MAX / 2 - 1; i >= 0; i--) {
        heapify(MAX, i);
    }
}

void heapSort(void) {
    buildHeap();

    printf("Max Heap built:\n");
    display(MAX);

    for (int i = MAX - 1; i > 0; i--) {
        // Move the maximum element to the end
        swap(&arr[0], &arr[i]);

        printf("\nAfter removing max (%d):\n", arr[i]);

        // Restore the Max Heap property
        heapify(i, 0);

        // Display the active heap
        display(i);

        printf("Sorted portion: ");
        for (int j = i; j < MAX; j++) {
            printf("%d ", arr[j]);
        }
        printf("\n");
    }
}

int main(void) {
    printf("Original array:\n");
    display(MAX);

    heapSort();

    printf("\nFinal sorted array:\n");
    display(MAX);

    return 0;
}
