#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef struct {
    int coef;
    int expo;
} Poly;

Poly x1[MAX], x2[MAX], x3[MAX];

int t1 = 0, t2 = 0, t3 = 0;

void readPoly(void) {
    printf("Enter number of terms in polynomial 1: ");
    scanf("%d", &t1);

    printf("Enter number of terms in polynomial 2: ");
    scanf("%d", &t2);

    printf("-----------------------------------------\n");

    if (t1 <= 0 || t2 <= 0) {
        printf("No terms were read, please enter a valid number of terms.\n");
        printf("-----------------------------------------\n");
        return;
    }

    printf("Enter elements for polynomial 1:\n");
    for (int i = 0; i < t1; i++) {
        printf("Enter coefficient for term %d: ", i + 1);
        scanf("%d", &x1[i].coef);
        printf("Enter exponent for term %d: ", i + 1);
        scanf("%d", &x1[i].expo);
    }
    printf("-----------------------------------------\n");

    printf("Enter elements for polynomial 2:\n");
    for (int i = 0; i < t2; i++) {
        printf("Enter coefficient for term %d: ", i + 1);
        scanf("%d", &x2[i].coef);
        printf("Enter exponent for term %d: ", i + 1);
        scanf("%d", &x2[i].expo);
    }
    printf("-----------------------------------------\n");
    printf("Polynomials were read successfully!\n");
    return;
}

void addPoly(void) {
    if (t1 == 0 || t2 == 0) {
        printf("No polynomials to add.\n");
        return;
    }

    int i = 0, j = 0, k = 0;

    while (i < t1 && j < t2) {
        if (x1[i].expo == x2[j].expo) {
            x3[k].coef = x1[i].coef + x2[j].coef;
            x3[k].expo = x1[i].expo;
            i++; j++; k++;
        } else if (x1[i].expo > x2[j].expo) {
            x3[k].coef = x1[i].coef;
            x3[k].expo = x1[i].expo;
            i++; k++;
        } else {
            x3[k].coef = x2[j].coef;
            x3[k].expo = x2[j].expo;
            j++; k++;
        }
    }

    while (i < t1) {
        x3[k].coef = x1[i].coef;
        x3[k].expo = x1[i].expo;
        i++; k++;
    }

    while (j < t2) {
        x3[k].coef = x2[j].coef;
        x3[k].expo = x2[j].expo;
        j++; k++;
    }

    t3 = k;
    printf("Polynomial addition complete.\n");
    return;
}

void displayPoly(Poly x[], int size) {
    if (size == 0) {
        printf("0\n");
        return;
    }

    int printedTerms = 0;

    for (int t = 0; t < size; t++) {
        int c = x[t].coef;
        int e = x[t].expo;

        if (c == 0) continue;

        if (printedTerms == 0) {
            if (c < 0) {
                printf("-");
                c = -c;
            }
        } else {
            if (c < 0) {
                printf(" - ");
                c = -c;
            } else printf(" + ");
        }

        if (c != 1 || e == 0) printf("%d", c);
        if (e == 1) printf("x");
        else if (e > 1) printf("x^%d", e);

        printedTerms++;
    }

    if (printedTerms == 0) printf("0\n");
    printf("\n");
}

int main(void) {
    int choice;
    printf("Polynomial Addition using Array of Structures:\n");

    while (1) {
        printf("-------------------------------------------------\n");
        printf("1. Read 2 Polynomials\n");
        printf("2. Add 2 Polynomials\n");
        printf("3. Display Result\n");
        printf("4. Exit\n");
        printf("-------------------------------------------------\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        printf("-------------------------------------------------\n");

        switch (choice) {
            case 1:
                readPoly();
                printf("Polynomial 1: "); displayPoly(x1, t1);
                printf("Polynomial 2: "); displayPoly(x2, t2);
                break;
            case 2:
                addPoly();
                break;
            case 3:
                printf("Result: "); displayPoly(x3, t3);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }
}
