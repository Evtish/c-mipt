#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

int sum_all(size_t n, ...) {
	int s = 0;
	va_list args;
	va_start(args, n);
	for (size_t i = 0; i < n; ++i) {
		s += va_arg(args, int);
	}
	va_end(args);
	return s;
}

int main(void) {
	printf("%d\n", sum_all(5, 3, -4, 1, 5, 6));
	return 0;
}
