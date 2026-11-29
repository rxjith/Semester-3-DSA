#include <stdio.h>
#include <stdlib.h>

#define MAX1 20
#define MAX2 40

typedef struct {
    int coef;
    int expo;
} Poly;

Poly p1[MAX1], p2[MAX2], p3[MAX2];
int t1 = 0, t2 = 0, t3 = 0;

int readPoly(Poly *p, char* polyName) {
    int n, count = 0;
    printf("Enter number of terms in polynomial %s: ", polyName);
    scanf("%d", &n);
    printf("-------------------------------------\n");
    for (int i = 0; i < n; i++) {
        int c, e;
        printf("Enter coef. %d: ", i + 1);
        scanf("%d", &c);
        printf("Enter expo. %d: ", i + 1);
        scanf("%d", &e);
        if (c != 0) { // Prevents 0 from ever entering p1 or p2
            p[count].coef = c;
            p[count].expo = e;
            count++;
        }
    }
    return count;
}

int addPoly(void) {
    int i = 0, j = 0, k = 0;

    while (i < t1 && j < t2) {
        if (p1[i].expo == p2[j].expo) {
            int sum = p1[i].coef + p2[j].coef;
            if (sum != 0) {
                p3[k].coef = sum;
                p3[k].expo = p1[i].expo;
                k++;
            }
            i++; j++;
        } else if (p1[i].expo > p2[j].expo) {
            p3[k++] = p1[i++];
        } else {
            p3[k++] = p2[j++];
        }
    }

    while (i < t1) {
        p3[k++] = p1[i++];
    }

    while (j < t2) {
        p3[k++] = p2[j++];
    }

    return k;
}

void displayPoly(Poly* p, int n, char* polyName) {
    printf("Polynomial %s: ", polyName);

    if (n == 0) {
        printf("0\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        int c = p[i].coef, e = p[i].expo;

        if (c == 0) continue;
        if (i > 0 && c > 0) printf(" + ");
        else if (i == 0 && c < 0) {printf("-"); c = -c;}
        else if (i > 0 && c < 0) {printf(" - "); c = -c;}

        if (c != 1 || e == 0) {
            printf("%d", c);
        }

        if (e > 0) {
            if (e == 1) {
                printf("x");
            } else {
                printf("x^%d", e);
            }
        }
    } printf("\n");
}

int main(void) {
    int choice;

    printf("Polynomial Addition Program:\n");

    while (1) {
        printf("-------------------------------------\n");
        printf("1. Read 2 polynomials\n");
        printf("2. Display 2 polynomials\n");
        printf("3. Add 2 polynomials\n");
        printf("4. Display resultant polynomial\n");
        printf("5. Exit\n");
        printf("-------------------------------------\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);
        printf("-------------------------------------\n");

        switch (choice) {
            case 1:
                t1 = readPoly(p1, "1");
                printf("-------------------------------------\n");
                t2 = readPoly(p2, "2");
                break;
            case 2:
                displayPoly(p1, t1, "1");
                displayPoly(p2, t2, "2");
                break;
            case 3:
                t3 = addPoly();
                printf("Added 2 Polynomials Successfully!\n");
                break;
            case 4:
                displayPoly(p3, t3, "Result");
                break;
            case 5:
                printf("Exiting program...\n");
                printf("-------------------------------------\n");
                exit(0);
            default:
                printf("Invalid choice, please try again!\n");
        }
    }
}
