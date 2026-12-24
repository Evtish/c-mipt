// Problem TT — дерево из обходов
//
// Ваша задача — написать программу, которая:
//
// Принимает со stdin количество вершин, а потом preorder и inorder обходы
// дерева
//
// Печатает на stdout дерево в формате postorder обхода
//
//
// Пример 1
//
// Вход: 5 4 3 1 0 2 1 3 4 2 0
//
// Означает: 5 вершин, preorder порядок 4 3 1 0 2, inorder 1 3 4 2 0
//
// Выход: 1 3 2 0 4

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

int *tree_read_traversal(size_t n);
struct tree_t *tree_read(size_t n, const int *preorder, const int *inorder);
int tree_free(struct tree_t *top);
int tree_print_postorder(struct tree_t *top);

int main(void) {
	size_t n;
	int *preorder, *inorder;
	struct tree_t *tree;
	if (scanf("%zu", &n) != 1) {
		fputs("Invalid amount of nodes. Input one non-negative integer\n",
			  stderr);
		return 1;
	}
	if (!(preorder = tree_read_traversal(n)) && n > 0) {
		if (errno)
			perror("tree_read_traversal");
		else
			fprintf(stderr, "Invalid tree data. Input %zu integer(s)\n", n);
		return 1;
	}
	if (!(inorder = tree_read_traversal(n)) && n > 0) {
		if (errno)
			perror("tree_read_traversal");
		else
			fprintf(stderr, "Invalid tree data. Input %zu integer(s)\n", n);
		free(preorder);
		return 1;
	}
	if (!(tree = tree_read(n, preorder, inorder)) && n > 0) {
		if (errno)
			perror("tree_read");
		else
			fputs("Invalid traversals. Every element in one traversal must "
				  "have a pair in the other one\n",
				  stderr);
		free(inorder);
		free(preorder);
		return 1;
	}
	if (tree_print_postorder(tree) == -1) {
		perror("tree_print_postorder");
		tree_free(tree);
		return 1;
	}
	free(inorder);
	free(preorder);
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

int *tree_read_traversal(size_t n) {
	int *traversal = calloc(n, sizeof(*traversal));
	if (!traversal)
		return NULL;
	for (size_t i = 0; i < n; ++i) {
		if (scanf("%d", &traversal[i]) != 1) {
			free(traversal);
			return NULL;
		}
	}
	return traversal;
}

struct tree_t *tree_read(size_t n, const int *preorder, const int *inorder) {
	int errsv;
	struct tree_t *top;
	size_t top_idx;
	if (n <= 0)
		return NULL;
	else if (n == 1) {
		assert(preorder[0] == inorder[0]);
		top = calloc(1, sizeof(*top));
		if (!top)
			return NULL;
		top->data = preorder[0];
		return top;
	}
	// TODO: Make it works when there are multiple equivalent elements. Example:
	// 5
	// 4 2 2 0 1
	// 1 4 2 2 0
	for (top_idx = 0; top_idx < n; ++top_idx)
		if (inorder[top_idx] == preorder[0])
			break;
	// TODO: Make this check more accurate. Maybe even move it to another
	// function that will be called before tree_read.
	if (inorder[top_idx] != preorder[0])
		return NULL;
	top = tree_read(1, preorder, inorder + top_idx);
	if (!top) {
		errsv = errno;
		tree_free(top);
		errno = errsv;
		return NULL;
	}
	top->left = tree_read(top_idx, preorder + 1, inorder);
	if (!(top->left) && top_idx > 0) {
		errsv = errno;
		tree_free(top);
		errno = errsv;
		return NULL;
	}
	top->right = tree_read(n - top_idx - 1, preorder + top_idx + 1,
						   inorder + top_idx + 1);
	if (!(top->right) && top_idx < n - 1) {
		errsv = errno;
		tree_free(top);
		errno = errsv;
		return NULL;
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

#if 0
int tree_print_postorder(struct tree_t *top) {
	struct stack_t *stack1, *stack2;
	if (!top)
		return 0;
	stack1 = stack2 = NULL;
	if (stack_push(&stack1, top) == -1)
		return -1;
	while (stack1) {
		top = stack_pop(&stack1);
		if (!top)
			continue;
		if (stack_push(&stack2, top) == -1) {
			stack_free(&stack1);
			stack_free(&stack2);
			return -1;
		}
		if (stack_push(&stack1, top->left) == -1) {
			stack_free(&stack1);
			stack_free(&stack2);
			return -1;
		}
		if (stack_push(&stack1, top->right) == -1) {
			stack_free(&stack1);
			stack_free(&stack2);
			return -1;
		}
	}
	assert(!stack1);
	while (stack2) {
		top = stack_pop(&stack2);
		printf("%d ", top->data);
	}
	assert(!stack2);
	fputc('\n', stdout);
	return 0;
}
#else
int tree_print_postorder(struct tree_t *top) {
	struct stack_t *stack1, *stack2;
	if (!top)
		return 0;
	stack1 = stack2 = NULL;
	while (1) {
		if (stack_push(&stack2, top) == -1) {
			stack_free(&stack1);
			stack_free(&stack2);
			return -1;
		}
		if (top->right) {
			if (top->left) {
				if (stack_push(&stack1, top->left) == -1) {
					stack_free(&stack1);
					return -1;
				}
			}
			top = top->right;
		} else if (top->left) {
			top = top->left;
		} else {
			if (!stack1)
				break;
			top = stack_pop(&stack1);
		}
	}
	assert(!stack1);
	while (stack2) {
		printf("%d ", stack2->data->data);
		stack_remove(&stack2);
	}
	assert(!stack2);
	fputc('\n', stdout);
	return 0;
}
#endif
