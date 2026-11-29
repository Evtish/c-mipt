// Problem MP — умножение полиномов
//
// Вам необходимо вычислить произведение полиномов самым простым и очевидным
// способом: как если бы вы считали его на бумажке
//
// В полиноме a0xn+ ... + an, назовём an младшим и a0 старшим коэффициентом
// (таким образом старшинство коэффициента определяется степенью при которой он
// стоит)
//
// Посылка должна состоять из программы, считывающей со стандартного ввода два
// числа — длину (то есть максимальную степень плюс один, так как в полиноме
// есть нулевой коэффициент) первого и второго полинома, после чего, начиная от
// младших, считывающей коэффциенты самих полиномов, сначала первого потом
// второго
//
// На стандартный вывод программа должна выводить коэффициенты их произведения,
// начиная с младшего коэффициента
//
// Выводить все старшие нулевые коэффициенты до конца не надо. Но нулевой
// коэффициент в начале или в середине необходимо вывести
//
// Вы можете рассчитывать на то, что степень каждого полинома как минимум первая
// и хотя бы один коэффициент при первой или старших степенях ненулевой

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

// (an - 1) + (bn - 1) + 1.
static size_t compute_cn(size_t an, size_t bn) { return an - 1 + bn; }

static size_t pnmult(const long long *const a, size_t an,
					 const long long *const b, size_t bn, long long *const c,
					 size_t cn) {
	int was_non_zero;
	size_t zeros_pos;
	assert(an > 0 && bn > 0);
	assert(cn == compute_cn(an, bn));
	assert(c[0] == 0 && c[cn - 1] == 0);
	was_non_zero = 0;
	zeros_pos = cn;
	for (size_t i = an - 1, k = cn - 1; i + 1 >= 1; --i, --k) {
		for (size_t j = bn - 1; j + 1 >= 1; --j) {
			c[i + j] += a[i] * b[j];
		}
		// TODO: Do better.
		if (c[k] != 0)
			was_non_zero = 1;
		else if (!was_non_zero)
			zeros_pos = k;
	}
	return (zeros_pos > 0) ? zeros_pos : 1;
}

int main(void) {
	size_t an, bn, cn, zeros_pos;
	long long *a = NULL, *b = NULL, *c = NULL;
	int status_code = EXIT_SUCCESS;

	if (scanf("%zu%zu", &an, &bn) != 2 || an < 1 || bn < 1) {
		fputs("Invalid lengths. Input two positive integers\n", stderr);
		return EXIT_FAILURE;
	}
	cn = compute_cn(an, bn);

	if (!(a = calloc(an, sizeof(*a)))) {
		perror("calloc");
		status_code = EXIT_FAILURE;
		goto destruct;
	}
	if (!(b = calloc(bn, sizeof(*b)))) {
		perror("calloc");
		status_code = EXIT_FAILURE;
		goto destruct;
	}
	if (!(c = calloc(cn, sizeof(*c)))) {
		perror("calloc");
		status_code = EXIT_FAILURE;
		goto destruct;
	}

	for (size_t i = 0; i < an; ++i) {
		if (scanf("%lld", &a[i]) != 1) {
			fputs("Invalid factor. Input one integer\n", stderr);
			status_code = EXIT_FAILURE;
			goto destruct;
		}
	}
	for (size_t i = 0; i < bn; ++i) {
		if (scanf("%lld", &b[i]) != 1) {
			fputs("Invalid factor. Input one integer\n", stderr);
			status_code = EXIT_FAILURE;
			goto destruct;
		}
	}

	zeros_pos = pnmult(a, an, b, bn, c, cn);
	for (size_t i = 0; i < zeros_pos; ++i) {
		printf("%lld ", c[i]);
	}
	fputc('\n', stdout);

destruct:
	free(c);
	free(b);
	free(a);
	return status_code;
}
