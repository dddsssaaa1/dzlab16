#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define MAX_ROWS 30
#define MAX_COLS 30

void print_matrix(double a[][MAX_COLS], int n, int m);
void move_max_to_diagonal(double a[][MAX_COLS], int n, int m, int k);

int main(void) {
	double a[MAX_ROWS][MAX_COLS];
	int n;
	int m;
	int k;
	int i;
	int j;

	setlocale(LC_ALL, ".UTF8");

	printf("Программа перестановки максимального по модулю элемента в позицию (k, k)\n\n");

	printf("Введите количество строк n (от 1 до %d): ", MAX_ROWS);
	if (scanf("%d", &n) != 1 || n < 1 || n > MAX_ROWS) {
		printf("Ошибка: некорректное количество строк.\n");
		return 1;
	}

	printf("Введите количество столбцов m (от 1 до %d): ", MAX_COLS);
	if (scanf("%d", &m) != 1 || m < 1 || m > MAX_COLS) {
		printf("Ошибка: некорректное количество столбцов.\n");
		return 1;
	}

	printf("Введите номер k (от 1 до %d): ", n < m ? n : m);
	if (scanf("%d", &k) != 1 || k < 1 || k > n || k > m) {
		printf("Ошибка: некорректный номер k.\n");
		return 1;
	}

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			printf("A[%d][%d] = ", i, j);
			if (scanf("%lf", &a[i][j]) != 1) {
				printf("Ошибка ввода элемента матрицы.\n");
				return 1;
			}
		}
	}

	printf("\nМатрица до перестановки (%d x %d):\n", n, m);
	print_matrix(a, n, m);

	move_max_to_diagonal(a, n, m, k - 1);

	printf("\nМатрица после перестановки (%d x %d):\n", n, m);
	print_matrix(a, n, m);

	printf("\nМаксимальный по модулю элемент находится в позиции [%d][%d]\n", k - 1, k - 1);

	return 0;
}

void print_matrix(double a[][MAX_COLS], int n, int m) {
	int i;
	int j;

	printf("      ");
	for (j = 0; j < m; j++) {
		printf("%8d", j);
	}
	printf("\n");

	for (i = 0; i < n; i++) {
		printf("[%2d]  ", i);
		for (j = 0; j < m; j++) {
			printf("%8.2f", a[i][j]);
		}
		printf("\n");
	}
}

void move_max_to_diagonal(double a[][MAX_COLS], int n, int m, int k) {
	int i;
	int j;
	int r = 0;
	int c = 0;
	double tmp;

	for (i = 0; i < n; i++) {
		for (j = 0; j < m; j++) {
			if (fabs(a[i][j]) > fabs(a[r][c])) {
				r = i;
				c = j;
			}
		}
	}

	for (j = 0; j < m; j++) {
		tmp = a[r][j];
		a[r][j] = a[k][j];
		a[k][j] = tmp;
	}

	for (i = 0; i < n; i++) {
		tmp = a[i][c];
		a[i][c] = a[i][k];
		a[i][k] = tmp;
	}
}