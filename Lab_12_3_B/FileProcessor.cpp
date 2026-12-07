#define _CRT_SECURE_NO_WARNINGS // Вимикає попередження Visual Studio щодо класичних функцій strcpy/strncpy
#include "FileProcessor.h"
#include <iostream>
#include <fstream>  // Для роботи з файловими потоками (ifstream, ofstream, fstream)
#include <iomanip>  // Для форматування таблиці (setw, left, right)
#include <cstring>  // Для роботи з C-рядками (strcmp, strlen, strcpy, memset)
#include <limits>   // Для numeric_limits при очищенні буфера клавіатури

using namespace std;

// Повертає значення третьої оцінки з об'єднання залежно від того, яка спеціальність у студента
int GetThirdGradeValue(const Student& s)
{
    switch (s.spec)
    {
    case KOMPYUTERNI_NAUKY:
        return s.thirdGrade.programming;
    case INFORMATYKA:
        return s.thirdGrade.numericalMethods;
    default:
        return s.thirdGrade.pedagogy;
    }
}

// Перетворює значення переліку Specialnist у короткий текст для виведення в таблиці
static const char* SpecToStr(Specialnist spec)
{
    switch (spec)
    {
    case KOMPYUTERNI_NAUKY:       return "Komp. nauky";
    case INFORMATYKA:             return "Informatyka";
    case MATEMATYKA_TA_EKONOMIKA: return "Mat. ta ekon.";
    case FIZYKA_TA_INFORMATYKA:   return "Fiz. ta inf.";
    case TRUDOVE_NAVCHANNYA:      return "Trud. navch.";
    default:                      return "Nevidoma";
    }
}

