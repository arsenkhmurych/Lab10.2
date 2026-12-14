// Lab_10_2.cpp
// Лабораторна робота № 10.2
// Впорядкування та бінарний пошук в масиві структур з об'єднаннями
// Варіант 29:
//   1. Фізичне впорядкування: середній бал -> назва спеціальності -> прізвище.
//   2. Індексне впорядкування за тими ж ключами.
//   3. Бінарний пошук студента за прізвищем, спеціальністю та середнім балом.

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ---------- Типи даних ----------

enum Specialty
{
    COMPUTER_SCIENCE,       // Комп'ютерні науки
    INFORMATICS,            // Інформатика
    MATH_ECONOMICS,         // Математика та економіка
    PHYSICS_INFORMATICS,    // Фізика та інформатика
    LABOR_TRAINING          // Трудове навчання
};

const int SPECIALTY_COUNT = 5;
const string specialtyNames[SPECIALTY_COUNT] =
{
    "Комп'ютерні науки       ",
    "Інформатика             ",
    "Математика та економіка ",
    "Фізика та інформатика   ",
    "Трудове навчання        "
};

const string subjectNames[5] =
{
    "фізика", "математика", "програмування", "чисельні методи", "педагогіка"
};

union ThirdGrade
{
    int programming;        // для «Комп'ютерні науки»
    int numericalMethods;   // для «Інформатика»
    int pedagogy;           // для решти спеціальностей
};

struct Student
{
    string surname;
    int course;
    Specialty specialty;
    int physics;
    int math;
    ThirdGrade third;
};

// ---------- Введення з контролем помилок ----------

// Повертає ціле число з діапазону [minValue; maxValue]
int ReadInt(const string& prompt, int minValue, int maxValue)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            exit(1);
        try
        {
            size_t pos = 0;
            int value = stoi(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                pos++;
            if (pos == line.size() && value >= minValue && value <= maxValue)
                return value;
        }
        catch (...) {}
        cout << "Помилка! Введіть ціле число від " << minValue
             << " до " << maxValue << "." << endl;
    }
}

// Повертає дійсне число з діапазону [minValue; maxValue] (дозволено кому або крапку)
double ReadDouble(const string& prompt, double minValue, double maxValue)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            exit(1);
        for (size_t i = 0; i < line.size(); i++)
            if (line[i] == ',')
                line[i] = '.';
        try
        {
            size_t pos = 0;
            double value = stod(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                pos++;
            if (pos == line.size() && value >= minValue && value <= maxValue)
                return value;
        }
        catch (...) {}
        cout << "Помилка! Введіть число від " << minValue
             << " до " << maxValue << "." << endl;
    }
}

// Повертає непорожній рядок
string ReadString(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        string s;
        if (!getline(cin, s))
            exit(1);
        if (!s.empty())
            return s;
        cout << "Помилка! Рядок не може бути порожнім." << endl;
    }
}

// ---------- Робота з третьою оцінкою ----------

// Повертає індекс предмету третьої оцінки (2, 3 або 4)
int ThirdSubjectIndex(Specialty specialty)
{
    switch (specialty)
    {
    case COMPUTER_SCIENCE: return 2;
    case INFORMATICS:      return 3;
    default:               return 4;
    }
}

// Записує третю оцінку у відповідне поле об'єднання
void SetThirdGrade(Student& s, int grade)
{
    switch (s.specialty)
    {
    case COMPUTER_SCIENCE: s.third.programming = grade;      break;
    case INFORMATICS:      s.third.numericalMethods = grade; break;
    default:               s.third.pedagogy = grade;         break;
    }
}

// Повертає третю оцінку з відповідного поля об'єднання
int GetThirdGrade(const Student& s)
{
    switch (s.specialty)
    {
    case COMPUTER_SCIENCE: return s.third.programming;
    case INFORMATICS:      return s.third.numericalMethods;
    default:               return s.third.pedagogy;
    }
}

// ---------- Формування масиву ----------

