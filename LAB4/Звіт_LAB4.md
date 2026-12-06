#### Міністерство освіти і науки Україн

#### Національний технічний університет України
#### «Київський політехнічний інститут імені Ігоря Сікорського»
#### Факультет інформатики та обчислювальної техніки 
#### Кафедра обчислювальної техніки

---
# Лабороторна робота №4
## з дисципліни «Структури даних і алгоритми»



#### Виконав
Студент групи: ІО-61\
Мельник Дмитро Віталійович\
номер у списку групи: 15

#### Перевірив
Русінов Володимир Володимирович


#### Київ 2026

---

## Постановка задачі

1. Написати програму розв'язання задачі пошуку (за варіантом) у двовимірному масиві (матриці) методом двійкового пошуку. Конкретний алгоритм двійкового пошуку (№1 або №2) задається варіантом завдання.
2. Розміри матриці m та n взяти самостійно в межах від 7 до 10.
3. При тестуванні програми підбирати такі вхідні набори значень матриці, щоб можна було легко відстежити коректність виконання пошуку, і щоб ця коректність була протестована для всіх можливих випадків. З метою тестування дозволяється використовувати матриці меншого розміру.

### Завдання для варіанту 15

| № | Завдання |
| --- | --- |
| 15 | Задано матрицю дійсних чисел A[m,n]. Окремо у останньому рядку і першому стовпчику визначити присутність заданого дійсного числа X і його місцезнаходження (координати) методом двійкового пошуку (**Алгоритм №1**), якщо елементи цього рядка і стовпчика впорядковані за незменшенням. |

## Код програми

```c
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
```

## Вхідні матриці та скриншоти тестування

#### 7 x 8
#### X = 7.15
```
-4.50  2.10  3.40  5.60  7.80  9.10  1.20  4.30
-1.20  4.50  6.70  8.90  0.10  2.30  5.40  7.60
-1.20  9.80  7.60  5.40  3.20  1.00  8.70  6.50
2.40  1.15  2.25  3.35  4.45  5.55  6.65  7.75
2.40  8.80  7.70  6.60  5.50  4.40  3.30  2.20
2.40  0.50  1.50  2.50  3.50  4.50  5.50  6.50
5.00  5.00  7.15  7.15  7.15  7.15 11.80 11.80
```
![ss78.png](screenshots/ss78.png)

---

#### 8 x 9
#### X = 0.5
```
-8.00  1.20  2.30  3.40  4.50  5.60  6.70  7.80  8.90
-8.00  9.10  8.20  7.30  6.40  5.50  4.60  3.70  2.80
 0.50  2.15  3.25  4.35  5.45  6.55  7.65  8.75  9.85
 0.50  7.10  6.20  5.30  4.40  3.50  2.60  1.70  0.80
 0.50  1.05  2.05  3.05  4.05  5.05  6.05  7.05  8.05
 3.75  9.50  8.50  7.50  6.50  5.50  4.50  3.50  2.50
 3.75  0.40  1.40  2.40  3.40  4.40  5.40  6.40  7.40
 6.20  8.40  8.40  8.40  8.40 10.10 14.50 14.50 14.50
```
![ss89.png](screenshots/ss89.png)

---

#### 7 x 9
#### X = 7
```
-3.25  4.10  5.20  6.30  7.40  8.50  9.60  1.70  2.80
-3.25  8.90  7.80  6.70  5.60  4.50  3.40  2.30  1.20
 1.10  0.25  1.35  2.45  3.55  4.65  5.75  6.85  7.95
 1.10  6.10  5.20  4.30  3.40  2.50  1.60  0.70  9.80
 1.10  3.14  2.71  1.41  1.73  2.23  2.44  2.64  2.82
 4.60  9.00  8.00  7.00  6.00  5.00  4.00  3.00  2.00
 7.00  7.00  7.00  9.50  9.50  9.50 12.30 15.90 15.90
```
![ss79.png](screenshots/ss79.png)

## Висновки
Під час тестування програми на матриці 7 x 9 реалізований Алгоритм №1 коректно визначив присутність та координати числа в усіх перевірених випадках: посередині (1.10, 9.50), ліворуч/зверху (-3.25, 7.00), праворуч/знизу (15.90), а також правильно повідомив про відсутність елемента 2.00.
Під час тестування програми на матриці 7 x 9 реалізований Алгоритм №1 коректно визначив присутність та координати числа в усіх перевірених випадках: посередині (1.10, 9.50), ліворуч/зверху (-3.25, 7.00), праворуч/знизу (15.90), а також правильно повідомив про відсутність елемента 2.00.
За кількістю ітерацій двійковий пошук потребував лише 2 - 4 кроки, зокрема для X = 7 знадобилося 2 кроки в рядку з 9 елементів і 3 кроки в стовпчику з 7 елементів проти до 7–9 порівнянь при лінійному переборі.
Отже, Алгоритм №1 вигідніший, коли достатньо за мінімум кроків перевірити наявність або знайти будь-який збіг, а Алгоритм №2 — коли потрібно визначити саме перше входження елемента.
