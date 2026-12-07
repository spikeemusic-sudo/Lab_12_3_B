#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>  // Для функції remove(), яка видаляє тимчасові файли після тестів
#include <cstring>
#include "../Lab_12_3_B/FileProcessor.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab123B
{
	TEST_CLASS(UnitTestLab123B)
	{
	private:
		// Допоміжний метод для швидкого створення тестової структури Student у пам'яті
		static Student MakeStudent(const char* name, int kurs, Specialnist spec, int phys, int math, int third)
		{
			Student s;
			memset(&s, 0, sizeof(Student));
			strncpy_s(s.prizv, name, 63);
			s.kurs = kurs;
			s.spec = spec;
			s.physics = phys;
			s.math = math;
			if (spec == KOMPYUTERNI_NAUKY)
				s.thirdGrade.programming = third;
			else if (spec == INFORMATYKA)
				s.thirdGrade.numericalMethods = third;
			else
				s.thirdGrade.pedagogy = third;
			return s;
		}

		// Допоміжний метод для запису масиву тестових студентів у тимчасовий бінарний файл
		static void WriteTestFile(const char* fname, const Student* arr, int count)
		{
			ofstream fout(fname, ios::binary);
			fout.write(reinterpret_cast<const char*>(arr), sizeof(Student) * count);
			fout.close();
		}

	public:
		// Тест 1: перевіряє фізичне сортування (курс ↑, 3-тя оцінка ↑, прізвище ↓)
		TEST_METHOD(TestPhysicalSortVariant28)
		{
			const char* fname = "test_phys_sort_12_3_b.bin";
			Student data[5] = {
				MakeStudent("Petrenko", 2, KOMPYUTERNI_NAUKY, 5, 4, 5),
				MakeStudent("Andrienko", 1, INFORMATYKA, 4, 4, 4),
				MakeStudent("Boyko", 2, MATEMATYKA_TA_EKONOMIKA, 3, 5, 5),
				MakeStudent("Koval", 2, FIZYKA_TA_INFORMATYKA, 5, 5, 3),
				MakeStudent("Zubenko", 2, TRUDOVE_NAVCHANNYA, 4, 3, 5)
			};
			WriteTestFile(fname, data, 5);

			SortBIN(fname);

			Student res[5];
			ifstream fin(fname, ios::binary);
			fin.read(reinterpret_cast<char*>(res), sizeof(res));
			fin.close();
			remove(fname); // Видаляємо тимчасовий тестовий файл

			// Очікуваний порядок:
			// 0: Andrienko (1 курс)
			// 1: Koval (2 курс, 3-тя оцінка = 3)
			// 2..4: 2 курс, оцінка = 5, прізвища за спаданням: Zubenko -> Petrenko -> Boyko
			Assert::AreEqual("Andrienko", res[0].prizv);
			Assert::AreEqual("Koval", res[1].prizv);
			Assert::AreEqual("Zubenko", res[2].prizv);
			Assert::AreEqual("Petrenko", res[3].prizv);
			Assert::AreEqual("Boyko", res[4].prizv);
		}

		// Тест 2: перевіряє побудову індексного файлу (курс ↑, 3-тя оцінка ↑, прізвище ↑)
		TEST_METHOD(TestIndexSortVariant28)
		{
			const char* fname = "test_idx_data_12_3_b.bin";
			const char* idxFname = "test_idx_12_3_b.idx";
			Student data[5] = {
				MakeStudent("Petrenko", 2, KOMPYUTERNI_NAUKY, 5, 4, 5),        // індекс 0
				MakeStudent("Andrienko", 1, INFORMATYKA, 4, 4, 4),             // індекс 1
				MakeStudent("Boyko", 2, MATEMATYKA_TA_EKONOMIKA, 3, 5, 5),     // індекс 2
				MakeStudent("Koval", 2, FIZYKA_TA_INFORMATYKA, 5, 5, 3),       // індекс 3
				MakeStudent("Zubenko", 2, TRUDOVE_NAVCHANNYA, 4, 3, 5)         // індекс 4
			};
			WriteTestFile(fname, data, 5);

			IndexSort(fname, idxFname);

			int idx[5] = {};
			ifstream fidx(idxFname, ios::binary);
			fidx.read(reinterpret_cast<char*>(idx), sizeof(idx));
			fidx.close();
			remove(fname);
			remove(idxFname);

			// Очікуваний порядок індексів: 1 (Andrienko), 3 (Koval), 2 (Boyko), 0 (Petrenko), 4 (Zubenko)
			Assert::AreEqual(1, idx[0]);
			Assert::AreEqual(3, idx[1]);
			Assert::AreEqual(2, idx[2]);
			Assert::AreEqual(0, idx[3]);
			Assert::AreEqual(4, idx[4]);
		}

		// Тест 3: перевіряє бінарний пошук у фізично впорядкованому файлі (успішний та неуспішний)
		TEST_METHOD(TestBinSearchPhysical)
		{
			const char* fname = "test_binsearch_phys_12_3_b.bin";
			Student data[4] = {
				MakeStudent("Andrienko", 1, INFORMATYKA, 4, 4, 4),
				MakeStudent("Zubenko", 2, TRUDOVE_NAVCHANNYA, 4, 3, 5),
				MakeStudent("Petrenko", 2, KOMPYUTERNI_NAUKY, 5, 4, 5),
				MakeStudent("Boyko", 2, MATEMATYKA_TA_EKONOMIKA, 3, 5, 5)
			};
			WriteTestFile(fname, data, 4);

			Assert::AreEqual(0, BinSearch(fname, "Andrienko", 1, 4));
			Assert::AreEqual(2, BinSearch(fname, "Petrenko", 2, 5));
			Assert::AreEqual(3, BinSearch(fname, "Boyko", 2, 5));
			Assert::AreEqual(-1, BinSearch(fname, "Petrenko", 2, 4)); // Невірна оцінка
			Assert::AreEqual(-1, BinSearch(fname, "Sydorenko", 2, 5)); // Неіснуюче прізвище

			remove(fname);
		}

		// Тест 4: перевіряє бінарний пошук через індексний файл
		TEST_METHOD(TestBinSearchIndex)
		{
			const char* fname = "test_binsearch_idx_data_12_3_b.bin";
			const char* idxFname = "test_binsearch_idx_12_3_b.idx";
			Student data[4] = {
				MakeStudent("Petrenko", 2, KOMPYUTERNI_NAUKY, 5, 4, 5),    // індекс 0
				MakeStudent("Andrienko", 1, INFORMATYKA, 4, 4, 4),         // індекс 1
				MakeStudent("Boyko", 2, MATEMATYKA_TA_EKONOMIKA, 3, 5, 5), // індекс 2
				MakeStudent("Zubenko", 2, TRUDOVE_NAVCHANNYA, 4, 3, 5)     // індекс 3
			};
			WriteTestFile(fname, data, 4);
			IndexSort(fname, idxFname);

			// Функція має повертати позиції саме у вихідному масиві data (0, 1, 3)
			Assert::AreEqual(0, BinSearchIndex(fname, idxFname, "Petrenko", 2, 5));
			Assert::AreEqual(1, BinSearchIndex(fname, idxFname, "Andrienko", 1, 4));
			Assert::AreEqual(3, BinSearchIndex(fname, idxFname, "Zubenko", 2, 5));
			Assert::AreEqual(-1, BinSearchIndex(fname, idxFname, "Boyko", 1, 5)); // Невірний курс

			remove(fname);
			remove(idxFname);
		}

		// Тест 5: перевіряє граничні випадки — порожній файл та відсутній файл
		TEST_METHOD(TestBinSearchEmptyAndMissingFile)
		{
			const char* emptyFname = "test_empty_12_3_b.bin";
			ofstream fout(emptyFname, ios::binary);
			fout.close();

			Assert::AreEqual(-1, BinSearch(emptyFname, "Petrenko", 2, 5));
			Assert::AreEqual(-1, BinSearch("nonexistent_file_12_3_b.bin", "Petrenko", 2, 5));

			remove(emptyFname);
		}
	};
}