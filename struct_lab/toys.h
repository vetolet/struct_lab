// Хранит целочисленный диапазон
struct Range
{
	int from;
	int to;
};

// Хранит сведения о игрушке
struct Toy
{
	char *name;           // Название игрушки, строка
	int cost;             // Стоимость игрушки
	Range recomended_age; // Возрастное ограничение
};

// Действия, которые может сделать пользователь
enum UserAction
{
	INPUT_AGAIN,
	GET_MAX_TOY,
	FILTER_TOYS,
	EXIT,
};

Toy* allocate_toys(int n);            // Выделение памяти под массив игрушек
void free_toys(Toy* toys, int n);     // Освобождение памяти, выделенной под массив игрушек

int input_number(int min_value);      // Ввод числа, большего min_value
char* input_string(int max_len);      // Ввод строки длинной до max_len
Range input_range();                  // Ввод целочисленного диапазона
Toy* input_toys(int n, int max_len);  // Ввод сведений о игрушках

void print_toys(Toy* toys, int n, int max_len);     // Вывод игрушек в виде таблицы
//void print_filtered_toys(Toy* all_toys, int n);   // Вывод игрушек, цена которых в введённом диапазоне с введённым возрастным ограничением
void print_max_cost(Toy* toys, int n, int max_len); // Вывод цены самой дорогой игрушки с введённым 

Toy* get_filtered_toys(Toy* all_toys, int n, int *toys_found); // Возвр. игрушек, с ценой введённом диапазоне и введённым возрастным ограничением

bool is_in_range(Range range, int x);               // Проверка входит ли число x в диапазон range
UserAction ask_action();                            // Спрашивает пользователя о действии
