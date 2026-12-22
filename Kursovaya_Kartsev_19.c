#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <time.h>
#include <stdlib.h>

#define MAX_SIZE 20
#define MAX_VALUE 9999
#define RANDOM_LIMIT 9

int **createMatrix(int rows, int cols);
int fillMatrix(int **matrix, int rows, int cols, int choice);
int printMatrix(int **matrix, int rows, int cols);
int askShow();

int main()
{
    int choice, rows, cols, show, success;
    int count, sum;
    int **matrix;

    setlocale(LC_ALL, "");
    srand((unsigned)time(NULL));

    printf("Курсовой проект. Вариант 19. Карцев И.И., бОТИ-262\n");
    printf("Сумма и количество положительных элементов над главной диагональю.\n");

    while (1) {
        printf("\n1 — ввод с клавиатуры\n");
        printf("2 — случайное заполнение\n");
        printf("0 — выход\n");
        printf("Выбор: ");
        if (scanf("%d", &choice) != 1 || choice == 0)
            break;

        if (choice != 1 && choice != 2) {
            printf("Выберите 0, 1 или 2.\n");
            continue;
        }

        printf("Строки и столбцы (от 1 до %d): ", MAX_SIZE);
        if (scanf("%d%d", &rows, &cols) != 2) {
            printf("Нужны два целых числа.\n");
            break;
        }
        if (rows < 1 || rows > MAX_SIZE || cols < 1 || cols > MAX_SIZE) {
            printf("Размеры должны быть от 1 до %d.\n", MAX_SIZE);
            continue;
        }

        matrix = createMatrix(rows, cols);
        if (matrix == NULL) {
            printf("Не удалось выделить память.\n");
            return 1;
        }

        success = fillMatrix(matrix, rows, cols, choice);
        show = 0;
        if (success == 0) {
            printf("Некорректный элемент матрицы.\n");
        } else {
            show = askShow();
        }

        if (success == 1 && show != -1) {
            if (show == 1) {
                printf("\nИсходная матрица:\n");
                success = printMatrix(matrix, rows, cols);
            }

            count = 0;
            sum = 0;
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    if (j > i && matrix[i][j] > 0) {
                        count++;
                        sum += matrix[i][j];
                    } else {
                        matrix[i][j] = 0;
                    }
                }
            }

            if (show == 1 && success == 1) {
                printf("Положительные элементы над главной диагональю:\n");
                success = printMatrix(matrix, rows, cols);
                printf("Количество: %d\nСумма: %d\n", count, sum);
            }
        }

        for (int i = 0; i < rows; i++)
            free(matrix[i]);
        free(matrix);

        if (success == 0)
            return 1;
        if (show == -1)
            break;
    }
    return 0;
}

int **createMatrix(int rows, int cols)
{
    int **matrix = (int**)malloc(rows * sizeof(int*));
    if (matrix == NULL)
        return NULL;

    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
        if (matrix[i] == NULL) {
            for (int j = 0; j < i; j++)
                free(matrix[j]);
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

int fillMatrix(int **matrix, int rows, int cols, int choice)
{
    if (choice == 1)
        printf("Введите элементы от -%d до %d по строкам:\n", MAX_VALUE, MAX_VALUE);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (choice == 1) {
                if (scanf("%d", &matrix[i][j]) != 1)
                    return 0;
                if (matrix[i][j] < -MAX_VALUE || matrix[i][j] > MAX_VALUE)
                    return 0;
            } else {
                matrix[i][j] = rand() % (2 * RANDOM_LIMIT + 1) - RANDOM_LIMIT;
            }
        }
    }
    return 1;
}

int printMatrix(int **matrix, int rows, int cols)
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (printf("%6d", matrix[i][j]) < 0)
                return 0;
        }
        if (printf("\n") < 0)
            return 0;
    }
    return 1;
}

int askShow()
{
    int show;
    do {
        printf("Показать матрицы и результат? (1 — да, 0 — нет): ");
        if (scanf("%d", &show) != 1)
            return -1;
    } while (show != 0 && show != 1);
    return show;
}
