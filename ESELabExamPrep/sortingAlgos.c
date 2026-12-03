#include <stdio.h>

#define MAX 10

int arrBS[MAX] = {10, 8, 6, 4, 2, 1, 3, 5, 7, 9};
int arrSS[MAX] = {10, 8, 6, 4, 2, 1, 3, 5, 7, 9};
int arrIS[MAX] = {10, 8, 6, 4, 2, 1, 3, 5, 7, 9};
int arrQS[MAX] = {10, 8, 6, 4, 2, 1, 3, 5, 7, 9};
int arrMS[MAX] = {10, 8, 6, 4, 2, 1, 3, 5, 7, 9};
int arrRS[MAX] = {10, 8, 6, 4, 2, 1, 3, 5, 7, 9};

void bubbleSort(void) {
    for (int i = 0; i < MAX - 1; i++) {
        for (int j = 0; j < MAX - i - 1; j++) {
            if (arrBS[j] > arrBS[j + 1]) {
                int temp = arrBS[j];
                arrBS[j] = arrBS[j + 1];
                arrBS[j + 1] = temp;
            }
        }
    }
}

void selectionSort(void) {
    for (int i = 0; i < MAX - 1; i++) {
        int min = i;

        for (int j = i + 1; j < MAX; j++) {
            if (arrSS[j] < arrSS[min]) min = j;
        }

        int temp = arrSS[i];
        arrSS[i] = arrSS[min];
        arrSS[min] = temp;
    }
}

void insertionSort(void) {
    for (int i = 1; i < MAX; i++) {
        int key = arrIS[i];
        int j = i - 1;

        while (j >= 0 && arrIS[j] > key) {
            arrIS[j + 1] = arrIS[j];
            j--;
        } arrIS[j + 1] = key;
    }
}

void displayArr(int arr[]) {
    for (int i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    } printf("\n");
}

int partition(int p, int r) {
    int x = arrQS[r];
    int i = p - 1;

    for (int j = p; j < r; j++) {
        if (arrQS[j] <= x) {
            i++;
            int temp = arrQS[i];
            arrQS[i] = arrQS[j];
            arrQS[j] = temp;
        }
    }

    int temp = arrQS[i + 1];
    arrQS[i + 1] = arrQS[r];
    arrQS[r] = temp;
    return i + 1;
}

void quickSort(int p, int r) {
    if (p < r) {
        int q = partition(p, r);
        quickSort(p, q - 1);
        quickSort(q + 1, r);
    }
}

void merge(int start, int mid, int end) {
    int n1 = mid - start + 1;
    int n2 = end - mid;

    int L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arrMS[start + i];
    for (int j = 0; j < n2; j++) R[j] = arrMS[mid + j + 1];

    int i = 0, j = 0, k = start;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arrMS[k++] = L[i++];
        else arrMS[k++] = R[j++];
    }

    while (i < n1) arrMS[k++] = L[i++];
    while (j < n2) arrMS[k++] = R[j++];
}

void mergeSort(int start, int end) {
    if (start < end) {
        int mid = start + (end - start) / 2;
        mergeSort(start, mid);
        mergeSort(mid + 1, end);
        merge(start, mid, end);
    }
}

void countingSortByDigit(int exp) {
    int output[MAX] = {0}, count[10] = {0};
    for (int i = 0; i < MAX; i++) {
        int d = (arrRS[i] / exp) % 10;
        count[d]++;
    }
    for (int d = 1; d < 10; d++) {
        count[d] += count[d - 1];
    }
    for (int x = MAX - 1; x >= 0; x--) {
        int d = (arrRS[x] / exp) % 10;
        count[d]--;
        output[count[d]] = arrRS[x];
    }
    for (int i = 0; i < MAX; i++) {
        arrRS[i] = output[i];
    }
}

void radixSort(void) {
    int max = arrRS[0];
    for (int i = 0; i < MAX; i++) if (arrRS[i] > max) max = arrRS[i];

    int exp = 1;
    while ((max / exp) > 0) {
        countingSortByDigit(exp);
        exp *= 10;
    }
}

int main(void) {
    printf("Unsorted array: "); displayArr(arrBS);
    bubbleSort();
    selectionSort();
    insertionSort();
    quickSort(0, MAX - 1);
    mergeSort(0, MAX - 1);
    radixSort();
    printf("Sorted array (BS): "); displayArr(arrBS);
    printf("Sorted array (SS): "); displayArr(arrSS);
    printf("Sorted array (IS): "); displayArr(arrIS);
    printf("Sorted array (QS): "); displayArr(arrQS);
    printf("Sorted array (MS): "); displayArr(arrMS);
    printf("Sorted array (RS): "); displayArr(arrRS);
}
