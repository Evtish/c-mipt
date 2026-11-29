// Problem MS — слияние для сортировки слиянием
//
// Использованная здесь процедура merge сливает сортированный подмассив
// arr[l..m] и сортированный подмассив arr[m+1..r]
//
// Ваша задача написать эту функцию с заранее заданной сигнатурой
//
// void merge(int *arr, int l, int m, int r) {
//   // TODO: ваш код здесь
// }
//
// Здесь arr это указатель на начало массива, l это начало первого
// сортированного подмассива, r это конец второго сортированного подмассива, m
// это точка их разбиения при исходном спуске
//
// Посылка должна состоять из функции merge, описанной выше (допустимо также
// любое количество вспомогательных), и не должна содержать функции main

#define WITH_BUFFER

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#ifndef CONTEST
#include <stdio.h>
#endif

#ifdef WITH_BUFFER
void merge(int *arr, int l, int m, int r) {
	size_t s;
	int n, *buf;
	assert(l >= 0 && m >= l && r > m);
	s = sizeof(*arr);
	n = r - l + 1;
	if (!(buf = calloc(n, s)))
		exit(1);
	memcpy(buf, arr + l, n * s);
	for (int i = l, j = m + 1, k = l; k <= r; ++k) {
		if (i <= m && (j > r || buf[i - l] <= buf[j - l])) {
			arr[k] = buf[i - l];
			i++;
		} else {
			arr[k] = buf[j - l];
			j++;
		}
	}
	free(buf);
}
#else
static int elemmove(int *const arr, size_t elem, size_t pos, size_t n) {
	int tmp;
	if (pos < elem || pos >= n)
		return -1;
	if (pos == elem)
		return 0;
	tmp = arr[elem];
	memmove(arr + elem, arr + elem + 1, (pos - elem) * sizeof(*arr));
	arr[pos] = tmp;
	return 0;
}

// Too long :(.
void merge(int *arr, int l, int m, int r) {
	assert(l >= 0 && m >= l && r > m);
	for (int i = l, j = m; i <= m; ++i) {
		while (j < r && arr[j + 1] < arr[l])
			++j;
		if (elemmove(arr, l, j, r + 1) == -1)
			exit(1);
	}
}
#endif

#ifndef CONTEST
static void merge_sort_imp(int *arr, int l, int r) {
	int m;
	if (l >= r)
		return;
	m = (l + r) / 2;
	merge_sort_imp(arr, l, m);
	merge_sort_imp(arr, m + 1, r);
	merge(arr, l, m, r);
}

static void merge_sort(int *arr, int n) { merge_sort_imp(arr, 0, n - 1); }

int main(void) {
	int arr[10] = {8, 9, 9, 7, 1, 7, 9, 9, 1, 8};
	size_t len = 10;
	merge_sort(arr, len);
	for (size_t i = 0; i < len; ++i)
		printf("%d ", arr[i]);
	fputc('\n', stdout);
	return 0;
}
#endif
