// Вариант 19. Сумма и количество положительных элементов над главной диагональю.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 20
#define MAX_VALUE 9999
#define RANDOM_LIMIT 9

// Объявления функций
int inputManual(int matrix[], int size);
void inputRandom(int matrix[], int size);
void printMatrix(const int matrix[], int rows, int cols);
void transformMatrix(int matrix[], int rows, int cols);

int main(void)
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
        matrix = malloc(size * sizeof(int));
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
            inputRandom(matrix, size);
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
            printMatrix(matrix, rows, cols);
        }

        transformMatrix(matrix, rows, cols);

        // После преобразования считаем оставшиеся положительные числа
        count = 0;
        sum = 0;
        for (i = 0; i < size; i++) {
            if (matrix[i] > 0) {
                count++;
                sum += matrix[i];
            }
        }

        if (show == 1) {
            puts("Положительные элементы над главной диагональю:");
            printMatrix(matrix, rows, cols);
            printf("Количество: %d\nСумма: %d\n", count, sum);
        }
        free(matrix);
    }
    return 0;
}

// Ввод с клавиатуры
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

// Случайные числа от -9 до 9
void inputRandom(int matrix[], int size)
{
    int i;
    for (i = 0; i < size; i++)
        matrix[i] = rand() % (2 * RANDOM_LIMIT + 1) - RANDOM_LIMIT;
}

// Вывод матрицы по строкам
void printMatrix(const int matrix[], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++)
            printf("%6d", matrix[i * cols + j]);
        printf("\n");
    }
}

// Оставляем только положительные числа над главной диагональю
void transformMatrix(int matrix[], int rows, int cols)
{
    int i, j, index;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            index = i * cols + j;
            if (j <= i || matrix[index] <= 0) {
                matrix[index] = 0;
            }
        }
    }
}
