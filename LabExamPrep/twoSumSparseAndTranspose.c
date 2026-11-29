#include <stdio.h>
#include <stdlib.h>
#define MAX 10

int row1, col1, row2, col2;
int matrix1[MAX][MAX], matrix2[MAX][MAX], sumMatrix[MAX][MAX];

int effRow1, effRow2;
int effMatrix1[MAX][3], effMatrix2[MAX][3], effSumMatrix[MAX][3];

int transposedEffectiveMatrix[MAX][3];

void readTwoSparseMatrices(void) {
    printf("Enter number of rows for matrix 1: ");
    scanf("%d", &row1);
    printf("Enter number of columns for matrix 1: ");
    scanf("%d", &col1);
    printf("-------------------------------------------------------------\n");
    printf("Enter number of rows for matrix 2: ");
    scanf("%d", &row2);
    printf("Enter number of columns for matrix 2: ");
    scanf("%d", &col2);
    printf("-------------------------------------------------------------\n");
    if (row1 != row2 || col1 != col2) {
        printf("Matrices must have the same dimensions.\n");
        printf("-------------------------------------------------------------\n");
        exit(1);
    }

    printf("Enter elements for matrix 1:\n");
    for (int i = 0; i < row1; i++) {
        for (int j = 0; j < col1; j++) {
            printf("Enter element [%d][%d]: ", i, j);
            scanf("%d", &matrix1[i][j]);
        }
    }
    printf("-------------------------------------------------------------\n");
    printf("Enter elements for matrix 2:\n");
    for (int i = 0; i < row2; i++) {
        for (int j = 0; j < col2; j++) {
            printf("Enter element [%d][%d]: ", i, j);
            scanf("%d", &matrix2[i][j]);
        }
    }
    printf("-------------------------------------------------------------\n");
    printf("Matrix 1:\n");
    for (int i = 0; i < row1; i++) {
        for (int j = 0; j < col1; j++) {
            printf("%d ", matrix1[i][j]);
        }
        printf("\n");
    }
    printf("-------------------------------------------------------------\n");
    printf("Matrix 2:\n");
    for (int i = 0; i < row2; i++) {
        for (int j = 0; j < col2; j++) {
            printf("%d ", matrix2[i][j]);
        }
        printf("\n");
    }
    printf("-------------------------------------------------------------\n");
    printf("Effective-izing the matrices...\n");
    printf("-------------------------------------------------------------\n");

    int k = 1;
    effMatrix1[0][0] = row1;
    effMatrix1[0][1] = col1;
    for (int i = 0; i < row1; i++) {
        for (int j = 0; j < col1; j++) {
            if (matrix1[i][j] != 0) {
                effMatrix1[k][0] = i;
                effMatrix1[k][1] = j;
                effMatrix1[k][2] = matrix1[i][j];
                k++;
            }
        }
    }
    effRow1 = k - 1;
    effMatrix1[0][2] = effRow1;

    int l = 1;
    effMatrix2[0][0] = row2;
    effMatrix2[0][1] = col2;
    for (int i = 0; i < row2; i++) {
        for (int j = 0; j < col2; j++) {
            if (matrix2[i][j] != 0) {
                effMatrix2[l][0] = i;
                effMatrix2[l][1] = j;
                effMatrix2[l][2] = matrix2[i][j];
                l++;
            }
        }
    }
    effRow2 = l - 1;
    effMatrix2[0][2] = effRow2;

    printf("Matrices read and effective-ized successfully!\n");
    printf("-------------------------------------------------------------\n");
    printf("Effective ver. of matrix 1:\n");
    for (int i = 0; i <= effRow1; i++) {
        printf("%d %d %d\n", effMatrix1[i][0], effMatrix1[i][1], effMatrix1[i][2]);
    }
    printf("-------------------------------------------------------------\n");
    printf("Effective ver. of matrix 2:\n");
    for (int i = 0; i <= effRow2; i++) {
        printf("%d %d %d\n", effMatrix2[i][0], effMatrix2[i][1], effMatrix2[i][2]);
    }
}

