#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct tree_t {
	struct tree_t *left, *right;
#if 0
	size_t width, height;
#endif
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

struct tree_t *tree_read(size_t n);
int tree_free(struct tree_t *top);
int tree_print_preorder(const struct tree_t *top);

int main(void) {
	struct tree_t *tree;
	size_t n;
	if (scanf("%zu", &n) != 1) {
		fputs("Invalid amount of nodes. Input one non-negative integer\n",
			  stderr);
		return 1;
	}
	if (!(tree = tree_read(n))) {
		perror("tree_read");
		tree_free(tree);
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

struct tree_t *tree_read(size_t n) { return NULL; }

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
					return -1; // NOTE: This is kinda dumb.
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
	return 0;
}

int tree_print_preorder(const struct tree_t *top) {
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
	fputc('\n', stdout);
	return 0;
}
