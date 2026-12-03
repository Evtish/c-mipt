#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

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
		fprintf(stderr, "%s: ", argv[1]);
		perror("strtol");
		return EXIT_FAILURE;
	}

	for (int i = 2; i < argc; ++i) {
		FILE *stream = fopen(argv[i], "r");
		int stream_cnt;
		if (!stream) {
			fprintf(stderr, "%s: ", argv[i]);
			perror("fopen");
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
			perror("fclose");
			return EXIT_FAILURE;
		}
	}
	printf("%d\n", cnt);

	return EXIT_SUCCESS;
}
