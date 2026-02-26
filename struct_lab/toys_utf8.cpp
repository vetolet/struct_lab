#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include "toys.h"

#define GREEN  "\033[32m"
#define BLUE   "\033[34m"
#define RESET  "\033[0m"

// Ввод числа, большего min_value
int input_number(int min_value)
{
	int x;
	while (scanf_s("%d", &x) == 0 || x < min_value)
	{
		printf("Число введено неверно (не может содержать буквы и должно быть больше %d!\n", min_value);
		printf("Введите число заново: ");
		fseek(stdin, 0, SEEK_END);
	}
	fseek(stdin, 0, SEEK_END);
	return x;
}

// Ввод строки длинной до max_len
char* input_string(int max_len)
{
	char *s = (char*)calloc(max_len + 1, sizeof(char));
	while (scanf_s("%[^\n]", s, max_len + 1) == 0)
	{
		printf("Строка не может быть длинее %d!\n", max_len);
		printf("Введите еще раз: ");
		fseek(stdin, 0, SEEK_END);
	}
	fseek(stdin, 0, SEEK_END);
	return s;
}

// Ввод целочисленного диапазона
Range input_range()
{
	Range range;
	printf("(формат: от-до): ");
	while (scanf_s("%u-%u", &range.from, &range.to) != 2)
	{
		printf("Диапазон введено неверно!\n");
		printf("Введите диапазон заново (формат: от-до): ");
		fseek(stdin, 0, SEEK_END);
	}
	fseek(stdin, 0, SEEK_END);
	return range;
}

// Выделение памяти под массив игрушек
Toy* allocate_toys(int n)
{
	return (Toy*)calloc(n, sizeof(Toy));
}

// Освобождение памяти, выделенной под массив игрушек
void free_toys(Toy* toys, int n)
{
	for (int i = 0; i < n; i++)
		free(toys[i].name);

	free(toys);
}

// Ввод сведений о игрушках
Toy* input_toys(int n, int max_len)
{
	printf(BLUE "\n");

	Toy *toys = (Toy*)calloc(n, sizeof(Toy));
	for (int i = 0; i < n; i++)
	{
		printf("Введите название игрушки %d: ", i + 1);
		toys[i].name = input_string(max_len);
		printf("Введите стоимость игрушки %d: ", i + 1);
		toys[i].cost = input_number(0);
		printf("Введите возрастное ограничение для игрушки %d ", i + 1);
		toys[i].recomended_age = input_range();
		printf("\n");
	}

	printf(RESET "\n");

	return toys;
}

// Вывод всех игрушек в виде таблицы
void print_toys(Toy* toys, int n, int max_len)
{
	printf(GREEN);
	printf("Игрушки:\n");
	printf("%-*s%-8s%-12s%s\n", max_len + 1, "Название", "Цена", "Возраст от", "Возраст до");
	for (int i = 0; i < n; i++)
		printf("%-*s%-8d%-12d%d\n", max_len + 1, toys[i].name, toys[i].cost, toys[i].recomended_age.from, toys[i].recomended_age.to);

	printf(RESET "\n");
}

/*
// Вывод игрушек, цена которых в диапазоне cost с возрастным ограничением age
void print_filtered_toys(Toy* all_toys, int n)
{
	printf("Получение игрушек с выбранными параметрами\n");
	Toy** filtered_toys = (Toy**)calloc(n, sizeof(Toy*));

	printf("Введите диапазон цен для искомых игрушек ");
	Range cost = input_range();
	
	printf("Введите возрастое ограничение для искомых игрушек: ");
	int age = input_number(0);

	int toys_found = 0;
	for (int i = 0; i < n; i++)
		if (is_in_range(cost, all_toys[i].cost) && is_in_range(all_toys[i].recomended_age, age))
			filtered_toys[toys_found++] = &all_toys[i];
	
	printf(GREEN);
	if (toys_found > 0)
	{
		printf("Все игрушки с ценой от %d до %d для детей %d лет:\n", cost.from, cost.to, age);
		for (int i = 0; i < toys_found; i++)
			printf("%s\n", filtered_toys[i]->name);
	}
	else 
		printf("Ни одной игрушки с ценой от %d до %d для детей %d лет не найдено :(\n", cost.from, cost.to, age);
	
	printf(RESET);
	free(filtered_toys);
}*/

// Возвращение игрушек, с ценой введённом диапазоне и введённым возрастным ограничением
Toy* get_filtered_toys(Toy* all_toys, int n, int *toys_found)
{
	printf("Получение игрушек с выбранными параметрами\n");
	Toy* filtered_toys = allocate_toys(n);

	printf("Введите диапазон цен для искомых игрушек ");
	Range cost = input_range();

	printf("Введите возрастое ограничение для искомых игрушек: ");
	int age = input_number(0);

	*toys_found = 0; // Количество найденых игрушек
	for (int i = 0; i < n; i++)
		if (is_in_range(cost, all_toys[i].cost) && is_in_range(all_toys[i].recomended_age, age))
		{
			int len = strlen(all_toys[i].name) + 1;
			filtered_toys[*toys_found].name = (char*)calloc(sizeof(char), len);

			strcpy_s(filtered_toys[*toys_found].name, len, all_toys[i].name);
			
			filtered_toys[*toys_found].cost = all_toys[i].cost;
			filtered_toys[*toys_found].recomended_age = all_toys[i].recomended_age;
			
			(*toys_found)++;
		}

	return (Toy*)realloc(filtered_toys, sizeof(Toy) * (*toys_found));
}

// Вывод цены самой дорогой игрушки с filter в названии
void print_max_cost(Toy* toys, int n, int max_len)
{
	printf("Вывести цену самой дорогой игрушки в названии которой есть (ввести строку): ");
	char* filter = input_string(max_len);

	int max_cost = -1;
	for (int i = 0; i < n; i++)
		if (strstr(toys[i].name, filter) != NULL)
			if (max_cost < toys[i].cost)
				max_cost = toys[i].cost;

	printf(GREEN);
	if (max_cost == -1)
		printf("Не найдено игрушек с %s в названии :(\n", filter);
	else
		printf("Цена самой дорогой игрушки %s: %d\n", filter, max_cost);

	printf(RESET);
	free(filter);
}

// Проверка входит ли число x в диапазон range
bool is_in_range(Range range, int x) 
{
	return range.from <= x && x <= range.to;
}

// Спрашивает пользователя о действии
UserAction ask_action()
{
	printf("\nЧто вы хотите сделать?\n");
	printf("\t%d - Ввод игрушек заново\n", INPUT_AGAIN);
	printf("\t%d - Получение самой дорогой игрушки\n", GET_MAX_TOY);
	printf("\t%d - Получение игрушек с выбранными параметрами\n", FILTER_TOYS);
	printf("\t%d - Выход из программы\n", EXIT);

	int answer = -1;
	do
	{
		printf("Действие (от %d до %d): ", INPUT_AGAIN, EXIT);
		scanf_s("%d", &answer);
		fseek(stdin, 0, SEEK_END);
	} 
	while (answer < INPUT_AGAIN || answer > EXIT);

	printf("\n");

	return (UserAction)answer;
}
