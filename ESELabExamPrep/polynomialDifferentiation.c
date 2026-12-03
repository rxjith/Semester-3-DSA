#include <stdio.h>
#include <stdlib.h>

#define MAX 50

typedef struct {
    int coef;
    int expo;
} Poly;

int main(void) {
    Poly p[MAX], derivative[MAX];
    int n, j = 0;

    printf("Enter number of terms: ");
    scanf("%d", &n);

    printf("Enter coefficient and exponent of each term:\n");

    for (int i = 0; i < n; i++) {
        printf("Enter coef. of term %d: ", i + 1); scanf("%d", &p[i].coef);
        printf("Enter expo. of term %d: ", i + 1); scanf("%d", &p[i].expo);
    }

    for (int i = 0; i < n; i++) {
        if (p[i].expo != 0) {
            derivative[j].coef = p[i].coef * p[i].expo;
            derivative[j].expo = p[i].expo - 1;
            j++;
        }
    }

    printf("Differentiated polynomial: ");

    for (int i = 0; i < j; i++) {
        printf("%dx^%d", derivative[i].coef, derivative[i].expo);

        if (i < j - 1) printf(" + ");
    }

    if (j == 0) printf("0");
    printf("\n");
}