// Вводить дані одного студента
void InputStudent(Student& s, int number)
{
    cout << "Студент № " << number << ":" << endl;
    s.surname = ReadString("  Прізвище: ");
    s.course = ReadInt("  Курс (1-6): ", 1, 6);

    for (int i = 0; i < SPECIALTY_COUNT; i++)
        cout << "    " << i << " - " << specialtyNames[i] << endl;
    s.specialty = (Specialty)ReadInt("  Спеціальність (0-4): ", 0, SPECIALTY_COUNT - 1);

    s.physics = ReadInt("  Оцінка з фізики (1-5): ", 1, 5);
    s.math = ReadInt("  Оцінка з математики (1-5): ", 1, 5);

    string prompt = "  Оцінка з предмету «" + subjectNames[ThirdSubjectIndex(s.specialty)] + "» (1-5): ";
    SetThirdGrade(s, ReadInt(prompt, 1, 5));
}

// Вводить дані всіх студентів масиву
void InputStudents(Student* students, int n)
{
    for (int i = 0; i < n; i++)
        InputStudent(students[i], i + 1);
}

// ---------- Вивід таблиці ----------

const int COLUMN_COUNT = 10;
const int columnWidths[COLUMN_COUNT] = { 3, 14, 4, 24, 6, 10, 13, 11, 10, 7 };

// Виводить горизонтальну лінію таблиці
void PrintLine()
{
    for (int i = 0; i < COLUMN_COUNT; i++)
        cout << "+" << string(columnWidths[i] + 2, '-');
    cout << "+" << endl;
}

// Виводить одну клітинку таблиці
void PrintCell(const string& text, int width)
{
    cout << "| " << left << setw(width) << text << " ";
}

// Повертає дійсне число як рядок з двома знаками після коми
string FormatAverage(double value)
{
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%.2f", value);
    return buffer;
}

// Повертає середній бал студента
double AverageGrade(const Student& s)
{
    return (s.physics + s.math + GetThirdGrade(s)) / 3.0;
}

// Виводить таблицю студентів.
// Якщо index != nullptr — рядки виводяться в порядку, заданому індексним масивом,
// а в першій клітинці — початковий номер студента у групі.
void PrintTable(const Student* students, int n, const int* index = nullptr)
{
    cout << endl << "                         СПИСОК СТУДЕНТІВ" << endl;
    PrintLine();
    const string header[COLUMN_COUNT] =
    {
        "№  ", "Прізвище      ", "Курс", "Спеціальність           ", "Фізика", "Математика",
        "Програмування", "Чис. методи", "Педагогіка", "Сер.бал"
    };
    for (int i = 0; i < COLUMN_COUNT; i++)
        PrintCell(header[i], columnWidths[i]);
    cout << "|" << endl;
    PrintLine();

    for (int i = 0; i < n; i++)
    {
        int position = (index != nullptr) ? index[i] : i;
        const Student& s = students[position];
        int thirdIndex = ThirdSubjectIndex(s.specialty);

        PrintCell(to_string(position + 1), columnWidths[0]);
        PrintCell(s.surname, columnWidths[1]);
        PrintCell(to_string(s.course), columnWidths[2]);
        PrintCell(specialtyNames[s.specialty], columnWidths[3]);
        PrintCell(to_string(s.physics), columnWidths[4]);
        PrintCell(to_string(s.math), columnWidths[5]);
        PrintCell(thirdIndex == 2 ? to_string(GetThirdGrade(s)) : "", columnWidths[6]);
        PrintCell(thirdIndex == 3 ? to_string(GetThirdGrade(s)) : "", columnWidths[7]);
        PrintCell(thirdIndex == 4 ? to_string(GetThirdGrade(s)) : "", columnWidths[8]);
        PrintCell(FormatAverage(AverageGrade(s)), columnWidths[9]);
        cout << "|" << endl;
    }
    PrintLine();
}

// ---------- Порівняння, впорядкування, пошук ----------

// Повертає середній бал, помножений на 100 і округлений до цілого
// (ключ порівняння: дозволяє порівнювати середні бали без похибок дійсних чисел)
int AverageKey(const Student& s)
{
    int sum = s.physics + s.math + GetThirdGrade(s);
    return (int)lround(sum * 100.0 / 3.0);
}

// Порівнює два набори ключів (середній бал, спеціальність, прізвище).
// Повертає -1, 0 або 1
int CompareKeys(int avg1, Specialty sp1, const string& surname1,
                int avg2, Specialty sp2, const string& surname2)
{
    if (avg1 != avg2)
        return avg1 < avg2 ? -1 : 1;

    int c = specialtyNames[sp1].compare(specialtyNames[sp2]);
    if (c != 0)
        return c < 0 ? -1 : 1;

    c = surname1.compare(surname2);
    if (c != 0)
        return c < 0 ? -1 : 1;

    return 0;
}

