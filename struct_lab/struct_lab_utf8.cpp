#include <locale.h>
#include <stdio.h>
#include "toys.h"

int main()
{
	setlocale(LC_ALL, "Russian");

	UserAction action;
	do
	{
		printf("Введите максимальную длинну названия игрушек в каталоге: ");
		int max_len = input_number(1);

		printf("Введите количество игрушек в каталоге: ");
		int n = input_number(1);
		
		Toy* toys = input_toys(n, max_len); // Ввод игрушек
		print_toys(toys, n, max_len); // Вывод всех игрушек
		
		do {
			action = ask_action();
			switch (action) // Выволение действий в зависимости от выбора пользователя
			{
				case FILTER_TOYS: // Получение списка игрушек с заданными параметрами
					{
						//print_filtered_toys(toys, n);
						int filtered_n;
						Toy* filtered_toys = get_filtered_toys(toys, n, &filtered_n);
						print_toys(filtered_toys, filtered_n, max_len);
						free_toys(filtered_toys, filtered_n);
						break;
					}

				case GET_MAX_TOY: // Получение цены самой дорогой игрушки
					print_max_cost(toys, n, max_len);
					break;
			}
		} 
		while (action != INPUT_AGAIN && action != EXIT);

		free_toys(toys, n);
	} 
	while (action != EXIT);
}
/*
20
6
Constructor lego
420
0-9
Constructor metalic
555
9-16
Ball resin
600
3-20
Ball plasic
10
2-10
Cubics plastic
300
5-15
Cubics with letters
42
0-4

1
Constructor

1
Cubics

2
400-500
4

2
0-1000
0

2
0-1000
9
*/
