#include <stdio.h>
#include <math.h>

#define MIN_SIZE 7
#define MAX_SIZE 10
#define EPS 1e-9

int main(void) {
    int m, n;
    double A[MAX_SIZE][MAX_SIZE];
    double X;

    do {
        printf("Enter number of rows m (from %d to %d): ", MIN_SIZE, MAX_SIZE);
        if (scanf("%d", &m) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        if (m < MIN_SIZE || m > MAX_SIZE) {
            printf("Error: m must be between %d and %d.\n", MIN_SIZE, MAX_SIZE);
        }
    } while (m < MIN_SIZE || m > MAX_SIZE);

    do {
        printf("Enter number of columns n (from %d to %d): ", MIN_SIZE, MAX_SIZE);
        if (scanf("%d", &n) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        if (n < MIN_SIZE || n > MAX_SIZE) {
            printf("Error: n must be between %d and %d.\n", MIN_SIZE, MAX_SIZE);
        }
    } while (n < MIN_SIZE || n > MAX_SIZE);

    printf("\nEnter %d x %d real elements of matrix A\n", m, n);
    printf("(first column and last row must be sorted in non-decreasing order):\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%lf", &A[i][j]) != 1) {
                printf("Invalid matrix element input.\n");
                return 1;
            }
        }
    }

    printf("\nEntered matrix A[%d][%d]:\n", m, n);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%8.2f ", A[i][j]);
        }
        printf("\n");
    }

    printf("\nEnter target real number X to search: ");
    if (scanf("%lf", &X) != 1) {
        printf("Invalid target value input.\n");
        return 1;
    }

    int last_row = m - 1;
    int left = 0;
    int right = n - 1;
    int found_col = -1;
    int steps_row = 0;

    while (left <= right) {
        steps_row++;
        int mid = left + (right - left) / 2;

        if (fabs(A[last_row][mid] - X) < EPS) {
            found_col = mid;
            break;
        } else if (A[last_row][mid] < X) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    printf("\n--- Search in the LAST ROW (row index %d) ---\n", last_row);
    if (found_col != -1) {
        printf("Result: Found X = %.2f at coordinates A[%d][%d] (row = %d, col = %d).\n",
               A[last_row][found_col], last_row, found_col, last_row, found_col);
    } else {
        printf("Result: Element X = %.2f was not found in the last row.\n", X);
    }
    printf("Binary search steps taken: %d\n", steps_row);

    int first_col = 0;
    int top = 0;
    int bottom = m - 1;
    int found_row = -1;
    int steps_col = 0;

    while (top <= bottom) {
        steps_col++;
        int mid = top + (bottom - top) / 2;

        if (fabs(A[mid][first_col] - X) < EPS) {
            found_row = mid;
            break;
        } else if (A[mid][first_col] < X) {
            top = mid + 1;
        } else {
            bottom = mid - 1;
        }
    }

    printf("\n--- Search in the FIRST COLUMN (column index %d) ---\n", first_col);
    if (found_row != -1) {
        printf("Result: Found X = %.2f at coordinates A[%d][%d] (row = %d, col = %d).\n",
               A[found_row][first_col], found_row, first_col, found_row, first_col);
    } else {
        printf("Result: Element X = %.2f was not found in the first column.\n", X);
    }
    printf("Binary search steps taken: %d\n", steps_col);

    return 0;
}