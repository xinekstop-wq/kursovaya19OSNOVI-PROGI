/* Карцев И. И., бОТИ-262. Курсовой проект, вариант 19. */
/*
 * Программа считает положительные элементы над главной
 * диагональю и находит их сумму. Прочие элементы обнуляет.
 */
#include <ctype.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 20
#define MAX_VALUE 9999
#define RANDOM_LIMIT 9
#define MANUAL 1
#define RANDOM_FILL 2
#define EXIT_MENU 0
#define INPUT_ERROR (-1)

/* Ввод целого числа и выбор режима вывода. */
int read_number(int *pvalue);
int ask_show(void);

/* Создание, заполнение, обработка и печать матрицы. */
int **create_matrix(int rows, int cols);
int fill_matrix(int **ppmatrix, int rows, int cols, int choice);
int process_matrix(int **ppmatrix, int rows, int cols, int *psum);
int print_matrix(int **ppmatrix, int rows, int cols);

/*
 * Главный цикл без параметров. Читает команды и размеры,
 * вызывает функции и освобождает память после каждого расчёта.
 * Возвращает 0 при выходе и 1 при ошибке.
 */
int main(void) {
	int choice;       /* Пункт меню */
	int rows;         /* Число строк */
	int cols;         /* Число столбцов */
	int **ppmatrix;   /* Адреса строк матрицы */
	int show;         /* Нужно ли выводить результат */
	int count;        /* Количество подходящих чисел */
	int sum;          /* Сумма этих чисел */
	int success;      /* Признак успешного ввода или вывода */
	int i;

	setlocale(LC_ALL, "");
	srand((unsigned)time(NULL));
	puts("Здравствуйте! Курсовой проект. Вариант 19.");
	puts("Карцев И. И., группа бОТИ-262.");
	puts("Программа находит сумму и количество положительных");
	puts("элементов над главной диагональю матрицы.");

	while (1) {
		puts("\n1 — ввод с клавиатуры");
		puts("2 — случайное заполнение");
		puts("0 — выход");
		printf("Выбор: ");
		if (!read_number(&choice)) {
			puts("Нужен целый номер пункта меню.");
			return 1;
		}
		if (choice == EXIT_MENU)
			break;
		if (choice != MANUAL && choice != RANDOM_FILL) {
			puts("Выберите 0, 1 или 2.");
			continue;
		}

		printf("Строки и столбцы (от 1 до %d): ", MAX_SIZE);
		if (!read_number(&rows) || !read_number(&cols)) {
			puts("Нужны два целых числа.");
			return 1;
		}
		if (rows < 1 || rows > MAX_SIZE ||
		    cols < 1 || cols > MAX_SIZE) {
			printf("Размеры должны быть от 1 до %d.\n", MAX_SIZE);
			continue;
		}

		ppmatrix = create_matrix(rows, cols);
		if (ppmatrix == NULL) {
			puts("Не удалось выделить память.");
			return 1;
		}

		success = fill_matrix(ppmatrix, rows, cols, choice);
		show = 0;
		if (!success)
			puts("Некорректный элемент матрицы.");
		else
			show = ask_show();

		if (show == 1) {
			puts("\nИсходная матрица:");
			success = print_matrix(ppmatrix, rows, cols);
		}
		if (success && show != INPUT_ERROR) {
			count = process_matrix(ppmatrix, rows, cols, &sum);
			if (show == 1) {
				puts("Положительные элементы над главной диагональю:");
				success = print_matrix(ppmatrix, rows, cols);
				printf("Количество: %d\nСумма: %d\n", count, sum);
			}
		}

		for (i = 0; i < rows; i++)
			free(ppmatrix[i]);
		free(ppmatrix);

		if (!success || show == INPUT_ERROR)
			return 1;
	}
	return 0;
}

/*
 * Пропускает пробелы, читает знак и цифры до разделителя.
 * Записывает целое число по адресу pvalue и возвращает 1.
 * При ошибке или выходе за диапазон возвращает 0.
 */
