#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int arr[MAX], k;

void readArray(void) {
    printf("Enter 10 activities' activity points:\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < MAX; i++) {
        printf("Enter activity points rewarded by activity %d: ", i + 1);
        scanf("%d", &arr[i]);
    }
}

void bubbleSort(void) {
    for (int i = 0; i < MAX - 1; i++) {
        for (int j = 0; j < MAX - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void calculateMAX_AP(void) {
    bubbleSort();
    int sum = 0;
    printf("The maximum activity points you can earn from the tech fest: ");
    for (int i = 0; i < k; i++) {
        if (i != k - 1) {printf("%d + ", arr[i]);}
        else {printf("%d = ", arr[i]);}
        sum += arr[i];
    } printf("%d\n", sum);
}

int main(void) {
    int choice;

    printf("KTU MAX Activity Points Calculator\n");

    while (1) {
        printf("-----------------------------------\n");
        printf("1. Read array of activity points\n");
        printf("2. Calculate max activity points that can be earned\n");
        printf("3. Exit\n");
        printf("-----------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("-----------------------------------\n");

        switch (choice) {
            case 1:
                readArray();
                break;
            case 2:
                printf("Enter max number of events you can participate in: ");
                scanf("%d", &k);

                if (k >= MAX || k <= 0) {
                    printf("Invalid max number of events.\n");
                    break;
                }
                calculateMAX_AP();
                break;
            case 3:
                printf("Program complete!\n");
                printf("-----------------------------------\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid choice, please choose from 1-3 only!\n");
        }
    }
}
