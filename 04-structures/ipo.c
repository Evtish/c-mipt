// Problem IPO — preorder traversal
//
// Ваша задача — написать функцию, которая:
//
// Принимает указатель на вершину дерева
//
// Печатает на stdout её preorder обход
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

#include <stdio.h>

#ifdef CONTEST
#include "func.h"
#else
struct tree_t {
	struct tree_t *left;
	struct tree_t *right;
	int data;
};
#endif

void print_pre(struct tree_t *top) {
	if (!top)
		return;
	printf("%d ", top->data);
	print_pre(top->left);
	print_pre(top->right);
}
