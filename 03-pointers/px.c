// Problem PX — возведение в степень произвольных матриц
//
// Ваша задача написать функцию, которая возводит произвольную квадратную
// матрицу в степень k по модулю m
//
// Сигнатура известна заранее
//
// void powNxN (unsigned (*A)[N], unsigned k, unsigned m);
//
// Вы можете полагать что N известно на этапе компиляции
//
// Все числа целые положительные и не большие, чем (2**64 - 1)
//
// Обратите внимание: алгоритм должен быть достаточно эффективным, степени могут
// быть довольно большие

#include <assert.h>
#include <stddef.h>
#include <string.h>

#define N 10

void identityNxN(unsigned (*const A)[N]) {
	assert(N > 0);
	assert(sizeof(A[0]) / sizeof(A[0][0]) == N);
	for (size_t i = 0; i < N; ++i) {
		A[i][i] = 1;
	}
}

void multNxN(unsigned (*const out)[N], const unsigned (*const A)[N],
			 const unsigned (*const B)[N]) {
	assert(N > 0);
	assert(sizeof(out[0]) / sizeof(out[0][0]) == N);
	assert(sizeof(A[0]) / sizeof(A[0][0]) == N);
	assert(sizeof(B[0]) / sizeof(B[0][0]) == N);
}

void modNxN(unsigned (*const dst)[N], const unsigned (*const src)[N],
			unsigned m) {
	assert(N > 0);
	assert(sizeof(dst[0]) / sizeof(dst[0][0]) == N);
	assert(sizeof(src[0]) / sizeof(src[0][0]) == N);
	assert(m != 0);
}

void powNxN(unsigned (*const A)[N], unsigned k, unsigned m) {
	assert(N > 0);
	assert(sizeof(A[0]) / sizeof(A[0][0]) == N);
	assert(m != 0);
	unsigned res[N][N], mult[N][N];
	identityNxN(res);
	modNxN(mult, A, m);
	while (k) {
		if (k & 1U) {
			multNxN(res, res, mult);
			modNxN(res, res, m);
		}
		k >>= 1;
		multNxN(mult, mult, mult);
		modNxN(mult, mult, m);
	}
	memcpy(A, res, sizeof(A[0][0]) * N * N);
}
