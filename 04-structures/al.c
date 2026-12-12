// Problem AL — файл в список
//
// Заранее задан (определять его не надо) тип структуры
//
// struct node_t {
//   struct node_t *next;
//   int data;
// };
//
// Вам необходимо написать две функции с заранее заданными сигнатурами
//
// // считывает список из входного файла, так, чтобы все чётные числа были в
// начале
//
// struct node_t *read_list(FILE *inp);
//
// // удаляет список элемент за элементом
//
// void delete_list(struct node_t *top);
//
// Обратите внимание: все чётные числа должны быть строго в начале списка (а
// нечётные в конце) в том же порядке, в каком они идут в файле

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef CONTEST
struct node_t {
	struct node_t *next;
	int data;
};
#endif

void delete_list(struct node_t *top) {
	while (top) {
		struct node_t *next = top->next;
		free(top);
		top = next;
	}
}

struct node_t *read_list(FILE *inp) {
	int ret, data;
	struct node_t *even = NULL, *odd = NULL;
	struct node_t *even_end = NULL, *odd_end = NULL;
	while (1) {
		ret = fscanf(inp, "%d", &data);
		if (ret == EOF)
			break;
		else if (ret != 1) {
			delete_list(even);
			delete_list(odd);
			return NULL;
		}
		// TODO: Move it into separate function.
		if (data % 2 == 0) {
			if (even) {
				even_end->next = calloc(1, sizeof(*(even_end->next)));
				if (!(even_end->next)) {
					delete_list(even);
					delete_list(odd);
					return NULL;
				}
				even_end = even_end->next;
			} else {
				even = calloc(1, sizeof(*even));
				if (!even) {
					delete_list(odd);
					return NULL;
				}
				even_end = even;
			}
			even_end->data = data;
		} else {
			if (odd) {
				odd_end->next = calloc(1, sizeof(*(odd_end->next)));
				if (!(odd_end->next)) {
					delete_list(even);
					delete_list(odd);
					return NULL;
				}
				odd_end = odd_end->next;
			} else {
				odd = calloc(1, sizeof(*odd));
				if (!odd) {
					delete_list(even);
					return NULL;
				}
				odd_end = odd;
			}
			odd_end->data = data;
		}
	}
	if (even) {
		even_end->next = odd;
		return even;
	} else {
		return odd;
	}
}

#ifndef CONTEST
int main(void) {
	struct node_t *top = read_list(stdin), *list;
	if (!top) {
		fputs("Error while reading from stream or stream was empty\n", stderr);
		return 1;
	}
	list = top;
	do {
		printf("%d ", list->data);
		list = list->next;
	} while (list);
	fputc('\n', stdout);
	delete_list(top);
	return 0;
}
#endif
