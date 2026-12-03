#include <stdio.h>

int main(void) {
	FILE *f = fopen("test.txt", "w");
	if (!f) {
		perror("fopen");
		return 1;
	}
	fputs("Hello Hello\n", f);
	if (fseek(f, -4, SEEK_CUR) == -1) {
		perror("fseek");
		return 1;
	}
	fputs("abc", f);
	if (fclose(f) == EOF) {
		perror("fclose");
		return 1;
	}
	return 0;
}
