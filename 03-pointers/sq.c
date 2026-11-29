// Problem SQ — быстрая сортировка
//
// Использованная здесь процедура partition делит массив по отношению к первому
// элементу на большую и меньшую часть и возвращает позицию сечения
//
// Ваша задача написать эту функцию с заранее заданной сигнатурой
//
// unsigned partition(int *arr, unsigned low, unsigned high) {
//   // TODO: ваш код здесь
// }
//
// Здесь arr это указатель на начало массива, low это позиция элемента
// относительно которого проводить разбиение от позиции low до позиции high
// включительно.
//
// Возвращаемый результат этой функции это новая позиция элемента, который был
// на позиции low. Ваш элемент должен стоять после всех элементов которые меньше
// или равны его и до всех элементов которые строго больше его.

#include <stdio.h>

#define LEN 3

static void swap(int *const pa, int *const pb) {
	if (*pa == *pb)
		return;
	*pa ^= *pb;
	*pb ^= *pa;
	*pa ^= *pb;
}

#ifdef DUMB
// n - 1 iterations.
// Doesn't work for input like {1, 1, 1, 0, 0, 0, 0, 0,}.
unsigned partition(int *arr, unsigned low, unsigned high) {
	unsigned cnt = high - low, pivot = low;
	low++;
	for (unsigned n = 0; n < cnt; ++n) {
		if (n % 2 == 0) {
			for (unsigned i = high; i >= low; --i) {
				if (arr[i] <= arr[pivot]) {
					swap(&arr[i], &arr[pivot]);
					low = pivot + 1;
					high = i - 1;
					pivot = i;
					break;
				}
			}
			if (low != pivot + 1)
				break;
		} else {
			for (unsigned i = low; i <= high; ++i) {
				if (arr[i] > arr[pivot]) {
					swap(&arr[i], &arr[pivot]);
					low = i + 1;
					high = pivot - 1;
					pivot = i;
					break;
				}
			}
			if (high != pivot + 1)
				break;
		}
	}
	return pivot;
}
#else
// (n - 1) / 2 iterations.
unsigned partition(int *arr, unsigned low, unsigned high) {
	unsigned first = low;
	low++;
	// for (unsigned i = 0; i < (high - low) / 2; ++i) {
	while (low <= high) {
		// if (arr[low] > arr[first] && arr[high] < arr[first])
		// 	swap(&arr[low], &arr[high]);
		while (low <= high && arr[low] <= arr[first])
			if (low < high)
				low++;
		while (low <= high && arr[high] >= arr[first])
			if (low < high)
				high--;
		swap(&arr[low], &arr[high]);
	}
	swap(&arr[first], &arr[high]);
	return high;
}
#endif

int main(void) {
	int arr[LEN] = {1, 1, 1};
	unsigned pivot = partition(arr, 0, LEN - 1);
	for (unsigned i = 0; i < LEN; ++i)
		printf("%d ", arr[i]);
	printf("\n%u\n", pivot);
	return 0;
}
