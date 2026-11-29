#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int rows, cols;
    int *data;
} Matrix;

typedef struct {
    int rows, cols, n;
    int (*data)[3];
} Sparse;

Matrix readMatrix(void) {
    Matrix m;

    printf("Enter number of rows: "); scanf("%d", &m.rows);
    printf("Enter number of columns: "); scanf("%d", &m.cols);

    m.data = malloc(m.rows * m.cols * sizeof(int));

    if (!m.data) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    printf("Enter matrix elements:\n");

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            printf("Enter [%d][%d]: ", i, j);
            scanf("%d", &m.data[i * m.cols + j]);
        }
    }

    return m;
}

void displayMatrix(Matrix m) {
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            printf("%d\t", m.data[i * m.cols + j]);
        } printf("\n");
    }
}

Matrix addMatrix(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        printf("Matrix dimensions must match!\n");
        exit(EXIT_FAILURE);
    }

    Matrix sum;

    sum.rows = a.rows;
    sum.cols = a.cols;

    sum.data = malloc(sum.rows * sum.cols * sizeof(int));

    if (!sum.data) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < sum.rows * sum.cols; i++) {
        sum.data[i] = a.data[i] + b.data[i];
    }

    return sum;
}

Matrix transposeMatrix(Matrix m) {
    Matrix t;
    t.rows = m.cols;
    t.cols = m.rows;
    t.data = malloc(t.rows * t.cols * sizeof(int));

    if (!t.data) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            t.data[j * t.cols + i] = m.data[i * m.cols + j];
        }
    }

    return t;
}

Sparse toSparse(Matrix m) {
    Sparse s;

    s.rows = m.rows;
    s.cols = m.cols;
    s.n = 0;

    for (int i = 0; i < m.rows * m.cols; i++) {
        if (m.data[i] != 0) {
            s.n++;
        }
    }

    s.data = malloc((s.n + 1) * sizeof(*s.data));

    if (!s.data) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    s.data[0][0] = s.rows;
    s.data[0][1] = s.cols;
    s.data[0][2] = s.n;

    int k = 1;

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            int value = m.data[i * m.cols + j];
            if (value != 0) {
                s.data[k][0] = i;
                s.data[k][1] = j;
                s.data[k][2] = value;
                k++;
            }
        }
    }
    return s;
}

Sparse transposeSparse(Sparse s) {
    Sparse t;

    t.rows = s.cols;
    t.cols = s.rows;
    t.n = s.n;

    t.data = malloc((t.n + 1) * sizeof(*t.data));

    if (!t.data) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    // Header row
    t.data[0][0] = t.rows;
    t.data[0][1] = t.cols;
    t.data[0][2] = t.n;

    int k = 1;

    for (int col = 0; col < s.cols; col++) {
        for (int i = 1; i <= s.n; i++) {
            if (s.data[i][1] == col) {
                t.data[k][0] = s.data[i][1];
                t.data[k][1] = s.data[i][0];
                t.data[k][2] = s.data[i][2];
                k++;
            }
        }
    }

    return t;
}

void displaySparse(Sparse s) {
    printf("Row\tCol\tValue\n");
    printf("---------------------\n");

    for (int i = 0; i <= s.n; i++) {
        printf("%d\t%d\t%d\n",
            s.data[i][0],
            s.data[i][1],
            s.data[i][2]);
    }
}


int main(void) {
    Matrix A = {0}, B = {0}, SUM = {0}, TRANS = {0};
    Sparse S = {0}, ST = {0};

    int choice;
    int matricesRead = 0;
    int sumComputed = 0;
    int denseTransposed = 0;
    int sparseConverted = 0;
    int sparseTransposed = 0;

    printf("Dense Matrix Addition & Sparse Transpose Program\n");

    while (1) {
        printf("---------------------------------------------\n");
        printf("1. Read 2 Dense Matrices\n");
        printf("2. Add Matrices\n");
        printf("3. Transpose Dense Resultant\n");
        printf("4. Convert Resultant to 3-Tuple\n");
        printf("5. Transpose 3-Tuple Matrix\n");
        printf("6. Exit\n");
        printf("---------------------------------------------\n");

        printf("Enter your choice (1-6): ");
        scanf("%d", &choice);

        printf("---------------------------------------------\n");

        switch (choice) {

            case 1:
                // Release previously allocated memory
                free(A.data);
                free(B.data);
                free(SUM.data);
                free(TRANS.data);
                free(S.data);
                free(ST.data);

                A = readMatrix();
                B = readMatrix();

                matricesRead = 1;
                sumComputed = 0;
                denseTransposed = 0;
                sparseConverted = 0;
                sparseTransposed = 0;
                break;

            case 2:
                if (!matricesRead) {
                    printf("Please read the matrices first!\n");
                    break;
                }

                free(SUM.data);
                free(TRANS.data);
                free(S.data);
                free(ST.data);

                SUM = addMatrix(A, B);

                printf("Resultant Dense Matrix:\n");
                displayMatrix(SUM);

                sumComputed = 1;
                denseTransposed = 0;
                sparseConverted = 0;
                sparseTransposed = 0;
                break;

            case 3:
                if (!sumComputed) {
                    printf("Please add the matrices first!\n");
                    break;
                }

                free(TRANS.data);
                TRANS = transposeMatrix(SUM);

                printf("Transpose of Dense Resultant:\n");
                displayMatrix(TRANS);

                denseTransposed = 1;
                break;

            case 4:
                if (!sumComputed) {
                    printf("Please add the matrices first!\n");
                    break;
                }

                free(S.data);
                free(ST.data);

                S = toSparse(SUM);

                printf("3-Tuple Representation:\n");
                displaySparse(S);

                sparseConverted = 1;
                sparseTransposed = 0;
                break;

            case 5:
                if (!sparseConverted) {
                    printf("Please convert the resultant first!\n");
                    break;
                }

                free(ST.data);
                ST = transposeSparse(S);

                printf("Transpose of 3-Tuple Matrix:\n");
                displaySparse(ST);

                sparseTransposed = 1;
                break;

            case 6:
                free(A.data);
                free(B.data);
                free(SUM.data);
                free(TRANS.data);
                free(S.data);
                free(ST.data);

                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice! Please select 1-6.\n");
        }
    }
}
