// Алимов Андрей Максимович, УИБО-02-25
// Практика 3. Операторы ветвления и циклы.

#include <iostream>
#include <string>
#include <sstream>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Запрашиваем число, пока пользователь не введет его правильно.
bool ReadNumber(const string& message, double& number)
{
    string input;

    while (true)
    {
        cout << message;

        if (!getline(cin, input))
        {
            return false;
        }

        istringstream stream(input);
        char extra;

        if (stream >> number && !(stream >> extra) && isfinite(number))
        {
            return true;
        }

        cout << "Ошибка: введите число (например, 2.5)." << endl;
    }
}

void ShowMenu()
{
    cout << "\nКалькулятор" << endl;
    cout << "1 - Сложение" << endl;
    cout << "2 - Вычитание" << endl;
    cout << "3 - Умножение" << endl;
    cout << "4 - Деление" << endl;
    cout << "5 - Возведение в степень" << endl;
    cout << "6 - Квадратный корень" << endl;
    cout << "7 - Таблица умножения" << endl;
    cout << "0 - Выход" << endl;
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    int choice = -1;
    string input;

    // Меню должно показываться хотя бы один раз.
    do
    {
        ShowMenu();
        cout << "Выберите операцию: ";

        if (!getline(cin, input))
        {
            break;
        }

        istringstream stream(input);
        char extra;

        if (!(stream >> choice) || stream >> extra)
        {
            cout << "Введите целый номер операции." << endl;
            choice = -1;
            continue;
        }

        if (choice == 0)
        {
            break;
        }
        else if (choice < 1 || choice > 7)
        {
            cout << "Такой операции нет." << endl;
            continue;
        }

        double a = 0, b = 0;
        double result = 0;

        if (!ReadNumber("Введите первое число: ", a))
        {
            break;
        }

        // Для корня и таблицы умножения достаточно одного числа.
        if (choice >= 1 && choice <= 5)
        {
            if (!ReadNumber("Введите второе число: ", b))
            {
                break;
            }
        }

        switch (choice)
        {
        case 1:
            result = a + b;
            break;

        case 2:
            result = a - b;
            break;

        case 3:
            result = a * b;
            break;

        case 4:
            if (b == 0)
            {
                cout << "На ноль делить нельзя." << endl;
                continue;
            }

            result = a / b;
            break;

        case 5:
            result = pow(a, b);
            break;

        case 6:
            if (a < 0)
            {
                cout << "Корень из отрицательного числа не определен в вещественных числах." << endl;
                continue;
            }

            result = sqrt(a);
            break;

        case 7:
            // Количество повторений известно заранее, поэтому используем for.
            for (int i = 1; i <= 10; i++)
            {
                cout << a << " * " << i << " = " << a * i << endl;
            }
            continue;
        }

        if (isfinite(result))
        {
            cout << "Результат: " << result << endl;
        }
        else
        {
            cout << "Ошибка: результат не является конечным вещественным числом." << endl;
        }

    } while (choice != 0);

    cout << "Работа калькулятора завершена." << endl;
    return 0;
}
