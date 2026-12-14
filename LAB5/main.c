#include <stdio.h>

#define MIN_SIZE 7
#define MAX_SIZE 10

void printMatrix(int A[MAX_SIZE][MAX_SIZE], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i + j == n - 1) {
                printf(" [%2d] ", A[i][j]);
            } else {
                printf("  %2d  ", A[i][j]);
            }
        }
        printf("\n");
    }
}

void sortSecondaryDiagonal(int A[MAX_SIZE][MAX_SIZE], int n, int *comparisons, int *shifts) {
    *comparisons = 0;
    *shifts = 0;

    for (int i = 1; i < n; i++) {
        int temp = A[i][n - 1 - i];
        int j = 0;

        while (j < i) {
            (*comparisons)++;
            if (A[j][n - 1 - j] <= temp) {
                j++;
            } else {
                break;
            }
        }

        if (j != i) {
            for (int k = i; k > j; k--) {
                A[k][n - 1 - k] = A[k - 1][n - 1 - (k - 1)];
                (*shifts)++;
            }
            A[j][n - 1 - j] = temp;
            (*shifts)++;
        }
    }
}

int main(void) {
    int n;
    int A[MAX_SIZE][MAX_SIZE];
    int comparisons = 0, shifts = 0;

    do {
        printf("Enter matrix size n (from %d to %d): ", MIN_SIZE, MAX_SIZE);
        if (scanf("%d", &n) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
    } while (n < MIN_SIZE || n > MAX_SIZE);

    printf("\nEnter %d x %d integer elements of matrix A:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &A[i][j]) != 1) {
                printf("Invalid matrix element input.\n");
                return 1;
            }
        }
    }

    printf("\nInitial matrix A[%d][%d] (secondary diagonal in brackets):\n", n, n);
    printMatrix(A, n);

    sortSecondaryDiagonal(A, n, &comparisons, &shifts);

    printf("\nSorted matrix A[%d][%d]:\n", n, n);
    printMatrix(A, n);
    printf("Comparisons: %d | Shifts/Assignments: %d\n", comparisons, shifts);

    return 0;
}