// Безпечне зчитування цілого числа в межах [minVal; maxVal] із захистом від введення літер
static int InputIntRange(const char* prompt, int minVal, int maxVal)
{
    int val;
    while (true)
    {
        cout << prompt;
        // Перевіряємо, чи вдалося зчитати число і чи потрапляє воно в допустимий діапазон
        if (cin >> val && val >= minVal && val <= maxVal)
        {
            // Очищаємо залишок рядка (символ '\n'), щоб наступний cin.getline не зчитав порожній рядок
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cout << "Pomylka vvedennya! Vvedit tsile chyslo vid " << minVal << " do " << maxVal << "." << endl;
        cin.clear(); // Скидаємо прапорець помилки потоку cin (якщо ввели букви)
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Викидаємо некоректні символи з буфера
    }
}

// Створення бінарного файлу та почерговий запис структур Student
void CreateBIN(const char* fname)
{
    // Відкриваємо файл у двійковому режимі (ios::binary) для запису
    ofstream fout(fname, ios::binary);
    if (!fout.is_open())
    {
        cerr << "Pomylka vidkryttya faylu dlya zapysu!" << endl;
        return;
    }

    int n = InputIntRange("Vvedit kilkist studentiv (1..100): ", 1, 100);

    for (int i = 0; i < n; i++)
    {
        Student s;
        // Зануляємо всі байти структури, щоб у бінарному файлі не було випадкового "сміття" в пам'яті
        memset(&s, 0, sizeof(Student));

        cout << "\nStudent #" << (i + 1) << ":" << endl;
        cout << "  Prizvyshche: ";
        cin.getline(s.prizv, sizeof(s.prizv));
        if (strlen(s.prizv) == 0)
        {
            strcpy(s.prizv, "Noname"); // Якщо користувач просто натиснув Enter
        }

        s.kurs = InputIntRange("  Kurs (1..6): ", 1, 6);
        int sp = InputIntRange("  Spetsialnist (0-KN, 1-INF, 2-ME, 3-FI, 4-TN): ", 0, 4);
        s.spec = static_cast<Specialnist>(sp); // Перетворюємо ціле число у тип enum Specialnist

        s.physics = InputIntRange("  Otsinka z fizyky (1..5): ", 1, 5);
        s.math = InputIntRange("  Otsinka z matematyky (1..5): ", 1, 5);

        // Заповнюємо відповідне поле об'єднання thirdGrade залежно від спеціальності
        if (s.spec == KOMPYUTERNI_NAUKY)
        {
            s.thirdGrade.programming = InputIntRange("  Otsinka z prohramuvannya (1..5): ", 1, 5);
        }
        else if (s.spec == INFORMATYKA)
        {
            s.thirdGrade.numericalMethods = InputIntRange("  Otsinka z chyselnykh metodiv (1..5): ", 1, 5);
        }
        else
        {
            s.thirdGrade.pedagogy = InputIntRange("  Otsinka z pedahohiky (1..5): ", 1, 5);
        }

        // Записуємо структуру в файл як набір сирих байтів розміром sizeof(Student)
        fout.write((char*)&s, sizeof(Student));
    }

    fout.close();
}

// Виведення верхньої шапки таблиці з 9 колонок (відповідно до вимог Рівня В)
static void PrintTableHeader()
{
    cout << "=======================================================================================================" << endl;
    cout << "| " << setw(3) << left << "No"
         << " | " << setw(16) << left << "Prizvyshche"
         << " | " << setw(4) << left << "Kurs"
         << " | " << setw(15) << left << "Spetsialnist"
         << " | " << setw(6) << left << "Fizyka"
         << " | " << setw(6) << left << "Matem."
         << " | " << setw(8) << left << "Progr."
         << " | " << setw(9) << left << "Chys.met."
         << " | " << setw(8) << left << "Pedag."
         << " |" << endl;
    cout << "=======================================================================================================" << endl;
}

// Виведення одного рядка таблиці; у колонках двох "чужих" третіх предметів ставимо прочерк "-"
static void PrintStudentRow(int index, const Student& s)
{
    cout << "| " << setw(3) << right << index
         << " | " << setw(16) << left << s.prizv
         << " | " << setw(4) << right << s.kurs
         << " | " << setw(15) << left << SpecToStr(s.spec)
         << " | " << setw(6) << right << s.physics
         << " | " << setw(6) << right << s.math;

    if (s.spec == KOMPYUTERNI_NAUKY)
    {
        cout << " | " << setw(8) << right << s.thirdGrade.programming
             << " | " << setw(9) << right << "-"
             << " | " << setw(8) << right << "-";
    }
    else if (s.spec == INFORMATYKA)
    {
        cout << " | " << setw(8) << right << "-"
             << " | " << setw(9) << right << s.thirdGrade.numericalMethods
             << " | " << setw(8) << right << "-";
    }
    else
    {
        cout << " | " << setw(8) << right << "-"
             << " | " << setw(9) << right << "-"
             << " | " << setw(8) << right << s.thirdGrade.pedagogy;
    }
    cout << " |" << endl;
}

// Послідовне читання структур із бінарного файлу та друк таблиці
void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
    {
        cerr << "Pomylka vidkryttya faylu!" << endl;
        return;
    }

    cout << "\n--- Tablytsya studentiv (fayl: " << fname << ") ---" << endl;
    PrintTableHeader();

    Student s;
    int idx = 1;
    // Цикл працює, поки fin.read успішно зчитує чергові sizeof(Student) байтів (до кінця файлу)
    while (fin.read((char*)&s, sizeof(Student)))
    {
        PrintStudentRow(idx++, s);
    }

    cout << "=======================================================================================================" << endl;
    fin.close();
}

// Правило порівняння двох сусідніх записів для ФІЗИЧНОГО сортування (Варіант 28, п. 1).
// Повертає true, якщо запис 'a' має стояти ПІСЛЯ 'b' (тобто їх треба поміняти місцями):
// 1) курс за зростанням (міняємо, якщо a.kurs > b.kurs);
// 2) якщо курси рівні — 3-тя оцінка за зростанням (міняємо, якщо gA > gB);
// 3) якщо й оцінки рівні — прізвище за СПАДАННЯМ (міняємо, якщо a.prizv < b.prizv за алфавітом).
static bool NeedSwapPhysical(const Student& a, const Student& b)
{
    if (a.kurs != b.kurs)
    {
        return a.kurs > b.kurs;
    }

    int gA = GetThirdGradeValue(a);
    int gB = GetThirdGradeValue(b);
    if (gA != gB)
    {
        return gA > gB;
    }

    return strcmp(a.prizv, b.prizv) < 0;
}

