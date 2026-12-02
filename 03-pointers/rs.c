// Problem RS — поразрядная сортировка
//
// Ваша задача -- написать программу, которая:
//
// Считывает со стандартного ввода размер массива и дальше сам массив. Последним
// считывает номер разряда для сортировки.
//
// Стабильно сортирует массив по этому разряду и выводит его на стандартный
// вывод.

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define BUC_N 10

static void buc_fill(size_t *const buc, const unsigned int *const arr,
					 size_t arr_n) {
	assert(BUC_N > 0);
	assert(buc[0] == 0 && buc[BUC_N - 1] == 0);
	for (size_t i = 0; i < arr_n; ++i)
		buc[arr[i]]++;
}

int main(void) {
	size_t n, digit;
	unsigned int *arr = NULL;
	size_t *buc = NULL;
	int exit_code = EXIT_SUCCESS;

	if (scanf("%zu", &n) != 1 || n < 1) {
		fputs("Invalid length. Input one positive integer\n", stderr);
		return EXIT_FAILURE;
	}

	arr = calloc(n, sizeof(*arr));
	if (!arr) {
		perror("calloc");
		return EXIT_FAILURE;
	}

	for (size_t i = 0; i < n; ++i) {
		int status = scanf("%u", &arr[i]);
		if (status != 1) {
			fputs("Invalid array element. Input one non-negative integer\n",
				  stderr);
			exit_code = EXIT_FAILURE;
			goto destruct;
		}
	}

	if (scanf("%zu", &digit) != 1) {
		fputs("Invalid digit. Input one non-negative integer\n", stderr);
		exit_code = EXIT_FAILURE;
		goto destruct;
	}

	buc = calloc(BUC_N, sizeof(*buc));
	if (!buc) {
		perror("calloc");
		exit_code = EXIT_FAILURE;
		goto destruct;
	}

	buc_fill(buc, arr, n);
	for (size_t i = 0; i < BUC_N; ++i) {
		printf("%zu ", buc[i]);
	}
	fputc('\n', stdout);

destruct:
	free(arr);
	free(buc);
	return exit_code;
}
