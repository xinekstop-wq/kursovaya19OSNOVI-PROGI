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

int read_line(FILE *file, char line[LINE_SIZE]);
int read_numbers(const char *line, int numbers[], int count, int low, int high);
int ask_numbers(const char *prompt, int numbers[], int count, int low, int high);
int fill_manual(int a[][MAX_SIZE], int rows, int cols);
void fill_random(int a[][MAX_SIZE], int rows, int cols, int low, int high);
int load_matrix(int a[][MAX_SIZE], int *rows, int *cols);
void print_matrix(int a[][MAX_SIZE], int rows, int cols);
long find_positive(int a[][MAX_SIZE], int rows, int cols, int *count);

int main(void)
{
    int a[MAX_SIZE][MAX_SIZE];
    int option, size[2], range[2], rows, cols, count;
    long sum;

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned int)time(NULL));

    puts("Курсовой проект по основам программирования и алгоритмизации");
    puts("Карцев Иван Игоревич, бОТИ-262, вариант 19");
    puts("Сумма и число положительных элементов над главной диагональю.");

    for (;;) {
        puts("\n1 — ввести матрицу вручную");
        puts("2 — заполнить случайными числами");
        puts("3 — прочитать матрицу из файла");
        puts("0 — выход");

        if (!ask_numbers("Выбор: ", &option, 1, 0, 3) || option == 0) {
            break;
        }

        if (option == 3) {
            if (!load_matrix(a, &rows, &cols)) {
                continue;
            }
        } else {
            if (!ask_numbers("Число строк и столбцов (1–20): ",
                             size, 2, 1, MAX_SIZE)) {
                break;
            }
            rows = size[0];
            cols = size[1];
            if (option == 1) {
                puts("Введите каждую строку через пробел (числа от -9999 до 9999).");
                if (!fill_manual(a, rows, cols)) {
                    break;
                }
            } else {
                do {
                    if (!ask_numbers("Нижняя и верхняя границы (-9999–9999): ",
                                     range, 2, -MAX_VALUE, MAX_VALUE)) {
                        return 0;
                    }
                    if (range[0] > range[1]) {
                        puts("Нижняя граница должна быть не больше верхней.");
                    }
                } while (range[0] > range[1]);
                fill_random(a, rows, cols, range[0], range[1]);
            }
        }

        puts("\nИсходная матрица:");
        print_matrix(a, rows, cols);
        sum = find_positive(a, rows, cols, &count);
        printf("Количество положительных элементов: %d\n", count);
        printf("Сумма положительных элементов: %ld\n", sum);
        if (count == 0) {
            puts("Над главной диагональю нет положительных элементов.");
        }
    }

    return 0;
}

/* 1 — строка прочитана, 0 — конец файла, -1 — строка слишком длинная. */
int read_line(FILE *file, char line[LINE_SIZE])
{
    int ch;

    if (fgets(line, LINE_SIZE, file) == NULL) {
        return 0;
    }
    if (strchr(line, '\n') != NULL) {
        return 1;
    }
    ch = fgetc(file);
    if (ch == EOF || ch == '\n') {
        return 1;
    }
    while ((ch = fgetc(file)) != EOF && ch != '\n') {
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
            (*end != '\0' && !isspace((unsigned char)*end))) {
            return 0;
        }
        numbers[i] = (int)value;
        line = end;
    }
    while (isspace((unsigned char)*line)) {
        line++;
    }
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
        if (status == 0) {
            return 0;
        }
        if (status == 1 && read_numbers(line, numbers, count, low, high)) {
            return 1;
        }
        printf("Нужно целых чисел: %d, допустимый диапазон: %d..%d.\n",
               count, low, high);
    }
}

int fill_manual(int a[][MAX_SIZE], int rows, int cols)
{
    char prompt[32];
    int i;

    for (i = 0; i < rows; i++) {
        sprintf(prompt, "Строка %d: ", i + 1);
        if (!ask_numbers(prompt, a[i], cols, -MAX_VALUE, MAX_VALUE)) {
            return 0;
        }
    }
    return 1;
}

void fill_random(int a[][MAX_SIZE], int rows, int cols, int low, int high)
{
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            a[i][j] = low + rand() % (high - low + 1);
        }
    }
}

int load_matrix(int a[][MAX_SIZE], int *rows, int *cols)
{
    char path[LINE_SIZE], line[LINE_SIZE];
    FILE *file;
    int i, size[2], status, ch;

    printf("Имя текстового файла: ");
    fflush(stdout);
    if (read_line(stdin, path) != 1) {
        puts("Не удалось прочитать имя файла.");
        return 0;
    }
    path[strcspn(path, "\r\n")] = '\0';
    file = fopen(path, "r");
    if (file == NULL) {
        puts("Не удалось открыть файл.");
        return 0;
    }

    status = read_line(file, line) == 1 &&
             read_numbers(line, size, 2, 1, MAX_SIZE);
    if (status) {
        for (i = 0; i < size[0]; i++) {
            if (read_line(file, line) != 1 ||
                !read_numbers(line, a[i], size[1], -MAX_VALUE, MAX_VALUE)) {
                status = 0;
                break;
            }
        }
    }
    if (status) {
        do {
            ch = fgetc(file);
        } while (ch != EOF && isspace((unsigned char)ch));
        status = ch == EOF && !ferror(file);
    }
    fclose(file);
    if (!status) {
        puts("Ошибка в файле: проверьте размеры и строки матрицы.");
        return 0;
    }
    *rows = size[0];
    *cols = size[1];
    return 1;
}

void print_matrix(int a[][MAX_SIZE], int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%6d", a[i][j]);
        }
        putchar('\n');
    }
}

long find_positive(int a[][MAX_SIZE], int rows, int cols, int *count)
{
    int i, j;
    long sum = 0;

    *count = 0;
    for (i = 0; i < rows; i++) {
        /* В строке i первый столбец над диагональю имеет индекс i + 1. */
        for (j = i + 1; j < cols; j++) {
            if (a[i][j] > 0) {
                sum += a[i][j];
                (*count)++;
            }
        }
    }
    return sum;
}