// Фізичне впорядкування (сортування бульбашкою) безпосередньо у файлі на диску, без завантаження у масив
void SortBIN(const char* fname)
{
    // Відкриваємо файл одночасно для читання (ios::in) та перезапису (ios::out) у бінарному режимі
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f.is_open())
    {
        return;
    }

    // Переміщуємо вказівник читання в самий кінець файлу, щоб дізнатися його розмір у байтах
    f.seekg(0, ios::end);
    // Ділимо загальний розмір файлу на розмір однієї структури — отримуємо кількість студентів n
    int n = static_cast<int>(f.tellg() / sizeof(Student));
    if (n <= 1)
    {
        f.close();
        return;
    }

    Student a, b;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            // Ставимо вказівник читання (seekg) на позицію j-го запису від початку файлу
            f.seekg(static_cast<streamoff>(j) * sizeof(Student), ios::beg);
            // Зчитуємо два сусідні записи: j-й у 'a', а (j+1)-й автоматично у 'b'
            f.read((char*)&a, sizeof(Student));
            f.read((char*)&b, sizeof(Student));

            if (NeedSwapPhysical(a, b))
            {
                // Повертаємо вказівник запису (seekp) назад на позицію j-го запису
                f.seekp(static_cast<streamoff>(j) * sizeof(Student), ios::beg);
                // Перезаписуємо їх у зворотному порядку: спочатку 'b', потім 'a'
                f.write((char*)&b, sizeof(Student));
                f.write((char*)&a, sizeof(Student));
            }
        }
    }

    f.close();
}

// Правило порівняння для ІНДЕКСНОГО сортування (Варіант 28, п. 2):
// 1) курс за зростанням;
// 2) 3-тя оцінка за зростанням;
// 3) прізвище за ЗРОСТАННЯМ — в алфавітному порядку (міняємо, якщо strcmp > 0).
static bool NeedSwapIndex(const Student& a, const Student& b)
{
    if (a.kurs != b.kurs)
    {
        return a.kurs > b.kurs;
    }

    int gA = GetThirdGradeValue(a);
    int gB = GetThirdGradeValue(b);
    if (gA != gB)
    {
        return gA > gB;
    }

    return strcmp(a.prizv, b.prizv) > 0;
}

// Створює індексний файл (набір цілих чисел int — номерів записів), не змінюючи сам файл студентів
void IndexSort(const char* fname, const char* idxFname)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
    {
        return;
    }

    // Визначаємо кількість записів n в основному файлі
    fin.seekg(0, ios::end);
    int n = static_cast<int>(fin.tellg() / sizeof(Student));

    // Створюємо/очищуємо (ios::trunc) індексний файл для читання та запису
    fstream fidx(idxFname, ios::binary | ios::in | ios::out | ios::trunc);
    if (!fidx.is_open())
    {
        fin.close();
        return;
    }

    // Спочатку заповнюємо індексний файл початковими номерами записів: 0, 1, 2, ..., n-1
    for (int i = 0; i < n; i++)
    {
        fidx.write((char*)&i, sizeof(int));
    }

    if (n <= 1)
    {
        fin.close();
        fidx.close();
        return;
    }

    int idxA = 0, idxB = 0;
    Student a, b;

    // Сортуємо індекси у файлі fidx, підглядаючи реальні дані студентів у файлі fin
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            // Зчитуємо два сусідні індекси з індексного файлу
            fidx.seekg(static_cast<streamoff>(j) * sizeof(int), ios::beg);
            fidx.read((char*)&idxA, sizeof(int));
            fidx.read((char*)&idxB, sizeof(int));

            // За цими індексами дістаємо відповідні структури студентів із основного файлу
            fin.seekg(static_cast<streamoff>(idxA) * sizeof(Student), ios::beg);
            fin.read((char*)&a, sizeof(Student));

            fin.seekg(static_cast<streamoff>(idxB) * sizeof(Student), ios::beg);
            fin.read((char*)&b, sizeof(Student));

            // Якщо студенти стоять у неправильному порядку — міняємо місцями тільки їхні ІНДЕКСИ у fidx
            if (NeedSwapIndex(a, b))
            {
                fidx.seekp(static_cast<streamoff>(j) * sizeof(int), ios::beg);
                fidx.write((char*)&idxB, sizeof(int));
                fidx.write((char*)&idxA, sizeof(int));
            }
        }
    }

    fin.close();
    fidx.close();
}

// Виводить таблицю студентів у порядку, записаному в індексному файлі
void PrintIndexSorted(const char* fname, const char* idxFname)
{
    ifstream fin(fname, ios::binary);
    ifstream fidx(idxFname, ios::binary);
    if (!fin.is_open() || !fidx.is_open())
    {
        cerr << "Pomylka vidkryttya faylu danykh abo indeksnoho faylu!" << endl;
        return;
    }

    cout << "\n--- Indeksno vporyadkovana tablytsya studentiv ---" << endl;
    PrintTableHeader();

    int recIdx = 0;
    int rowNo = 1;
    Student s;

    // Читаємо черговий номер запису recIdx з індексного файлу
    while (fidx.read((char*)&recIdx, sizeof(int)))
    {
        // Перестрибуємо в основному файлі одразу на позицію recIdx і читаємо студента
        fin.seekg(static_cast<streamoff>(recIdx) * sizeof(Student), ios::beg);
        if (fin.read((char*)&s, sizeof(Student)))
        {
            PrintStudentRow(rowNo++, s);
        }
    }

    cout << "=======================================================================================================" << endl;
    fin.close();
    fidx.close();
}

