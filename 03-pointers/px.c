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
#ifndef CONTEST
#include <stdio.h>

#define N 10
#endif

// A must be filled with zeros.
static void identityNxN(unsigned (*const A)[N]) {
	assert(N > 0);
	for (size_t i = 0; i < N; ++i) {
		A[i][i] = 1;
	}
}

static void modNxN(unsigned (*const dst)[N], unsigned (*const src)[N],
				   unsigned m) {
	assert(N > 0);
	assert(m != 0);
	for (size_t i = 0; i < N; ++i) {
		for (size_t j = 0; j < N; ++j) {
			dst[i][j] = src[i][j] % m;
		}
	}
}

// Elements of A and B must be less than m.
static void mult_modNxN(unsigned (*const dst)[N], unsigned (*const A)[N],
						unsigned (*const B)[N], unsigned m) {
	assert(N > 0);
	assert(m != 0);
	for (size_t i = 0; i < N; ++i) {
		for (size_t j = 0; j < N; ++j) {
			unsigned elem = 0;
			for (size_t k = 0; k < N; ++k) {
				assert(A[i][k] < m);
				assert(B[i][k] < m);
				elem += A[i][k] * B[k][j];
			}
			dst[i][j] = elem % m;
		}
	}
}

void powNxN(unsigned (*A)[N], unsigned k, unsigned m) {
	unsigned res[N][N] = {0}, res_cp[N][N], A_cp[N][N];
	assert(N > 0);
	assert(m != 0);
	identityNxN(res);
	modNxN(A, A, m);
	while (k) {
		if (k & 1U) {
			memcpy(res_cp, res, sizeof(res[0][0]) * N * N);
			mult_modNxN(res, res_cp, A, m);
		}
		k >>= 1;
		memcpy(A_cp, A, sizeof(A[0][0]) * N * N);
		mult_modNxN(A, A_cp, A_cp, m);
	}
	memcpy(A, res, sizeof(res[0][0]) * N * N);
}

#ifndef CONTEST
int main(void) {
	unsigned m, k, a[N][N];
	size_t i, j;
	if (scanf("%u", &m) != 1 || m < 1) {
		fputs("Invalid modulo. Input one positive integer\n", stderr);
		return 1;
	}
	if (scanf("%u", &k) != 1) {
		fputs("Invalid exponent. Input one non-negative integer\n", stderr);
		return 1;
	}
	for (i = 0; i < N; ++i) {
		for (j = 0; j < N; ++j) {
			if (scanf("%u", &a[i][j]) != 1) {
				fputs("Invalid array element. Input one non-negative integer\n",
					  stderr);
				return 1;
			}
		}
	}
	powNxN(a, k, m);
	for (i = 0; i < N; ++i) {
		for (j = 0; j < N; ++j) {
			printf("%u ", a[i][j]);
		}
		fputc('\n', stdout);
	}
	return 0;
}
#endif
