#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_COLS 20
#define INT_BYTES 4

// Одна строка матрицы в памяти.
typedef int Row[MAX_COLS];

void print_matrix(Row *a, int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%6d", a[i][j]);
        }
        putchar('\n');
    }
}

int main(void)
{
    Row *a;
    int mode, rows, cols, show;
    int i, j, count;
    long sum;

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned int)time(NULL));
    puts("Курсовой проект. Вариант 19.");

    while (1) {
        // Выбор способа заполнения и ввод размеров.
        puts("\n1 — ввод с клавиатуры");
        puts("2 — случайное заполнение");
        puts("0 — выход");
        printf("Выбор: ");
        if (scanf("%d", &mode) != 1) {
            break;
        }
        if (mode == 0) {
            break;
        }
        if (mode != 1 && mode != 2) {
            puts("Выберите 0, 1 или 2.");
            continue;
        }

        printf("Строки и столбцы (от 1 до 20): ");
        if (scanf("%d%d", &rows, &cols) != 2) {
            puts("Нужны два целых числа.");
            break;
        }
        if (rows < 1 || rows > 20 || cols < 1 || cols > MAX_COLS) {
            puts("Размеры должны быть от 1 до 20.");
            continue;
        }

        // Выделение памяти и заполнение матрицы.
        a = malloc(rows * MAX_COLS * INT_BYTES);
        if (a == NULL) {
            puts("Не удалось выделить память.");
            return 1;
        }

        if (mode == 1) {
            puts("Введите целые элементы от -9999 до 9999 по строкам:");
        }
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++) {
                if (mode == 1) {
                    if (scanf("%d", &a[i][j]) != 1 ||
                        a[i][j] < -9999 || a[i][j] > 9999) {
                        puts("Некорректный элемент матрицы.");
                        free(a);
                        return 1;
                    }
                } else {
                    a[i][j] = rand() % 19 - 9;
                }
            }
        }

        // Выбор показа результата перед преобразованием.
        do {
            printf("Показать матрицы и результат? (1 — да, 0 — нет): ");
            if (scanf("%d", &show) != 1) {
                free(a);
                return 0;
            }
        } while (show != 0 && show != 1);
        if (show == 1) {
            puts("\nИсходная матрица:");
            print_matrix(a, rows, cols);
        }

        // Подсчёт и преобразование матрицы.
        sum = 0;
        count = 0;
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++) {
                if (j > i && a[i][j] > 0) {
                    sum += a[i][j];
                    count++;
                } else {
                    a[i][j] = 0;
                }
            }
        }

        // Вывод результата и освобождение памяти.
        if (show == 1) {
            puts("Положительные элементы над главной диагональю:");
            print_matrix(a, rows, cols);
            printf("Количество: %d\n", count);
            printf("Сумма: %ld\n", sum);
        }
        free(a);
    }

    return 0;
}