int read_number(int *pvalue) {
	int ch;           /* Прочитанный символ или конец ввода */
	int sign = 1;     /* Знак числа */
	long number = 0;  /* Модуль числа до проверки границы */

	do {
		ch = getchar();
	} while (isspace(ch));

	if (ch == '-' || ch == '+') {
		if (ch == '-')
			sign = -1;
		ch = getchar();
	}
	if (!isdigit(ch))
		return 0;

	while (isdigit(ch)) {
		number = number * 10 + (ch - '0');
		if (number > MAX_VALUE)
			return 0;
		ch = getchar();
	}
	if (ch != EOF && !isspace(ch))
		return 0;

	*pvalue = (int)number * sign;
	return 1;
}

/*
 * Без параметров. Повторяет запрос до выбора 1 или 0.
 * Возвращает выбор, при ошибке ввода возвращает INPUT_ERROR.
 */
int ask_show(void) {
	int show;   /* 1 — печатать, 0 — пропустить вывод */

	do {
		printf("Показать матрицы и результат? (1 — да, 0 — нет): ");
		if (!read_number(&show)) {
			puts("Для вывода нужно ввести 1 или 0.");
			return INPUT_ERROR;
		}
	} while (show != 0 && show != 1);
	return show;
}

/*
 * Создаёт rows строк по cols чисел и возвращает их адреса.
 * Если памяти не хватило, освобождает созданные строки
 * и возвращает NULL.
 */
int **create_matrix(int rows, int cols) {
	int **ppmatrix;   /* Массив указателей на строки */
	int i, j;

	ppmatrix = (int **)malloc(rows * sizeof(int *));
	if (ppmatrix == NULL)
		return NULL;

	for (i = 0; i < rows; i++) {
		ppmatrix[i] = (int *)malloc(cols * sizeof(int));
		if (ppmatrix[i] == NULL) {
			for (j = 0; j < i; j++)
				free(ppmatrix[j]);
			free(ppmatrix);
			return NULL;
		}
	}
	return ppmatrix;
}

/*
 * Заполняет ppmatrix из rows строк и cols столбцов по строкам.
 * Пункт choice задаёт ручной ввод или случайные числа.
 * Возвращает 1 при успехе и 0 при ошибке ввода.
 */
int fill_matrix(int **ppmatrix, int rows, int cols, int choice) {
	int i, j;
	int range = 2 * RANDOM_LIMIT + 1;   /* От -9 до 9 включительно */

	if (choice == MANUAL)
		printf("Введите числа от -%d до %d по строкам:\n",
		       MAX_VALUE, MAX_VALUE);

	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			if (choice == MANUAL) {
				if (!read_number(&ppmatrix[i][j]))
					return 0;
			} else {
				ppmatrix[i][j] = rand() % range - RANDOM_LIMIT;
			}
		}
	}
	return 1;
}

/*
 * Обходит rows строк и cols столбцов матрицы ppmatrix.
 * Оставляет положительные числа над диагональю, остальные
 * заменяет нулями. Записывает сумму по адресу psum
 * и возвращает количество найденных чисел.
 */
int process_matrix(int **ppmatrix, int rows, int cols, int *psum) {
	int count = 0;   /* Количество подходящих элементов */
	int i, j;

	*psum = 0;
	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			if (j > i && ppmatrix[i][j] > 0) {
				count++;
				*psum += ppmatrix[i][j];
			} else {
				ppmatrix[i][j] = 0;
			}
		}
	}
	return count;
}

/*
 * Печатает ppmatrix из rows строк и cols столбцов.
 * Возвращает 1 при успехе и 0 при ошибке печати.
 */
int print_matrix(int **ppmatrix, int rows, int cols) {
	int i, j;

	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			if (printf("%6d", ppmatrix[i][j]) < 0)
				return 0;
		}
		if (putchar('\n') == EOF)
			return 0;
	}
	return 1;
}
