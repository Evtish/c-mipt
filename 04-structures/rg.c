// Problem RG — период генератора
//
// Заранее задан (определять его не надо) генератор f(x)
//
// typedef int (*generator_t)(int);
//
// Вам необходимо написать функцию с заранее заданной сигнатурой
//
// // определяет длину петли в генераторе
// unsigned cycle_len(generator_t gen);
//
// Генератор считает с нуля и в следующий раз принимает результат предыдущего
// вызова
//
// Вы можете быть уверены, что петля есть. Функция должна возвращать её длину
//
// В посылке должна быть только указанная функция, отправлять функцию main не
// нужно
//
// Пример 1
// Входная функция: f(x) = (x + 2) % 5
// Генерируемая последовательность: 0, 2, 4, 1, 3, 0, 2, ...
// Выход: 5
//
// Пример 2
// Входная функция: f(x) = (x + 2) % 5 + 1
// Генерируемая последовательность: 0, 3, 1, 4, 2, 5, 3, 1, 4 ...
// Выход: 5
//
// Пример 3
// Входная функция: f(x) = (x + 2) % 5 + 3
// Генерируемая последовательность: 0, 5, 5, 5, 5, ...
// Выход: 1
//
// Пример 4
// Входная функция: f(x) = (3 * x + 2) % 5 + 4
// Генерируемая последовательность: 0, 6, 4, 8, 5, 6 ...
// Выход: 4

#ifndef CONTEST
#include <stdio.h>

typedef int (*generator_t)(int);
#endif

static int is_power_of_two(int n) { return (n & (n - 1)) == 0; }

// TODO: Figure out that thing about two iterations
#ifdef CONTEST
unsigned cycle_len(generator_t gen) {
#else
unsigned int cycle_len(const generator_t gen) {
#endif
	int rabbit = gen(0), turtle = rabbit;
	int len = 0;
	for (int i = 1;; ++i) {
		++len;
		rabbit = gen(rabbit);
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
static int gen(int x) { return (3 * x + 2) % 5 + 4; }

int main(void) {
	printf("%d\n", cycle_len(gen));
	return 0;
}
#endif
