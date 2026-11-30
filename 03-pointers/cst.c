// Problem SCP — сортировка подсчётом
//
// Ваша задача -- написать программу, которая:
//
// Считывает со стандартного ввода размер массива и дальше сам массив.
//
// Печатает на стандартный вывод массив бакетов сортировки подсчётом.

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct buc_t {
	size_t *b;
	size_t n;
};

static size_t max_elem(const unsigned int *const arr, size_t n) {
	unsigned int melem;
	assert(n > 0);
	melem = arr[0];
	for (size_t i = 1; i < n; ++i)
		if (arr[i] > melem)
			melem = arr[i];
	return (size_t)melem;
}

static int buc_init(struct buc_t *const buc, const unsigned int *const arr,
					size_t arr_n) {
	buc->n = max_elem(arr, arr_n) + 1;
	assert(buc->n > 0); // TODO: Is it necessary?
	buc->b = calloc(buc->n, sizeof(*buc));
	return (buc->b) ? 0 : -1;
}

static void buc_fill(struct buc_t *const buc, const unsigned int *const arr,
					 size_t arr_n) {
	assert(buc->n > 0);
	assert(buc->b[0] == 0 && buc->b[buc->n - 1] == 0);
	for (size_t i = 0; i < arr_n; ++i)
		buc->b[arr[i]]++;
}

static void buc_free(struct buc_t *const buc) {
	free(buc->b);
	buc->b = NULL;
	buc->n = 0;
}

int main(void) {
	size_t n;
	unsigned int *arr = NULL;
	struct buc_t buc = {.b = NULL, .n = 0};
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

	if (buc_init(&buc, arr, n) == -1) {
		perror("buc_init");
		exit_code = EXIT_FAILURE;
		goto destruct;
	}

	buc_fill(&buc, arr, n);
	for (size_t i = 0; i < buc.n; ++i) {
		printf("%zu ", buc.b[i]);
	}
	fputc('\n', stdout);

destruct:
	free(arr);
	buc_free(&buc);
	return exit_code;
}
