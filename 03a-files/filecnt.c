#define PERRORF_USE_BUF

#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef PERRORF_USE_BUF
#include <assert.h>

#define PERRORF_BUF_N 256
#else
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#endif

int perrorf(const char *const fmt, ...) {
	int errsv = errno, ret;
	va_list args;
#ifdef PERRORF_USE_BUF
	char buf[PERRORF_BUF_N];
	assert(PERRORF_BUF_N > 0);
	va_start(args, fmt);
	ret = vsnprintf(buf, PERRORF_BUF_N, fmt, args);
	errno = errsv;
	perror(buf);
#else
	char *fmt_colon;
	const size_t colon_len = 3; // colon + space + terminating null byte
	size_t fmt_len = strlen(fmt), fmt_colon_len = fmt_len;

	if (fmt_colon_len <= SIZE_MAX - colon_len)
		fmt_colon_len += colon_len;
	else
		return -1;

	fmt_colon = malloc(fmt_colon_len);
	if (!fmt_colon)
		return -1;

#if 0
	memcpy(fmt_colon, fmt, fmt_len);
	strncat(fmt_colon, ": ", colon_len);
#else
	snprintf(fmt_colon, fmt_colon_len, "%s: ", fmt);
#endif

	va_start(args, fmt);
	ret = vfprintf(stderr, fmt_colon, args);
	errno = errsv;
	perror(NULL);

	free(fmt_colon);
#endif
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
