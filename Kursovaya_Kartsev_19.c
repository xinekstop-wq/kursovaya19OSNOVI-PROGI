#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_SIZE 20
#define MAX_VALUE 9999
#define LINE_SIZE 256
#define INT_BYTES 4 /* Размер int в целевой сборке Visual Studio. */

int read_line(FILE *input, char line[LINE_SIZE])
{
    int ch;

    if (fgets(line, LINE_SIZE, input) == NULL) return 0;
    if (strchr(line, '\n') != NULL) return 1;
    ch = fgetc(input);
    if (ch == EOF || ch == '\n') return 1;
    while ((ch = fgetc(input)) != EOF && ch != '\n') {
        /* Пропускаем хвост длинной строки. */
    }
    return -1;
}

int read_numbers(const char *line, int numbers[], int count, int low, int high)
{
    char *end;
    long value;
    int i;

    for (i = 0; i < count; i++) {
        errno = 0;
        value = strtol(line, &end, 10);
        if (end == line || errno == ERANGE || value < low || value > high ||
            (*end != '\0' && !isspace((unsigned char)*end))) return 0;
        numbers[i] = (int)value;
        line = end;
    }
    while (isspace((unsigned char)*line)) line++;
    return *line == '\0';
}

int ask_numbers(const char *prompt, int numbers[], int count, int low, int high)
{
    char line[LINE_SIZE];
    int status;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        status = read_line(stdin, line);
        if (status == 0) return 0;
        if (status == 1 && read_numbers(line, numbers, count, low, high)) return 1;
        printf("Нужно целых чисел: %d, допустимый диапазон: %d..%d.\n",
               count, low, high);
    }
}

int fill_matrix(FILE *input, int *a, int rows, int cols)
{
    char line[LINE_SIZE];
    int i, ch;

    for (i = 0; i < rows; i++) {
        if (input == stdin) {
            printf("Строка %d. ", i + 1);
            if (!ask_numbers("Введите числа: ", a + i * cols, cols, -MAX_VALUE, MAX_VALUE))
                return 0;
        } else if (read_line(input, line) != 1 ||
                   !read_numbers(line, a + i * cols, cols, -MAX_VALUE, MAX_VALUE)) {
            return 0;
        }
    }

    if (input == stdin) return 1;
    do {
        ch = fgetc(input);
    } while (ch != EOF && isspace((unsigned char)ch));
    return ch == EOF && !ferror(input);
}

int fill_random(int *a, int size)
{
    int range[2], i;

    do {
        if (!ask_numbers("Нижняя и верхняя границы (-9999–9999): ",
                         range, 2, -MAX_VALUE, MAX_VALUE)) return 0;
        if (range[0] > range[1]) {
            puts("Нижняя граница должна быть не больше верхней.");
        }
    } while (range[0] > range[1]);

    for (i = 0; i < size; i++) {
        a[i] = range[0] + rand() % (range[1] - range[0] + 1);
    }
    return 1;
}

void print_matrix(const int *a, int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) printf("%6d", a[i * cols + j]);
        putchar('\n');
    }
}

long find_positive(const int *a, int rows, int cols, int *count)
{
    int i, j, value;
    long sum = 0;

    *count = 0;
    for (i = 0; i < rows; i++) {
        for (j = i + 1; j < cols; j++) {
            value = a[i * cols + j];
            if (value > 0) {
                sum += value;
                (*count)++;
            }
        }
    }
    return sum;
}

int main(void)
{
    int *a;
    int option, size[2], rows, cols, ok, count;
    long sum;
    FILE *input;
    char line[LINE_SIZE];

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned int)time(NULL));
    puts("Курсовой проект. Карцев Иван Игоревич, бОТИ-262, вариант 19");
    puts("Сумма и число положительных элементов над главной диагональю.");

    for (;;) {
        puts("\n1 — ввести матрицу вручную");
        puts("2 — заполнить случайными числами");
        puts("3 — прочитать матрицу из файла");
        puts("0 — выход");
        if (!ask_numbers("Выбор: ", &option, 1, 0, 3) || option == 0) break;

        input = stdin;
        if (option == 3) {
            printf("Имя текстового файла: ");
            fflush(stdout);
            if (read_line(stdin, line) != 1) {
                puts("Не удалось прочитать имя файла.");
                continue;
            }
            line[strcspn(line, "\r\n")] = '\0';
            input = fopen(line, "r");
            if (input == NULL) {
                puts("Не удалось открыть файл.");
                continue;
            }
            if (read_line(input, line) != 1 ||
                !read_numbers(line, size, 2, 1, MAX_SIZE)) {
                puts("Ошибка в файле: проверьте размеры и строки матрицы.");
                fclose(input);
                continue;
            }
        } else if (!ask_numbers("Число строк и столбцов (1–20): ",
                                size, 2, 1, MAX_SIZE)) {
            break;
        }

        rows = size[0];
        cols = size[1];
        a = malloc(rows * cols * INT_BYTES);
        if (a == NULL) {
            if (option == 3) fclose(input);
            puts("Не удалось выделить память под матрицу.");
            return 1;
        }

        if (option == 2) {
            ok = fill_random(a, rows * cols);
        } else {
            if (option == 1) puts("Введите каждую строку через пробел (числа от -9999 до 9999).");
            ok = fill_matrix(input, a, rows, cols);
        }
        if (option == 3) fclose(input);

        if (ok) {
            puts("\nИсходная матрица:");
            print_matrix(a, rows, cols);
            sum = find_positive(a, rows, cols, &count);
            printf("Количество положительных элементов: %d\n", count);
            printf("Сумма положительных элементов: %ld\n", sum);
            if (count == 0) puts("Над главной диагональю нет положительных элементов.");
        }
        free(a);

        if (!ok) {
            if (option != 3) break;
            puts("Ошибка в файле: проверьте размеры и строки матрицы.");
        }
    }
    return 0;
}
