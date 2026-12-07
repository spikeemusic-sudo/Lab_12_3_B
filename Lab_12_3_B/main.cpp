// Lab_12_3_B.cpp
// Фащевський Богдан
// Лабораторна робота № 12.3 В
// Варіант 28
// Впорядкування та бінарний пошук у бінарному файлі (структури з об'єднаннями)

#include <iostream>
#include <limits>
#include "FileProcessor.h"

using namespace std;

int main()
{
    char fname[100];    // Буфер для імені основного бінарного файлу
    char idxFname[100]; // Буфер для імені індексного файлу

    // Імена файлів вводяться з клавіатури (вимога методички)
    cout << "Vvedit imya binarnoho faylu studentiv (napryklad, students.dat): ";
    cin.getline(fname, sizeof(fname));

    cout << "Vvedit imya indeksnoho faylu (napryklad, students.idx): ";
    cin.getline(idxFname, sizeof(idxFname));

    int menuItem = -1;
    do
    {
        cout << "\n================ MENYU ================" << endl;
        cout << "1 - Sformuvaty binarniy fayl" << endl;
        cout << "2 - Vyvesty tablytsyu z binarnoho faylu" << endl;
        cout << "3 - Fizychne vporyadkuvannya faylu (kurs, 3-tya otsinka, prizvyshche spad.)" << endl;
        cout << "4 - Indeksne vporyadkuvannya faylu (kurs, 3-tya otsinka, prizvyshche zrost.)" << endl;
        cout << "5 - Vyvesty indeksno vporyadkovanu tablytsyu" << endl;
        cout << "6 - Binarniy poshuk u fizychno vporyadkovanomu fayli" << endl;
        cout << "7 - Binarniy poshuk za indeksnym faylom" << endl;
        cout << "0 - Vykhid" << endl;
        cout << "Vash vybir: ";

        // Перевірка на випадок, якщо користувач ввів не цифру, а текст
        if (!(cin >> menuItem))
        {
            cout << "Pomylka vvedennya! Vvedit tsyfru vid 0 do 7." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            menuItem = -1;
            continue;
        }
        // Прибираємо символ переносу рядка після числа, щоб не заважав наступному cin.getline
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (menuItem)
        {
        case 1:
            CreateBIN(fname);
            break;
        case 2:
            PrintBIN(fname);
            break;
        case 3:
            SortBIN(fname);
            cout << "Fayl fizychno vporyadkovano." << endl;
            break;
        case 4:
            IndexSort(fname, idxFname);
            cout << "Indeksnyy fayl sformovano." << endl;
            break;
        case 5:
            PrintIndexSorted(fname, idxFname);
            break;
        case 6: // Бінарний пошук у фізично відсортованому файлі
        {
            char searchPrizv[64];
            int searchKurs = 0, searchGrade = 0;

            cout << "Vvedit prizvyshche studenta: ";
            cin.getline(searchPrizv, sizeof(searchPrizv));

            cout << "Vvedit kurs (1..6): ";
            while (!(cin >> searchKurs) || searchKurs < 1 || searchKurs > 6)
            {
                cout << "Pomylka! Vvedit kurs (1..6): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cout << "Vvedit otsinku z tretyoho predmeta (1..5): ";
            while (!(cin >> searchGrade) || searchGrade < 1 || searchGrade > 5)
            {
                cout << "Pomylka! Vvedit otsinku (1..5): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            int pos = BinSearch(fname, searchPrizv, searchKurs, searchGrade);
            if (pos != -1)
            {
                // Додаємо 1, щоб показати номер рядка у таблиці (1, 2, 3...), а не індекс з нуля
                cout << "Studenta znaydeno! Pozitsiya zapysu u fayli: " << (pos + 1) << endl;
            }
            else
            {
                cout << "Studenta iz zadanymy danymy ne znaydeno." << endl;
            }
            break;
        }
        case 7: // Бінарний пошук через індексний файл
        {
            char searchPrizv[64];
            int searchKurs = 0, searchGrade = 0;

            cout << "Vvedit prizvyshche studenta: ";
            cin.getline(searchPrizv, sizeof(searchPrizv));

            cout << "Vvedit kurs (1..6): ";
            while (!(cin >> searchKurs) || searchKurs < 1 || searchKurs > 6)
            {
                cout << "Pomylka! Vvedit kurs (1..6): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cout << "Vvedit otsinku z tretyoho predmeta (1..5): ";
            while (!(cin >> searchGrade) || searchGrade < 1 || searchGrade > 5)
            {
                cout << "Pomylka! Vvedit otsinku (1..5): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            int pos = BinSearchIndex(fname, idxFname, searchPrizv, searchKurs, searchGrade);
            if (pos != -1)
            {
                cout << "Studenta znaydeno za indeksnym faylom! Nomer zapysu v osnovnomu fayli: " << (pos + 1) << endl;
            }
            else
            {
                cout << "Studenta iz zadanymy danymy ne znaydeno." << endl;
            }
            break;
        }
        case 0:
            cout << "Zavershennya roboty prohramy." << endl;
            break;
        default:
            cout << "Nevirnyy punkt menyu! Oberit vid 0 do 7." << endl;
        }
    } while (menuItem != 0);

    return 0;
}