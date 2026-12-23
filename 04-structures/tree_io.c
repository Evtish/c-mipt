#include <assert.h>
#include <errno.h>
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

unsigned char *tree_read_topology(size_t n); // n - doubled amount of tree nodes
struct tree_t *tree_read_data(
	size_t n,
	const unsigned char *topology); // n - doubled amount of tree nodes
int tree_free(struct tree_t *top);
int tree_print_preorder(const struct tree_t *top);

int main(void) {
	size_t n, topology_n;
	unsigned char *topology;
	struct tree_t *tree;
	if (scanf("%zu", &n) != 1) {
		fputs("Invalid amount of nodes. Input one non-negative integer\n",
			  stderr);
		return 1;
	}
	topology_n = 2 * n;
	if (!(topology = tree_read_topology(topology_n)) && topology_n > 0) {
		if (errno)
			perror("tree_read_topology");
		else
			fputs("Invalid tree topology. Correct input can contain only ones "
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
			else // It means on the previous step we completed the left subtree.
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
					return -1; // NOTE: Is it kinda dumb to return an error in a
							   // function that is called on other errors?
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
