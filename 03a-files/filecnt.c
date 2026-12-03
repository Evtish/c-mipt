#include <assert.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define PERRORF_BUF_N 256

int perrorf(const char *const fmt, ...) {
	int errsv = errno, ret;
	char buf[PERRORF_BUF_N];
	va_list args;
	assert(PERRORF_BUF_N > 0);
	va_start(args, fmt);
	ret = vsnprintf(buf, PERRORF_BUF_N, fmt, args);
	errno = errsv;
	perror(buf);
	va_end(args);
	return ret;
}

int count_file(FILE *const stream, long key) {
	int ret, cnt = 0;
	long n;
	while (1) {
		ret = fscanf(stream, "%ld", &n);
		if (ret == EOF) {
			break;
		} else if (ret != 1) {
			cnt = -1;
			break;
		}
		if (n == key)
			++cnt;
	}
	return cnt;
}

int main(int argc, const char **argv) {
	long key;
	char *endptr;
	int cnt = 0;

	if (argc < 3) {
		const char *executable_name = (argc > 0) ? argv[0] : "executable";
		fprintf(stderr, "Usage: %s <key> <files>\n", executable_name);
		return EXIT_FAILURE;
	}

	key = strtol(argv[1], &endptr, 10);
	if (endptr[0] != '\0') {
		fputs("Invalid key. It must be a base-10 integer\n", stderr);
		return EXIT_FAILURE;
	}
	if (errno != 0) {
		perrorf("strtol: %s", argv[1]);
		return EXIT_FAILURE;
	}

	for (int i = 2; i < argc; ++i) {
		FILE *stream = fopen(argv[i], "r");
		int stream_cnt;
		if (!stream) {
			perrorf("fopen: %s", argv[i]);
			return EXIT_FAILURE;
		}
		stream_cnt = count_file(stream, key);
		if (stream_cnt != -1)
			cnt += stream_cnt;
		else
			fprintf(
				stderr,
				"Warning: ignoring file %s due to its invalid content format\n",
				argv[i]);
		if (fclose(stream) == EOF) {
			perrorf("fclose: %s", argv[i]);
			return EXIT_FAILURE;
		}
	}
	printf("%d\n", cnt);

	return EXIT_SUCCESS;
}
