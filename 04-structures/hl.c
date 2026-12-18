// Problem HL — петля в списке
//
// Заранее задан (определять его не надо) тип структуры
//
// struct node_t {
//   struct node_t *next;
//   int data;
// };
//
// Вам необходимо написать функцию с заранее заданной сигнатурой
//
// // определяет есть ли петля в односвязном списке
// // возвращает 0 если нет и 1 если есть
// int list_is_a_loop(struct node_t *top);
//
// В посылке должна быть только указанная функция, отправлять функцию main не
// нужно
//
// Пример 1
// Входной список: 2 → 4 → 6 → 1
// Выход: 0
//
// Пример 2
// Входной список: 2 → 4 → 6 → 2 → 4 → 6 → ...
// Выход: 1
//
// Пример 3
// Входной список: 2 → 4 → 6 → 4 → 6 → ...
// Выход: 1
//
// Пример 4
// Входной список: 2 → 4 → 6 → 6 → 6 → ...
// Выход: 1

#include <stddef.h>

#ifndef CONTEST
struct node_t {
	struct node_t *next;
	int data;
};
#endif

static int is_power_of_two(size_t n) { return (n & (n - 1)) == 0; }

#ifdef CONTEST
static int list_is_a_loop(struct node_t *top) {
#else
static int list_is_a_loop(const struct node_t *top) {
#endif
	const struct node_t *rabbit = top, *turtle = top;
	size_t i = 0;
	while (top) {
		top = top->next;
		++i;
		rabbit = top;
		if (rabbit == turtle)
			return 1;
		if (is_power_of_two(i))
			turtle = rabbit;
	}
	return 0;
}

#ifndef CONTEST
int main(void) { return 0; }
#endif
