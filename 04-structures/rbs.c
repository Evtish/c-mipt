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

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define N 8

struct list_t {
	struct list_t *next;
	int data;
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

#if 0
static struct list_t *list_init(size_t n) {
	struct list_t *top = NULL, *next;
	for (; n > 0; --n) {
		next = top;
		top = calloc(1, sizeof(*top));
		if (!top) {
			list_free(top);
			return NULL;
		}
		top->next = next;
	}
	return top;
}
#endif

static int list_push(struct list_t **top, int data) {
	struct list_t *node = malloc(sizeof(*node));
	if (!node)
		return -1;
	node->data = data;
	node->next = *top;
	*top = node;
	return 0;
}

static int list_insert(struct list_t *after, int data) {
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

static int arr_amplitude(const int *arr, size_t n) {
	int arr_min, arr_max;
	assert(n > 0);
	assert(arr);
	arr_min = arr_max = arr[0];
	for (--n; n > 0; --n) {
		if (arr[n] < arr_min)
			arr_min = arr[n];
		if (arr[n] > arr_max)
			arr_max = arr[n];
	}
#if 0
	return arr_max - arr_min;
#else
	return arr_max;
#endif
}

#if 0
static size_t buckets_get_interval(const int *arr, size_t n) {
	int amp;
	assert(n > 0);
	amp = arr_amplitude(arr, n);
	assert(amp > 0);
#if 0
	if (amp < n)
		return n / amp + ((n % amp) != 0);
#endif
	return amp / n + ((amp % n) != 0);
}
#endif

static void buckets_free(const struct buckets_t *buc) {
	for (size_t i = 0; i < buc->n; ++i)
		list_free(buc->data[i]);
	free((void *)buc);
}

static struct buckets_t *buckets_init(int *arr, size_t n) {
	int amp;
	// TODO: Or add it to parameters?
	struct buckets_t *buc = calloc(1, sizeof(*buc));
	if (!buc)
		return NULL;
#if 1
	assert(n > 0);
	amp = arr_amplitude(arr, n);
#if 0
	if (amp < n)
		buc->interval = n / amp + ((n % amp) != 0);
	else
#endif
	buc->interval = amp / n + ((amp % n) != 0);
	assert(buc->interval > 0);
	buc->n = (n < buc->interval) ? n : buc->interval;
#else
	buc->interval = buckets_get_interval(arr, n);
	buc->n = n;
#endif
#if 0
	for (--n; n >= 0; --n) {
		buc->data[n] = list_init(buc->interval);
		if (!(buc->data[n]) && buc->interval > 0) {
			buckets_free(buc);
			return NULL;
		}
	}
#endif
#if 1
	buc->data = calloc(buc->n, sizeof(*(buc->data))); // TODO: Fix memory leak.
	if (!(buc->data)) {
		free(buc);
		return NULL;
	}
#endif
	return buc;
}

static int buckets_fill(struct buckets_t *buc, const int *arr, size_t n) {
	assert(buc);
	assert(arr);
	if (buc->n < 1 || n < 1)
		return 0;
	assert(buc->interval > 0);
	for (size_t i = 0; i < n; ++i) {
		int arr_min = 0;
		size_t bucket_i = (arr[i] + arr_min) / buc->interval - arr_min;
		struct list_t *node;
#if 0
		printf("%zu %d %zu %zu %zu\n", i, arr[i], buc->interval, bucket_i,
			   buc->n);
#endif
		assert(bucket_i < buc->n);
		if (!(buc->data[bucket_i]) || buc->data[bucket_i]->data >= arr[i]) {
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

static void buckets_to_array(const struct buckets_t *buc, int *arr, size_t n) {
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

static void buckets_print(const struct buckets_t *buc) {
	for (size_t i = 0; i < buc->n; ++i) {
		struct list_t *node = buc->data[i];
		while (node) {
			printf("%d ", node->data);
			node = node->next;
		}
		fputs("0 ", stdout);
	}
	fputc('\n', stdout);
}

int main(void) {
	int nums[N] = {126, 348, 343, 432, 316, 171, 556, 670};
	struct buckets_t *buc = buckets_init(nums, N);
	if (!buc && N > 0) {
		perror("buckets_init");
		return 1;
	}
	if (buckets_fill(buc, nums, N) == -1) {
		perror("buckets_init");
		buckets_free(buc);
		return 1;
	}
	buckets_print(buc);
	buckets_to_array(buc, nums, N);
	for (size_t i = 0; i < N; ++i)
		printf("%d ", nums[i]);
	fputc('\n', stdout);
	buckets_free(buc);
	return 0;
}
