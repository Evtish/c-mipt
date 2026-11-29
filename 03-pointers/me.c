// Problem ME — поиск большинства
//
// Вам заданы указатель на первый элемент произвольного массива и длина массива
// (решение этой задачи не предполагает сортировки, так что считайте массив
// заданным в неизменяемой памяти)
//
// Скажем, что некое значение образует большинство, если в массиве есть более
// половины элементов с таким значением
//
// Ваша задача написать функцию majority_element с наперёд заданным прототипом,
// которая возвращает значение, образующее большинство
//
// int majority_element(const int *parr, int len);
//
// Если никакое значение не образует большинства, следует вернуть -1
//
// Рекурсивное решение подойдёт. В качестве задания повышенной сложности,
// попробуйте обойтись без рекурсии

// #define NAIVE
// #define RECURSIVE
// #define ARRAY
#define DIGIT

#if defined RECURSIVE || defined ARRAY || defined DIGIT
#include <assert.h>
#endif
#if defined ARRAY || !defined CONTEST
#include <stdlib.h>
#endif
#ifndef CONTEST
#include <stdio.h>
#endif

#ifdef NAIVE
int majority_element(const int *parr, int len) {
	int major = -1;
	for (int i = 0; i < len; ++i) {
		int cnt;
		if (parr[i] == major)
			continue;
		cnt = 0;
		for (int j = 0; j < len; ++j) {
			if (parr[j] == parr[i])
				++cnt;
		}
		if (cnt > len / 2) {
			major = parr[i];
			break;
		}
	}
	return major;
}
#endif

#ifdef RECURSIVE
int majority_element(const int *parr, int len) {
	int lmajor, rmajor, lcnt = 0, rcnt = 0, len_half = len / 2;
	assert(len > 0);
	if (len == 1)
		return parr[0];
	lmajor = majority_element(parr, len_half);
	rmajor = majority_element(parr + len_half, len - len_half);
	if (lmajor == rmajor)
		return lmajor;
	for (int i = 0; i < len; ++i) {
		if (parr[i] == lmajor)
			lcnt++;
		else if (parr[i] == rmajor)
			rcnt++;
	}
	if (lcnt > rcnt)
		return (lcnt > len_half) ? lmajor : -1;
	else
		return (rcnt > len_half) ? rmajor : -1;
}
#endif

#ifdef ARRAY
static int max_elem(const int *const arr, int len) {
	int melem;
	assert(len > 0);
	melem = arr[0];
	for (int i = 1; i < len; ++i)
		if (arr[i] > melem)
			melem = arr[i];
	return melem;
}

int majority_element(const int *parr, int len) {
	int *counts, arrmax, cntmax;
	arrmax = max_elem(parr, len);
	if (!(counts = calloc(arrmax + 1, sizeof(*counts))))
		return -2;
	cntmax = 0;
	for (int i = 0; i < len; ++i) {
		++counts[parr[i]];
		if (counts[parr[i]] > cntmax) {
			cntmax = counts[parr[i]];
			if (cntmax > len / 2) {
				free(counts);
				return parr[i];
			}
		}
	}
	free(counts);
	return -1;
}
#endif

#ifdef DIGIT
int majority_element(const int *parr, int len) {
	int votes = 0, major = -1, cnt = 0, i;
	for (i = 0; i < len; ++i) {
		if (parr[i] == major)
			++votes;
		else {
			if (votes == 0)
				major = parr[i];
			else
				--votes;
		}
		assert(votes >= 0);
	}
	for (i = 0; i < len; ++i) {
		if (parr[i] == major)
			cnt++;
	}
	return (cnt > len / 2) ? major : -1;
}
#endif

#ifndef CONTEST
int main(void) {
	int len;
	int *arr;
	if (scanf("%d", &len) != 1 || len < 1) {
		fputs("Invalid length. Input one positive integer\n", stderr);
		return EXIT_FAILURE;
	}
	if (!(arr = calloc(len, sizeof(*arr)))) {
		perror("calloc");
		return EXIT_FAILURE;
	}
	for (int i = 0; i < len; ++i) {
		if (scanf("%d", &arr[i]) != 1) {
			fputs("Invalid array element. Input one integer\n", stderr);
			free(arr);
			return EXIT_FAILURE;
		}
	}
	printf("%d\n", majority_element(arr, len));
	free(arr);
	return EXIT_SUCCESS;
}
#endif