void addTwoSparseMatrices() {
    if (effMatrix1[0][0] != effMatrix2[0][0] || effMatrix1[0][1] != effMatrix2[0][1]) {
        printf("Matrices must have the same dimensions.\n");
        printf("-------------------------------------------------------------\n");
        exit(1);
    }

    int i = 1, j = 1, k = 1; // Ignore header row (first row)
    while (i <= effRow1 && j <= effRow2) {
        if (effMatrix1[i][0] < effMatrix2[j][0]) {
            effSumMatrix[k][0] = effMatrix1[i][0];
            effSumMatrix[k][1] = effMatrix1[i][1];
            effSumMatrix[k][2] = effMatrix1[i][2];
            i++; k++;
        } else if (effMatrix1[i][0] > effMatrix2[j][0]) {
            effSumMatrix[k][0] = effMatrix2[j][0];
            effSumMatrix[k][1] = effMatrix2[j][1];
            effSumMatrix[k][2] = effMatrix2[j][2];
            j++; k++;
        } else {
            if (effMatrix1[i][1] < effMatrix2[j][1]) {
                effSumMatrix[k][0] = effMatrix1[i][0];
                effSumMatrix[k][1] = effMatrix1[i][1];
                effSumMatrix[k][2] = effMatrix1[i][2];
                i++; k++;
            } else if (effMatrix1[i][1] > effMatrix2[j][1]) {
                effSumMatrix[k][0] = effMatrix2[j][0];
                effSumMatrix[k][1] = effMatrix2[j][1];
                effSumMatrix[k][2] = effMatrix2[j][2];
                j++; k++;
            } else {
                int sum = effMatrix1[i][2] + effMatrix2[j][2];
                if (sum != 0) {
                    effSumMatrix[k][0] = effMatrix1[i][0];
                    effSumMatrix[k][1] = effMatrix1[i][1];
                    effSumMatrix[k][2] = sum;
                    i++; j++; k++;
                } else {
                    i++; j++;
                }
            }
        }
    }

    while (i <= effRow1) {
        effSumMatrix[k][0] = effMatrix1[i][0];
        effSumMatrix[k][1] = effMatrix1[i][1];
        effSumMatrix[k][2] = effMatrix1[i][2];
        i++; k++;
    }

    while (j <= effRow2) {
        effSumMatrix[k][0] = effMatrix2[j][0];
        effSumMatrix[k][1] = effMatrix2[j][1];
        effSumMatrix[k][2] = effMatrix2[j][2];
        j++; k++;
    }

    effSumMatrix[0][0] = effMatrix1[0][0];
    effSumMatrix[0][1] = effMatrix1[0][1];
    effSumMatrix[0][2] = k - 1;

    printf("Resultant Sum Matrix:\n");
    for (int i = 0; i < k; i++) {
        printf("%d %d %d\n", effSumMatrix[i][0], effSumMatrix[i][1], effSumMatrix[i][2]);
    }
}

void transposeResultantSumMatrix() {
    int totalRows = effSumMatrix[0][0];
    int totalCols = effSumMatrix[0][1];
    int totalTerms = effSumMatrix[0][2];

    transposedEffectiveMatrix[0][0] = totalCols;
    transposedEffectiveMatrix[0][1] = totalRows;
    transposedEffectiveMatrix[0][2] = totalTerms;

    if (totalTerms <= 0) return;

    int i = 1;
    for (int columnValue = 0; columnValue < totalCols; columnValue++) {
        for (int k = 1; k <= totalTerms; k++) {
            if (effSumMatrix[k][1] == columnValue) {
                transposedEffectiveMatrix[i][0] = effSumMatrix[k][1];
                transposedEffectiveMatrix[i][1] = effSumMatrix[k][0];
                transposedEffectiveMatrix[i][2] = effSumMatrix[k][2];
                i++;
            }
        }
    }
    printf("Effective ver. of Resultant Transposed Matrix:\n");
    for (int i = 0; i <= totalTerms; i++) {
        printf("%d %d %d\n", transposedEffectiveMatrix[i][0], transposedEffectiveMatrix[i][1], transposedEffectiveMatrix[i][2]);
    }

    printf("Resultant Transposed Matrix:\n");
    for (int r = 0; r < transposedEffectiveMatrix[0][0]; r++) {
        for (int c = 0; c < transposedEffectiveMatrix[0][1]; c++) {
            int foundValue = 0;

            // Search sparse tuples for an entry matching position (r, c)
            for (int k = 1; k <= transposedEffectiveMatrix[0][2]; k++) {
                if (transposedEffectiveMatrix[k][0] == r && transposedEffectiveMatrix[k][1] == c) {
                    foundValue = transposedEffectiveMatrix[k][2];
                    break;
                }
            }

            printf("%d ", foundValue);
        }
        printf("\n");
    }
}

int main(void) {
    int choice;

    printf("Sum of Two Sparse Matrices and Transpose of Resultant Matrix:\n");

    while (1) {
        printf("-------------------------------------------------------------\n");
        printf("1. Read 2 Sparse Matrices\n");
        printf("2. Add 2 Sparse Matrices\n");
        printf("3. Transpose Resultant Sum Matrix\n");
        printf("4. Exit\n");
        printf("-------------------------------------------------------------\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        printf("-------------------------------------------------------------\n");

        switch (choice) {
            case 1:
                readTwoSparseMatrices();
                break;
            case 2:
                addTwoSparseMatrices();
                break;
            case 3:
                transposeResultantSumMatrix();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }
}
