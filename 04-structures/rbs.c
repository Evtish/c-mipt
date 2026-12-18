// Problem RBS — корзинная сортировка
//
// Сформируем бакеты разделив максимальное число M на N частей.
//
// На вход вам приходит длина массива и далее сам массив.
//
// Ваша задача распечатать через пробелы все бакеты. Разделите их нулевыми
// символами (ноль в конце каждого бакета).
//
// Пример 1
// Ввод
// 8 126 348 343 432 316 171 556 670
//
// Вывод
// 0 126 0 171 0 316 0 343 348 0 432 0 556 0 670 0
//
// Пример 2
// Ввод
// 10 187 329 731 517 71 468 429 237 621 860
//
// Вывод
// 71 0 0 187 237 0 329 0 429 0 468 0 517 0 621 0 731 0 860 0
//
// Пример 3
// Ввод
// 20 462 767 819 462 716 144 757 396 533 176 479 488 575 544 390 233 136 666
// 584 451
//
// Вывод
// 0 0 0 136 144 0 176 0 233 0 0 0 0 390 396 0 0 451 462 462 479 0 488 0 533 544
// 0 575 584 0 0 666 0 716 0 757 0 767 819 0

#define CONTEST

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct list_t {
	struct list_t *next;
	unsigned int data;
};

struct buckets_t {
	struct list_t **data;
	size_t n, interval;
};

static void list_free(const struct list_t *top) {
	struct list_t *next;
	while (top) {
		next = top->next;
		free((void *)top);
		top = next;
	}
}

static int list_push(struct list_t **top, unsigned int data) {
	struct list_t *node = malloc(sizeof(*node));
	if (!node)
		return -1;
	node->data = data;
	node->next = *top;
	*top = node;
	return 0;
}

static int list_insert(struct list_t *after, unsigned int data) {
	struct list_t *node;
	assert(after);
	node = malloc(sizeof(*node));
	if (!node)
		return -1;
	node->data = data;
	node->next = after->next;
	after->next = node;
	return 0;
}

#ifndef NDEBUG
static size_t list_length(const struct list_t *top) {
	size_t length = 0;
	while (top) {
		++length;
		top = top->next;
	}
	return length;
}
#endif

static unsigned int get_arrmax(const unsigned int *arr, size_t n) {
	unsigned int arrmax;
	assert(n > 0);
	arrmax = arr[0];
	for (--n; n > 0; --n)
		if (arr[n] > arrmax)
			arrmax = arr[n];
	return arrmax;
}

// TODO: for signed integers it should return arrmax - arrmin
static size_t buckets_get_interval(const unsigned int *arr, size_t n) {
	unsigned int arrmax, interval;
	if (n < 1)
		return 0;
	arrmax = get_arrmax(arr, n);
	interval = arrmax / n + ((arrmax % n) != 0);
	assert(interval > 0);
	return interval;
}

static void buckets_free(const struct buckets_t *buc) {
	for (size_t i = 0; i < buc->n; ++i)
		list_free(buc->data[i]);
	free(buc->data);
	free((void *)buc);
}

static struct buckets_t *buckets_init(const unsigned int *arr, size_t n) {
	// TODO: Or add it to parameters?
	struct buckets_t *buc = calloc(1, sizeof(*buc));
	if (!buc)
		return NULL;
	buc->interval = buckets_get_interval(arr, n);
	buc->n = n;
	buc->data = calloc(buc->n, sizeof(*(buc->data)));
	if (!(buc->data)) {
		free(buc);
		return NULL;
	}
	return buc;
}

static int buckets_fill(struct buckets_t *buc, const unsigned int *arr,
						size_t n) {
	assert(buc);
	assert(arr);
	if (buc->n < 1 || n < 1)
		return 0;
	assert(buc->interval > 0);
	for (size_t i = 0; i < n; ++i) {
		size_t bucket_i = arr[i] / buc->interval;
		struct list_t *node;
		assert(bucket_i < buc->n);
		if (!(buc->data[bucket_i]) || arr[i] < buc->data[bucket_i]->data) {
			if (list_push(&(buc->data[bucket_i]), arr[i]) == -1)
				return -1;
			continue;
		}
		node = buc->data[bucket_i];
		while (node->next && arr[i] > node->next->data)
			node = node->next;
		if (list_insert(node, arr[i]) == -1)
			return -1;
	}
	return 0;
}

#ifndef CONTEST
static void buckets_to_array(const struct buckets_t *buc, unsigned int *arr,
							 size_t n) {
	assert(buc);
	assert(arr);
	if (buc->n < 1 || n < 1)
		return;
	for (size_t i = 0, j = 0; i < buc->n && j < n; ++i) {
		struct list_t *node = buc->data[i];
		while (node) {
			arr[j] = node->data;
			node = node->next;
			++j;
		}
	}
}
#endif

#ifndef NDEBUG
size_t buckets_length(const struct buckets_t *buc) {
	size_t length = 0;
	for (size_t i = 0; i < buc->n; ++i) {
		length += list_length(buc->data[i]);
	}
	return length;
}
#endif

static void buckets_print(const struct buckets_t *buc) {
	if (!buc)
		return;
	for (size_t i = 0; i < buc->n; ++i) {
		struct list_t *node = buc->data[i];
		while (node) {
			printf("%u ", node->data);
			node = node->next;
		}
		fputs("0 ", stdout);
	}
	if (buc->n > 0)
		fputc('\n', stdout);
}

int main(void) {
	size_t n, i;
	unsigned int *arr;
	struct buckets_t *buc;

	if (scanf("%zu", &n) != 1) {
		fputs("Invalid array length. Input one non-negative integer\n", stderr);
		return 1;
	}

	arr = calloc(n, sizeof(*arr));
	if (!arr) {
		perror("calloc");
		return 1;
	}

	for (i = 0; i < n; ++i) {
		if (scanf("%u", &arr[i]) != 1) {
			fputs("Invalid array element. Input one integer\n", stderr);
			free(arr);
			return 1;
		}
	}

	buc = buckets_init(arr, n);
	if (!buc && n > 0) {
		perror("buckets_init");
		free(arr);
		return 1;
	}

	if (buckets_fill(buc, arr, n) == -1) {
		perror("buckets_init");
		buckets_free(buc);
		free(arr);
		return 1;
	}
	assert(buckets_length(buc) == n);

	buckets_print(buc);

#ifndef CONTEST
	buckets_to_array(buc, arr, n);
	for (i = 0; i < n; ++i) {
		if (i > 0)
			assert(arr[i] >= arr[i - 1]);
		printf("%u ", arr[i]);
	}
	if (n > 0)
		fputc('\n', stdout);
#endif

	buckets_free(buc);
	free(arr);
	return 0;
}
