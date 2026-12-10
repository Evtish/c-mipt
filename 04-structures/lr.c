// Problem LR — разворот списка
//
// Заранее задан (определять его не надо) тип структуры для односвязного списка
//
// struct node_t {
//   struct node_t *next;
//   int data;
// };
//
// Вам необходимо написать и отправить на проверку функцию reverse, работающую
// итеративно

// #define RECURSION

#include <assert.h>
#include <stddef.h>
#ifndef CONTEST
#include <stdio.h>
#include <stdlib.h>

struct node_t {
	struct node_t *next;
	int data;
};
#endif

#ifdef RECURSION
struct node_t *reverse(struct node_t *top) {
	struct node_t *reversed;
	if (!(top->next))
		return top;
	reversed = reverse(top->next);
	top->next->next = top;
	top->next = NULL;
	return reversed;
}
#else
static struct node_t *list_end(struct node_t *top) {
	if (!top)
		return NULL;
	while (top->next)
		top = top->next;
	return top;
}

static void list_move(struct node_t **const ptop, struct node_t *const before) {
	struct node_t *buf;
	assert(*ptop);
	assert(before);
	buf = *ptop;
	*ptop = (*ptop)->next;
	buf->next = before->next;
	before->next = buf;
}

struct node_t *reverse(struct node_t *top) {
	struct node_t *end = list_end(top);
	assert(end);
	while (top != end)
		list_move(&top, end);
	return top;
}
#endif

#ifndef CONTEST
static void list_free(struct node_t *top) {
	while (top) {
		struct node_t *next = top->next;
		free(top);
		top = next;
	}
}

static int list_read(struct node_t **const ptop, FILE *stream) {
	int ret, data;
	struct node_t *end = NULL;
	*ptop = NULL;
	while (1) {
		ret = fscanf(stream, "%d", &data);
		if (ret == EOF)
			return 0;
		else if (ret != 1)
			return -1;
		if (*ptop) {
			assert(end);
			end->next = calloc(1, sizeof(*(end->next)));
			if (!(end->next))
				return -1;
			end = end->next;
		} else {
			*ptop = calloc(1, sizeof(**ptop));
			if (!(*ptop))
				return -1;
			end = *ptop;
		}
		end->data = data;
	}
	return -1;
}

static void list_print(const struct node_t *const top) {
	const struct node_t *list = top;
	while (list) {
		if (list->next)
			printf("%d ", list->data);
		else
			printf("%d\n", list->data);
		list = list->next;
	}
}

int main(void) {
	struct node_t *top;
	if (list_read(&top, stdin) == -1) {
		list_free(top);
		fputs("Error while reading list\n", stderr);
		return 1;
	}
	if (!top) {
		puts("List is empty");
		return 0;
	}
	top = reverse(top);
	list_print(top);
	list_free(top);
	return 0;
}
#endif
