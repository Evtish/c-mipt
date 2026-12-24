#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct tree_t {
	struct tree_t *left, *right;
#if 0
	size_t width, height; // TODO.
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

size_t tree_get_topology_n(size_t n);
unsigned char *tree_read_topology(size_t n); // n - doubled amount of tree nodes
struct tree_t *tree_read_data(
	size_t n,
	const unsigned char *topology); // n - doubled amount of tree nodes
int tree_free(struct tree_t *top);
int tree_print_preorder(struct tree_t *top);
int tree_print_inorder(struct tree_t *top);
int tree_print_postorder(struct tree_t *top);

int main(void) {
	size_t n, topology_n;
	unsigned char *topology;
	struct tree_t *tree;
	if (scanf("%zu", &n) != 1) {
		fputs("Invalid amount of nodes. Input one non-negative integer\n",
			  stderr);
		return 1;
	}
	if (!(topology_n = tree_get_topology_n(n)) && n > 0) {
		fputs("Amount of nodes is too big. Length of topology will overflow\n",
			  stderr);
		return -1;
	}
	if (!(topology = tree_read_topology(topology_n)) && topology_n > 0) {
		if (errno)
			perror("tree_read_topology");
		else
			fputs("Invalid tree topology. Correct input can contain only "
				  "ones "
				  "and zeros separated by spaces. Each bracket has to be "
				  "closed\n",
				  stderr);
		return 1;
	}
	if (!(tree = tree_read_data(topology_n, topology)) && topology_n > 0) {
		if (errno)
			perror("tree_read_data");
		else
			fprintf(stderr, "Invalid tree data. Input %zu integer(s)\n", n);
		free(topology);
		return 1;
	}
	if (tree_print_preorder(tree) == -1) {
		perror("tree_print_preorder");
		free(topology);
		tree_free(tree);
		return 1;
	}
	if (tree_print_inorder(tree) == -1) {
		perror("tree_print_inorder");
		free(topology);
		tree_free(tree);
		return 1;
	}
	if (tree_print_postorder(tree) == -1) {
		perror("tree_print_postorder");
		free(topology);
		tree_free(tree);
		return 1;
	}
	free(topology);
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

size_t tree_get_topology_n(size_t n) {
	if (n > SIZE_MAX / 2)
		return 0;
	return 2 * n;
}

unsigned char *tree_read_topology(size_t n) {
	size_t acc;
	unsigned char *topology = calloc(n, sizeof(*topology));
	if (!topology)
		return NULL;
	acc = 0;
	for (size_t i = 0; i < n; ++i) {
		if (scanf("%hhu", &topology[i]) != 1) {
			free(topology);
			return NULL;
		}
		if (topology[i] == 1)
			++acc;
		else if (topology[i] == 0) {
			if (acc <= 0) {
				free(topology);
				return NULL;
			}
			--acc;
		} else {
			free(topology);
			return NULL;
		}
	}
	if (acc != 0) {
		free(topology);
		return NULL;
	}
	return topology;
}

struct tree_t *tree_read_data(size_t n, const unsigned char *topology) {
	int errsv = 0;
	struct stack_t *stack = NULL;
	struct tree_t *top = NULL, *node = NULL;
	for (size_t i = 0; i < n; ++i) {
		if (!topology[i]) {
			assert(stack);
			if (i >= n - 1 || !topology[i + 1]) {
				stack_remove(&stack);
			}
			while (stack) {
				assert(stack->data);
				if (!stack->data->right)
					break;
				stack_remove(&stack);
			}
			continue;
		}
		node = calloc(1, sizeof(*node));
		if (!node) {
			errsv = errno;
			stack_free(&stack);
			tree_free(top);
			errno = errsv;
			return NULL;
		}
		if (!top)
			top = node;
		if (scanf("%d", &(node->data)) != 1) {
			stack_free(&stack);
			tree_free(top);
			return NULL;
		}
		if (node != top) {
			assert(stack);
			assert(i > 0);
			if (topology[i - 1])
				stack->data->left = node;
			else // It means on the previous step we completed the left
				 // subtree.
				stack->data->right = node;
		}
		if (stack_push(&stack, node) == -1) {
			stack_free(&stack);
			tree_free(top);
			return NULL;
		}
	}
	assert(!stack);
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
int tree_print_preorder(struct tree_t *top) {
	struct stack_t *stack;
	if (!top)
		return 0;
	stack = NULL;
	if (stack_push(&stack, top) == -1)
		return -1;
	while (stack) {
		top = stack_pop(&stack);
		if (!top)
			continue;
		printf("%d ", top->data);
		if (stack_push(&stack, top->right) == -1) {
			stack_free(&stack);
			return -1;
		}
		if (stack_push(&stack, top->left) == -1) {
			stack_free(&stack);
			return -1;
		}
	}
	assert(!stack);
	fputc('\n', stdout);
	return 0;
}
#else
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
#endif

// TODO: Morris traversal algorithm.
int tree_print_inorder(struct tree_t *top) {
	struct stack_t *stack;
	if (!top)
		return 0;
	stack = NULL;
	while (stack || top) {
		while (top) {
			if (stack_push(&stack, top) == -1) {
				stack_free(&stack);
				return -1;
			}
			top = top->left;
		}
		top = stack_pop(&stack);
		assert(top);
		printf("%d ", top->data);
		top = top->right;
	}
	assert(!stack);
	fputc('\n', stdout);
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
