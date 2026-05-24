#include <iostream>
#include <cmath>
#include <windows.h>
#include <locale>

using namespace std;

// ===============================
// Налаштування кирилиці
// ===============================

void setupConsole()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF-8");
    system("chcp 65001 > nul");
}

// ===============================
// Службові функції
// ===============================

void clearInput()
{
    cin.clear();
    cin.ignore(10000, '\n');
}

int inputMenuChoice()
{
    int choice;

    while (true)
    {
        cout << "Ваш вибір: ";
        cin >> choice;

        if (cin.fail() || choice < 0 || choice > 3)
        {
            clearInput();
            cout << "Помилка! Введіть число від 0 до 3." << endl;
        }
        else
        {
            return choice;
        }
    }
}

// ===============================
// Завдання 1. Param67
// ===============================

// Структура точки
struct TPoint
{
    double x;
    double y;
};

// Структура трикутника
struct TTriangle
{
    TPoint A;
    TPoint B;
    TPoint C;
};

// Структура для завдання Param67
struct Param67Data
{
    TPoint P;
    TPoint A;
    TPoint B;
    TPoint C;

    double distAB;
    double distAC;
    double distBC;
};

// Довжина відрізка між двома точками
double Leng(TPoint A, TPoint B)
{
    return sqrt((A.x - B.x) * (A.x - B.x) + (A.y - B.y) * (A.y - B.y));
}

// Площа трикутника за формулою Герона
double Area(TTriangle T)
{
    double a = Leng(T.B, T.C);
    double b = Leng(T.A, T.C);
    double c = Leng(T.A, T.B);

    double p = (a + b + c) / 2.0;

    double value = p * (p - a) * (p - b) * (p - c);

    if (value < 0)
    {
        value = 0;
    }

    return sqrt(value);
}

// Відстань від точки P до прямої AB
double Dist(TPoint P, TPoint A, TPoint B)
{
    TTriangle temp;

    temp.A = P;
    temp.B = A;
    temp.C = B;

    double triangleArea = Area(temp);
    double baseLength = Leng(A, B);

    if (baseLength == 0)
    {
        return 0;
    }

    return 2.0 * triangleArea / baseLength;
}

// Обробка структури Param67
void processParam67(Param67Data& data)
{
    data.distAB = Dist(data.P, data.A, data.B);
    data.distAC = Dist(data.P, data.A, data.C);
    data.distBC = Dist(data.P, data.B, data.C);
}

// Введення точки
void inputPoint(TPoint& point, const string& name)
{
    cout << "Введіть координати точки " << name << ":" << endl;

    cout << name << ".x = ";
    cin >> point.x;

    cout << name << ".y = ";
    cin >> point.y;
}

// Завдання Param67
void taskParam67()
{
    Param67Data data;

    cout << endl;
    cout << "Завдання 1. Param67" << endl;
    cout << "Знайти відстані від точки P до прямих AB, AC, BC." << endl;

    inputPoint(data.P, "P");
    inputPoint(data.A, "A");
    inputPoint(data.B, "B");
    inputPoint(data.C, "C");

    processParam67(data);

    cout << endl;
    cout << "Відстань від P до AB = " << data.distAB << endl;
    cout << "Відстань від P до AC = " << data.distAC << endl;
    cout << "Відстань від P до BC = " << data.distBC << endl;
}

// ===============================
// Завдання 2.1. Begin9
// ===============================

// Структура для Begin9
struct Begin9Data
{
    double a;
    double b;
    double result;
};

// Обробка структури Begin9
void processBegin9(Begin9Data& data)
{
    data.result = sqrt(data.a * data.b);
}

// Завдання Begin9
void taskBegin9()
{
    Begin9Data data;

    cout << endl;
    cout << "Завдання 2.1. Begin9" << endl;
    cout << "Дано два невід'ємних числа a і b." << endl;
    cout << "Знайти їх середнє геометричне: sqrt(a * b)." << endl;

    while (true)
    {
        cout << "Введіть a >= 0: ";
        cin >> data.a;

        cout << "Введіть b >= 0: ";
        cin >> data.b;

        if (cin.fail() || data.a < 0 || data.b < 0)
        {
            clearInput();
            cout << "Помилка! Числа повинні бути невід'ємними." << endl;
        }
        else
        {
            break;
        }
    }

    processBegin9(data);

    cout << "Середнє геометричне = " << data.result << endl;
}

// ===============================
// Завдання 2.2. Boolean32
// ===============================

// Структура для Boolean32
struct Boolean32Data
{
    int a;
    int b;
    int c;
    bool result;
};

// Перевірка існування трикутника
bool triangleExists(int a, int b, int c)
{
    return a + b > c &&
           a + c > b &&
           b + c > a;
}

// Обробка структури Boolean32
void processBoolean32(Boolean32Data& data)
{
    int a2 = data.a * data.a;
    int b2 = data.b * data.b;
    int c2 = data.c * data.c;

    data.result = triangleExists(data.a, data.b, data.c) &&
                  (
                      a2 + b2 == c2 ||
                      a2 + c2 == b2 ||
                      b2 + c2 == a2
                  );
}

// Завдання Boolean32
void taskBoolean32()
{
    Boolean32Data data;

    cout << endl;
    cout << "Завдання 2.2. Boolean32" << endl;
    cout << "Перевірити, чи є трикутник зі сторонами a, b, c прямокутним." << endl;

    while (true)
    {
        cout << "Введіть сторону a: ";
        cin >> data.a;

        cout << "Введіть сторону b: ";
        cin >> data.b;

        cout << "Введіть сторону c: ";
        cin >> data.c;

        if (cin.fail() || data.a <= 0 || data.b <= 0 || data.c <= 0)
        {
            clearInput();
            cout << "Помилка! Сторони повинні бути додатними цілими числами." << endl;
        }
        else
        {
            break;
        }
    }

    processBoolean32(data);

    cout << "Результат: ";

    if (data.result)
    {
        cout << "True, трикутник є прямокутним." << endl;
    }
    else
    {
        cout << "False, трикутник не є прямокутним." << endl;
    }
}

// ===============================
// Головне меню
// ===============================

int main()
{
    setupConsole();

    int choice;

    do
    {
        cout << endl;
        cout << "===== Лабораторна робота №10 =====" << endl;
        cout << "Євчук В. В., група 319" << endl;
        cout << "Варіанти: Param67, Begin9, Boolean32" << endl;
        cout << "1 - Завдання 1: Param67" << endl;
        cout << "2 - Завдання 2.1: Begin9" << endl;
        cout << "3 - Завдання 2.2: Boolean32" << endl;
        cout << "0 - Вихід" << endl;

        choice = inputMenuChoice();

        switch (choice)
        {
        case 1:
            taskParam67();
            break;

        case 2:
            taskBegin9();
            break;

        case 3:
            taskBoolean32();
            break;

        case 0:
            cout << "Завершення програми." << endl;
            break;
        }

    } while (choice != 0);

    return 0;
}