// Бінарний пошук у ФІЗИЧНО впорядкованому файлі (діленням відрізка пошуку [L; R] навпіл)
int BinSearch(const char* fname, const char* prizv, int kurs, int thirdGrade)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
    {
        return -1;
    }

    fin.seekg(0, ios::end);
    int n = static_cast<int>(fin.tellg() / sizeof(Student));
    if (n <= 0)
    {
        fin.close();
        return -1;
    }

    int L = 0;     // Ліва межа пошуку (перший запис)
    int R = n - 1; // Права межа пошуку (останній запис)
    Student s;

    while (L <= R)
    {
        int m = L + (R - L) / 2; // Індекс середнього запису (без ризику переповнення int)
        fin.seekg(static_cast<streamoff>(m) * sizeof(Student), ios::beg);
        fin.read((char*)&s, sizeof(Student));

        int g = GetThirdGradeValue(s);
        int cmp = strcmp(s.prizv, prizv); // 0 — прізвища збігаються, >0 — s.prizv пізніше за алфавітом, <0 — раніше

        // Якщо збіглися всі три ключі пошуку (курс, 3-тя оцінка та прізвище)
        if (s.kurs == kurs && g == thirdGrade && cmp == 0)
        {
            fin.close();
            return m; // Повертаємо знайдену позицію у файлі
        }

        // Перевіряємо, чи середній елемент 's' стоїть ЛІВІШЕ (раніше) за шуканого студента
        // у фізично відсортованому файлі (де курс ↑, 3-тя оцінка ↑, прізвище ↓):
        if (s.kurs < kurs ||
            (s.kurs == kurs && g < thirdGrade) ||
            (s.kurs == kurs && g == thirdGrade && cmp > 0)) // cmp > 0 означає s.prizv > prizv, а прізвища йдуть за спаданням!
        {
            L = m + 1; // Відкидаємо ліву половину, шукаємо праворуч
        }
        else
        {
            R = m - 1; // Відкидаємо праву половину, шукаємо ліворуч
        }
    }

    fin.close();
    return -1; // Студента не знайдено
}

// Бінарний пошук за допомогою ІНДЕКСНОГО файлу (сам основний файл може бути невідсортованим)
int BinSearchIndex(const char* fname, const char* idxFname, const char* prizv, int kurs, int thirdGrade)
{
    ifstream fin(fname, ios::binary);
    ifstream fidx(idxFname, ios::binary);
    if (!fin.is_open() || !fidx.is_open())
    {
        return -1;
    }

    fidx.seekg(0, ios::end);
    int n = static_cast<int>(fidx.tellg() / sizeof(int));
    if (n <= 0)
    {
        fin.close();
        fidx.close();
        return -1;
    }

    int L = 0;
    int R = n - 1;
    int recIdx = 0; // Реальний номер запису в основному файлі, прочитаний з індексного файлу
    Student s;

    while (L <= R)
    {
        int m = L + (R - L) / 2; // Середина в індексному файлі
        fidx.seekg(static_cast<streamoff>(m) * sizeof(int), ios::beg);
        fidx.read((char*)&recIdx, sizeof(int));

        // Дістаємо студента з основного файлу за знайденим індексом recIdx
        fin.seekg(static_cast<streamoff>(recIdx) * sizeof(Student), ios::beg);
        fin.read((char*)&s, sizeof(Student));

        int g = GetThirdGradeValue(s);
        int cmp = strcmp(s.prizv, prizv);

        if (s.kurs == kurs && g == thirdGrade && cmp == 0)
        {
            fin.close();
            fidx.close();
            return recIdx; // Повертаємо позицію запису саме в ОСНОВНОМУ файлі
        }

        // У індексному файлі прізвища впорядковані за ЗРОСТАННЯМ, тому тут умова cmp < 0
        if (s.kurs < kurs ||
            (s.kurs == kurs && g < thirdGrade) ||
            (s.kurs == kurs && g == thirdGrade && cmp < 0))
        {
            L = m + 1;
        }
        else
        {
            R = m - 1;
        }
    }

    fin.close();
    fidx.close();
    return -1;
}