// Порівнює двох студентів за ключами впорядкування
int CompareStudents(const Student& a, const Student& b)
{
    return CompareKeys(AverageKey(a), a.specialty, a.surname,
                       AverageKey(b), b.specialty, b.surname);
}

// Фізично впорядковує масив студентів (метод бульбашки)
void PhysicalSort(Student* students, int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (CompareStudents(students[j], students[j + 1]) > 0)
                swap(students[j], students[j + 1]);
}

// Будує індексний масив: index[k] — позиція в students студента,
// який має бути k-м у впорядкованому списку. Сам масив students не змінюється
void BuildIndexArray(const Student* students, int n, int* index)
{
    for (int i = 0; i < n; i++)
        index[i] = i;

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (CompareStudents(students[index[j]], students[index[j + 1]]) > 0)
                swap(index[j], index[j + 1]);
}

// Бінарний пошук студента за ключами (середній бал, спеціальність, прізвище)
// в індексно впорядкованому масиві.
// Повертає позицію в індексному масиві або -1, якщо студента не знайдено
int BinarySearchIndexed(const Student* students, const int* index, int n,
                        int avgKey, Specialty specialty, const string& surname)
{
    int low = 0;
    int high = n - 1;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        const Student& s = students[index[mid]];
        int c = CompareKeys(AverageKey(s), s.specialty, s.surname,
                            avgKey, specialty, surname);
        if (c == 0)
            return mid;
        if (c < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// ---------- Меню ----------

// Виводить меню
void PrintMenu()
{
    cout << endl
         << "================ МЕНЮ ================" << endl
         << " 1 - Ввести масив студентів" << endl
         << " 2 - Вивести таблицю" << endl
         << " 3 - Фізично впорядкувати масив" << endl
         << " 4 - Побудувати індексний масив" << endl
         << " 5 - Вивести таблицю за індексним масивом" << endl
         << " 6 - Бінарний пошук студента" << endl
         << " 0 - Вихід" << endl
         << "======================================" << endl;
}

#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    Student* students = nullptr;
    int* index = nullptr;
    int n = 0;
    bool indexReady = false;

    int choice;
    do
    {
        PrintMenu();
        choice = ReadInt("Ваш вибір: ", 0, 6);

        if (choice >= 2 && n == 0)
        {
            cout << "Спочатку введіть масив (пункт 1)." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
            delete[] students;
            delete[] index;
            n = ReadInt("Кількість студентів (1-100): ", 1, 100);
            students = new Student[n];
            index = new int[n];
            InputStudents(students, n);
            indexReady = false;
            break;

        case 2:
            PrintTable(students, n);
            break;

        case 3:
            PhysicalSort(students, n);
            indexReady = false;     // позиції змінилися — індексний масив застарів
            cout << "Масив фізично впорядковано." << endl;
            PrintTable(students, n);
            break;

        case 4:
            BuildIndexArray(students, n, index);
            indexReady = true;
            cout << "Індексний масив побудовано." << endl;
            break;

        case 5:
            if (!indexReady)
            {
                BuildIndexArray(students, n, index);
                indexReady = true;
            }
            PrintTable(students, n, index);
            break;

        case 6:
        {
            if (!indexReady)
            {
                BuildIndexArray(students, n, index);
                indexReady = true;
            }
            string surname = ReadString("Прізвище: ");
            for (int i = 0; i < SPECIALTY_COUNT; i++)
                cout << "    " << i << " - " << specialtyNames[i] << endl;
            Specialty specialty = (Specialty)ReadInt("Спеціальність (0-4): ", 0, SPECIALTY_COUNT - 1);
            double average = ReadDouble("Середній бал (1-5): ", 1, 5);

            int pos = BinarySearchIndexed(students, index, n,
                                          (int)lround(average * 100), specialty, surname);
            if (pos == -1)
                cout << "Такого студента не знайдено." << endl;
            else
            {
                cout << "Студент навчається на вказаній спеціальності. Інформація:" << endl;
                PrintTable(students, 1, &index[pos]);
            }
            break;
        }
        }
    } while (choice != 0);

    delete[] students;
    delete[] index;
    return 0;
}
#endif
