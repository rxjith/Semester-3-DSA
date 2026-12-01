#include <stdio.h>
#include <stdlib.h>

typedef struct Poly {
    int coef;
    int expo;
    struct Poly *next;
} Poly;

Poly *p1 = NULL, *p2 = NULL, *p3 = NULL;
Poly *p1Tail = NULL, *p2Tail = NULL, *p3Tail = NULL;

Poly* createPolyNode(int coef, int expo);
Poly* insertPolyNode(Poly* head, Poly** tail, int coef, int expo);
Poly* readPoly(int polyNo, Poly** tail);
Poly* addPoly(Poly* p1, Poly* p2, Poly** tail);
void displayPoly(Poly* head, int polyNo);
Poly* freePoly(Poly* head);

int main(void) {
    int choice;

    printf("Polynomial Addition using Singly Linked List:\n");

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
                p1 = freePoly(p1);
                p2 = freePoly(p2);
                p3 = freePoly(p3);
                p1Tail = p2Tail = p3Tail = NULL;

                p1 = readPoly(1, &p1Tail);
                printf("-------------------------------------\n");
                p2 = readPoly(2, &p2Tail);
                printf("-------------------------------------\n");
                printf("Two polynomials were read successfully!\n");
                break;

            case 2:
                displayPoly(p1, 1);
                displayPoly(p2, 2);
                break;

            case 3:
                p3 = freePoly(p3); p3Tail = NULL;
                p3 = addPoly(p1, p2, &p3Tail);
                printf("Two polynomials were added successfully!\n");
                break;

            case 4:
                displayPoly(p3, 3);
                break;

            case 5:
                p1 = freePoly(p1);
                p2 = freePoly(p2);
                p3 = freePoly(p3);
                printf("All polynomial pointers were freed, program complete!\n");
                printf("-------------------------------------\n");
                exit(EXIT_SUCCESS);

            default:
                printf("Invalid choice, please try again!\n");
        }
    }
}

Poly* createPolyNode(int coef, int expo) {
    Poly *newNode = malloc(sizeof(Poly));

    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    newNode->coef = coef;
    newNode->expo = expo;
    newNode->next = NULL;
    return newNode;
}

Poly* insertPolyNode(Poly* head, Poly** tail, int coef, int expo) {
    Poly *newPoly = createPolyNode(coef, expo);

    if (head == NULL) {
        *tail = newPoly;
        return newPoly;
    }

    (*tail)->next = newPoly;
    *tail = newPoly;

    return head;
}

Poly* readPoly(int polyNo, Poly** tail) {
    Poly *head = NULL;

    int n, coef, expo;
    printf("Enter number of terms in polynomial %d: ", polyNo);
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter coef. of term %d: ", i + 1);
        scanf("%d", &coef);

        printf("Enter expo. of term %d: ", i + 1);
        scanf("%d", &expo);

        head = insertPolyNode(head, tail, coef, expo);
    }

    return head;
}

Poly* addPoly(Poly* p1, Poly* p2, Poly** tail) {
    Poly *result = NULL;

    while (p1 != NULL && p2 != NULL) {
        if (p1->expo == p2->expo) {
            int sum = p1->coef + p2->coef;

            if (sum != 0) {
                result = insertPolyNode(result, tail, sum, p1->expo);
            }

            p1 = p1->next;
            p2 = p2->next;
        } else if (p1->expo > p2->expo) {
            result = insertPolyNode(result, tail, p1->coef, p1->expo);
            p1 = p1->next;
        } else {
            result = insertPolyNode(result, tail, p2->coef, p2->expo);
            p2 = p2->next;
        }
    }

    while (p1 != NULL) {
        result = insertPolyNode(result, tail, p1->coef, p1->expo);
        p1 = p1->next;
    }

    while (p2 != NULL) {
        result = insertPolyNode(result, tail, p2->coef, p2->expo);
        p2 = p2->next;
    }

    return result;
}

void displayPoly(Poly* head, int polyNo) {
    printf("Polynomial %d: ", polyNo);

    if (head == NULL) {
        printf("0\n");
        return;
    }

    Poly *current = head; int isFirst = 1;

    while (current != NULL) {
        int c = current->coef;
        int e = current->expo;

        if (c != 0) {
            if (!isFirst && c > 0) printf(" + ");
            else if (isFirst && c < 0) {
                printf("-");
                c = -c;
            } else if (!isFirst && c < 0) {
                printf(" - ");
                c = -c;
            }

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

            isFirst = 0;
        }
        current = current->next;
    }

    if (isFirst) {
        printf("0");
    }

    printf("\n");
}

Poly* freePoly(Poly* head) {
    Poly* temp = head;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return NULL;
}
