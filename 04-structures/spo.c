// Problem SPO — iterative preorder
//
// Ваша задача — написать функцию, которая:
//
// Принимает указатель на вершину дерева.
//
// Печатает на stdout её preorder обход.
//
// Функция должна быть итеративной и использовать явный стек.
//
// void print_pre(struct tree_t *top) {
//   // TODO: ваш код здесь
// }
//
// Считайте, что дерево задано следующей структурой
//
// struct tree_t {
//   struct tree_t *left;
//   struct tree_t *right;
//   int data;
// };
//
// Изначально дерево задано в формате: количество вершин + топология + данные,
// где топология это правильное скобочное выражение, но код считывания,
// реконструкции и освобождения дерева уже написан за вас
//
// Отправка должна состоять только из указанной функции (и сколько угодно
// вспомогательных). Писать всю программу с функцией main не надо

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef CONTEST
#include "func.h"
#else
struct tree_t {
	struct tree_t *left;
	struct tree_t *right;
	int data;
};
#endif

struct stack_t {
	struct stack_t *next;
	struct tree_t *data;
};

int stack_push(struct stack_t **ptop, struct tree_t *data) {
	struct stack_t *new_top = calloc(1, sizeof(*new_top));
	if (!new_top)
		return -1;
	new_top->data = data;
	new_top->next = *ptop;
	*ptop = new_top;
	return 0;
}

struct tree_t *stack_pop(struct stack_t **ptop) {
	struct stack_t *new_top = (*ptop)->next;
	struct tree_t *data = (*ptop)->data;
	free(*ptop);
	*ptop = new_top;
	return data;
}

#if 0
void print_pre(struct tree_t *top) {
	struct stack_t *stack = NULL;
	if (stack_push(&stack, top) == -1)
		exit(1);
	while (stack) {
		top = stack_pop(&stack);
		if (!top)
			continue;
		printf("%d ", top->data);
		if (stack_push(&stack, top->right) == -1)
			exit(1);
		if (stack_push(&stack, top->left) == -1)
			exit(1);
	}
	fputc('\n', stdout);
}
#else
void print_pre(struct tree_t *top) {
	struct stack_t *stack;
	if (!top)
		return;
	stack = NULL;
	while (1) {
		printf("%d ", top->data);
		if (top->left) {
			if (top->right)
				if (stack_push(&stack, top->right) == -1)
					exit(1);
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
}
#endif
