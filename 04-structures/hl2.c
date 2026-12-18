// Problem HL2 — длина петли в списке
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
// // определяет длину петли в односвязном списке
// // возвращает длину если есть, 0 если петли нет
// int loop_len(struct node_t *top);
//
// Если петля есть, она должна возвращать её длину, если нет -- ноль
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
// Выход: 3
//
// Пример 3
// Входной список: 2 → 4 → 6 → 4 → 6 → ...
// Выход: 2

#ifndef CONTEST
struct node_t {
	struct node_t *next;
	int data;
};
#endif

static int is_power_of_two(int n) { return (n & (n - 1)) == 0; }

#ifdef CONTEST
int loop_len(struct node_t *top) {
#else
int loop_len(const struct node_t *top) {
#endif
	const struct node_t *rabbit, *turtle;
	int i, len;
	if (top && top->next == top)
		return 1;
	rabbit = turtle = top;
	i = len = 0;
	while (top) {
		top = top->next;
		++i;
		++len;
		rabbit = top;
		if (rabbit == turtle)
			return len;
		if (is_power_of_two(i)) {
			turtle = rabbit;
			len = 0;
		}
	}
	return 0;
}

#ifndef CONTEST
int main(void) { return 0; }
#endif
