// Подключение необходимых библиотек
#include <iostream>
#include <vector>
#include <limits>
#ifdef _WIN32
#include <Windows.h>
#endif

// Определение цветов в зависимости от платформы
enum Colors
{
#ifdef _WIN32
	blue = 11,
	red = 04,
	yellow = 14,
	green = 10,
	gray = 7,
	darkGreen = 2,
	purple = 13,
	darkYellow = 06,
	darkBlue = 03,
	invisible = 0,
	white = 15
#else
	blue = 34,
	red = 31,
	yellow = 33,
	green = 32,
	gray = 37,
	darkGreen = 32,
	purple = 35,
	darkYellow = 33,
	darkBlue = 34,
	invisible = 0,
	white = 37
#endif
};

// Объявление функций
// Проверка на корректный ввод
void checkingForCorrectInput(int& number, int min = -2'147'483'646, int max = 2'147'483'647); // 2 147 483 647 - Максимальное значение int

// Изменение цвета консоли
void setColor(int color);

// Отчистка консоли
void clearConsole();

// Вывод вектора любого типа данных
template <typename T>
void printVector(const std::vector<T>& vec);

// Заполнение вектора значениями
void fillingInTheVector(std::vector<int>& vec);

// Слияние двух векторов в один
std::vector<int> mergingVectors(const std::vector<int>& vec1, const std::vector<int>& vec2, int type);

// Функция рекурсивной сортировки слиянием
std::vector<int> mergeSorting(std::vector<int> vec, int type);

// Главная функция
// Тут начинается программа
int main()
{
	// Подключение Русского языка для консоли
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);

	// Запрос размера вектора
	setColor(Colors::blue);
	int vectorSize{};
	std::cout << "Введите размер массива: ";
	// Получение ответа с проверкой
	checkingForCorrectInput(vectorSize);

	// Создаём вектор данной величины
	std::vector<int> vec(vectorSize);

	// Заполнение вектора
	clearConsole(); // Отчистка консоли
	fillingInTheVector(vec);

	// Запрос типа сортировки
	int typeOfSorting{};
	setColor(Colors::yellow);
	std::cout << "Выберете тип сортировки:" << std::endl;
	std::cout << "0 - На убывание\n1 - На возрастание" << std::endl;
	setColor(Colors::blue);
	std::cout << "Ответ: ";
	checkingForCorrectInput(typeOfSorting, 0, 1);
	clearConsole(); // Отчистка консоли

	// Вывод массива до сортировки
	std::cout << "Ваш массив до сортировки: ";
	printVector(vec);

	// Выполняем рекурсивную сортировку слиянием
	vec = mergeSorting(vec, typeOfSorting);

	// Выводим массив после сортировки
	setColor(Colors::purple);
	std::cout << "Ваш массив после сортировки: ";
	printVector(vec);

	// Завершение программы
	return EXIT_SUCCESS;
}

// Реализация ранее объявленных функций
void checkingForCorrectInput(int& number, int min, int max)
{
	// Если пользователь вводит не число, то цикл повторяется
	while ((!(std::cin >> number)) || number > max || number < min)
	{
		// Сброс некорректного ввода
		std::cin.clear();
		std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

		// Уведомляем пользователя о некорректном вводе
		setColor(Colors::red);
		std::cout << "Вы ввели некорректное значение!" << std::endl;
		setColor(Colors::darkGreen);
		std::cout << "Попробуйте ещё раз: ";
	}
}

void setColor(int color)
{
#ifdef _WIN32
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, color);
#else
	std::cout << "\033[" << color << "m";
#endif
}

void clearConsole()
{
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

template <typename T>
void printVector(const std::vector<T>& vec)
{
	for (size_t index{}; index < vec.size(); index++)
	{
		// Выводим элемент
		std::cout << vec[index];

		// Если это не последний элемент, то ставим запятую
		if (index != vec.size() - 1)
		{
			std::cout << ", ";
		}
	}
	// Переходим на новую строку
	std::cout << std::endl;
}

void fillingInTheVector(std::vector<int>& vec)
{
	setColor(Colors::blue);
	std::cout << "Заполните вектор" << std::endl;
	for (size_t index{}; index < vec.size(); index++)
	{
		setColor(Colors::blue);
		std::cout << index + 1 << " элемент = ";
		checkingForCorrectInput(vec[index]);
	}
	clearConsole(); // Отчистка консоли
}

std::vector<int> mergingVectors(const std::vector<int>& vec1, const std::vector<int>& vec2, int type)
{
	// Переменные для отслежки индексов
	size_t index1{}, index2{}, index3{};
	std::vector<int> vec3(vec1.size() + vec2.size());

	// Исполняем цикл пока не переберём все элементы в 2 векторах
	while (index1 < vec1.size() || index2 < vec2.size())
	{
		// Если vec1 закончился
		if (index1 == vec1.size())
		{
			// Добавляем элемент из vec2 и увеличиваем его индекс
			vec3[index3] = vec2[index2];
			index2++;
		}
		// Если vec2 закончился
		else if (index2 == vec2.size())
		{
			// Добавляем элемент из vec1 и увеличиваем его индекс
			vec3[index3] = vec1[index1];
			index1++;
		}
		// Если оба вектора не закончились, то сравниваем их элементы
		else
		{
			// Сравниваем элементы в зависимости от типа сортировки
			if ((vec1[index1] > vec2[index2] && type == 0)
				|| (vec1[index1] < vec2[index2] && type == 1))
			{
				vec3[index3] = vec1[index1];
				index1++;
			}
			else
			{
				vec3[index3] = vec2[index2];
				index2++;
			}
		}
		index3++;
	}

	return vec3;
}

std::vector<int> mergeSorting(std::vector<int> vec, int type)
{
	// Если размер вектора равен 1, то возвращаем этот вектор
	if (vec.size() == 1) { return vec; }

	// Разделяем вектор пополам
	size_t splitIndex = vec.size() / 2; // Индекс разделения
	std::vector<int> left(vec.begin(), vec.begin() + splitIndex);
	std::vector<int> right(vec.begin() + splitIndex, vec.end());

	// Вызываем рекурсию для двух новых векторов
	std::vector<int> leftSorted{ mergeSorting(left, type) };
	std::vector<int> rightSorted{ mergeSorting(right, type) };

	return mergingVectors(leftSorted, rightSorted, type);
}