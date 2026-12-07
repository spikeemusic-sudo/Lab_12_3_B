#pragma once

// Перелік спеціальностей студента
enum Specialnist
{
    KOMPYUTERNI_NAUKY,       // Комп'ютерні науки
    INFORMATYKA,             // Інформатика
    MATEMATYKA_TA_EKONOMIKA, // Математика та економіка
    FIZYKA_TA_INFORMATYKA,   // Фізика та інформатика
    TRUDOVE_NAVCHANNYA       // Трудове навчання
};

// Об'єднання для зберігання третьої профільної оцінки залежно від спеціальності
union ThirdGrade
{
    int programming;      // оцінка з програмування (Комп'ютерні науки)
    int numericalMethods; // оцінка з чисельних методів (Інформатика)
    int pedagogy;         // оцінка з педагогіки (інші спеціальності)
};

// Структура запису про студента (Рівень В)
struct Student
{
    char prizv[64];        // прізвище студента
    int kurs;              // курс (ціле число)
    Specialnist spec;      // спеціальність (перелік)
    int physics;           // оцінка з фізики
    int math;              // оцінка з математики
    ThirdGrade thirdGrade; // третя профільна оцінка (об'єднання)
};

// Допоміжна функція отримання третьої профільної оцінки з об'єднання
int GetThirdGradeValue(const Student& s);

// Функція формування бінарного файлу структур Student
void CreateBIN(const char* fname);

// Функція виведення вмісту бінарного файлу на екран у вигляді таблиці з 9 колонок
void PrintBIN(const char* fname);

// Функція фізичного впорядкування бінарного файлу (Варіант 28, п. 1)
void SortBIN(const char* fname);

// Функція побудови індексного файлу впорядкування (Варіант 28, п. 2)
void IndexSort(const char* fname, const char* idxFname);

// Функція виведення записів файлу згідно з індексним файлом
void PrintIndexSorted(const char* fname, const char* idxFname);

// Функція бінарного пошуку у фізично впорядкованому файлі (Варіант 28, п. 3)
int BinSearch(const char* fname, const char* prizv, int kurs, int thirdGrade);

// Функція бінарного пошуку за допомогою індексного файлу (Варіант 28, п. 3)
int BinSearchIndex(const char* fname, const char* idxFname, const char* prizv, int kurs, int thirdGrade);