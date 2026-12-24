// Problem NO — натуральный порядок
//
// Ваша задача — написать программу, которая:
//
// Считывает поисковое дерево из файла как количество вершин +
// последовательность данных
//
// Выводит preorder обход дерева
//
// Отправка должна состоять из полной программы
//
// Название файла c данными - "input.txt"
//
//
// Пример 1
//
// Вход: 8 4 9 10 6 5 8 2 1
//
// Выход: 4 2 1 9 6 5 8 10
//
// Пример 2
//
// Вход: 10 8 4 3 7 5 2 0 6 1 9
//
// Выход: 8 4 3 2 0 1 7 5 6 9

#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct tree_t {
	struct tree_t *left, *right;
	int data;
};

struct stack_t {
	struct stack_t *next;
	struct tree_t *data;
};

int stack_push(struct stack_t **top, struct tree_t *data);
struct tree_t *stack_pop(struct stack_t **top);
void stack_remove(struct stack_t **top);
void stack_free(struct stack_t **top);

struct tree_t *tree_read_nat_order(size_t n);
int tree_free(struct tree_t *top);
int tree_print_preorder(struct tree_t *top);

int main(void) {
	size_t n;
	struct tree_t *tree;
	if (scanf("%zu", &n) != 1) {
		fputs("Invalid amount of nodes. Input one non-negative integer\n",
			  stderr);
		return 1;
	}
	if (!(tree = tree_read_nat_order(n)) && n > 0) {
		if (errno)
			perror("tree_read_data");
		else
			fprintf(stderr, "Invalid tree data. Input %zu integer(s)\n", n);
		return 1;
	}
	if (tree_print_preorder(tree) == -1) {
		perror("tree_print_preorder");
		tree_free(tree);
		return 1;
	}
	tree_free(tree);
	return 0;
}

int stack_push(struct stack_t **top, struct tree_t *data) {
	struct stack_t *new_top = calloc(1, sizeof(*new_top));
	if (!new_top)
		return -1;
	new_top->data = data;
	new_top->next = *top;
	*top = new_top;
	return 0;
}

struct tree_t *stack_pop(struct stack_t **top) {
	struct tree_t *data = (*top)->data;
	struct stack_t *new_top = (*top)->next;
	free(*top);
	*top = new_top;
	return data;
}

void stack_remove(struct stack_t **top) {
	struct stack_t *new_top = (*top)->next;
	free(*top);
	*top = new_top;
}

void stack_free(struct stack_t **top) {
	while (*top)
		stack_remove(top);
}

struct tree_t *tree_read_nat_order(size_t n) {
	int errsv = 0, data;
	struct tree_t *top = NULL, **node = NULL;
	for (; n > 0; --n) {
		if (scanf("%d", &data) != 1) {
			tree_free(top);
			return NULL;
		}
		node = &top;
		while (*node) {
			if (data <= (*node)->data)
				node = &(*node)->left;
			else
				node = &(*node)->right;
		}
		*node = calloc(1, sizeof(**node));
		if (!(*node)) {
			errsv = errno;
			tree_free(top);
			errno = errsv;
			return NULL;
		}
		(*node)->data = data;
	}
	return top;
}

int tree_free(struct tree_t *top) {
	struct tree_t *tmp;
	struct stack_t *stack;
	if (!top)
		return 0;
	stack = NULL;
	while (1) {
		if (top->left) {
			if (top->right) {
				if (stack_push(&stack, top->right) == -1) {
					stack_free(&stack);
					return -1; // NOTE: Is it kinda dumb to return an error
							   // in a function that is called on other
							   // errors?
				}
			}
			tmp = top->left;
			free(top);
			top = tmp;
		} else if (top->right) {
			tmp = top->right;
			free(top);
			top = tmp;
		} else {
			free(top);
			if (!stack)
				break;
			top = stack_pop(&stack);
		}
	}
	assert(!stack);
	return 0;
}

int tree_print_preorder(struct tree_t *top) {
	struct stack_t *stack;
	if (!top)
		return 0;
	stack = NULL;
	while (1) {
		printf("%d ", top->data);
		if (top->left) {
			if (top->right) {
				if (stack_push(&stack, top->right) == -1) {
					stack_free(&stack);
					return -1;
				}
			}
			top = top->left;
		} else if (top->right) {
			top = top->right;
		} else {
			if (!stack)
				break;
			top = stack_pop(&stack);
		}
	}
	assert(!stack);
	fputc('\n', stdout);
	return 0;
}
