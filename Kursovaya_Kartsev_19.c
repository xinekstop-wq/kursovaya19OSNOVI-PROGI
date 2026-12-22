#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 20
#define MAX_VALUE 9999
#define RANDOM_LIMIT 9

int inputManual(int matrix[], int size);
int randomNumber(int limit);
int printMatrix(const int matrix[], int rows, int cols);
int transformMatrix(int matrix[], int rows, int cols);

int main()
{
    int *matrix;
    int rows, cols, size, i;
    int choice, show, count, sum;

    setlocale(LC_ALL, "");
    srand((unsigned)time(NULL));
    puts("Курсовой проект. Вариант 19. Карцев И.И., бОТИ-262");
    puts("Сумма и количество положительных элементов над главной диагональю.");

    while (1) {
        puts("\n1 — ввод с клавиатуры");
        puts("2 — случайное заполнение");
        puts("0 — выход");
        printf("Выбор: ");
        if (scanf("%d", &choice) != 1 || choice == 0)
            break;

        if (choice != 1 && choice != 2) {
            puts("Выберите 0, 1 или 2.");
            continue;
        }

        printf("Строки и столбцы (от 1 до %d): ", MAX_SIZE);
        if (scanf("%d%d", &rows, &cols) != 2) {
            puts("Нужны два целых числа.");
            break;
        }
        if (rows < 1 || rows > MAX_SIZE || cols < 1 || cols > MAX_SIZE) {
            printf("Размеры должны быть от 1 до %d.\n", MAX_SIZE);
            continue;
        }

        size = rows * cols;
        matrix = (int*)malloc(rows * cols * sizeof(int));
        if (matrix == NULL) {
            puts("Не удалось выделить память.");
            return 1;
        }

        switch (choice) {
        case 1:
            if (inputManual(matrix, size) == 0) {
                puts("Некорректный элемент матрицы.");
                free(matrix);
                return 1;
            }
            break;
        case 2:
            for (i = 0; i < size; i++)
                matrix[i] = randomNumber(RANDOM_LIMIT);
            break;
        }

        do {
            printf("Показать матрицы и результат? (1 — да, 0 — нет): ");
            if (scanf("%d", &show) != 1) {
                free(matrix);
                return 0;
            }
        } while (show != 0 && show != 1);

        if (show == 1) {
            puts("\nИсходная матрица:");
            if (printMatrix(matrix, rows, cols) == 0) {
                free(matrix);
                return 1;
            }
        }

        count = transformMatrix(matrix, rows, cols);
        sum = 0;
        for (i = 0; i < size; i++)
            sum += matrix[i];

        if (show == 1) {
            puts("Положительные элементы над главной диагональю:");
            if (printMatrix(matrix, rows, cols) == 0) {
                free(matrix);
                return 1;
            }
            printf("Количество: %d\nСумма: %d\n", count, sum);
        }
        free(matrix);
    }
    return 0;
}

int inputManual(int matrix[], int size)
{
    int i;
    printf("Введите элементы от -%d до %d по строкам:\n", MAX_VALUE, MAX_VALUE);
    for (i = 0; i < size; i++) {
        if (scanf("%d", &matrix[i]) != 1)
            return 0;
        if (matrix[i] < -MAX_VALUE || matrix[i] > MAX_VALUE)
            return 0;
    }
    return 1;
}

int randomNumber(int limit)
{
    return rand() % (2 * limit + 1) - limit;
}

int printMatrix(const int matrix[], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (printf("%6d", matrix[i * cols + j]) < 0)
                return 0;
        }
        if (printf("\n") < 0)
            return 0;
    }
    return 1;
}

int transformMatrix(int matrix[], int rows, int cols)
{
    int i, j, index;
    int count = 0;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            index = i * cols + j;
            if (j > i && matrix[index] > 0)
                count++;
            else
                matrix[index] = 0;
        }
    }
    return count;
}
