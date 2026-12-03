#include "pch.h"
#include "CppUnitTest.h"

#include <fstream>
#include <string.h>

#include "../Lab_12_1_CPP/binfile.h"
#include "../Lab_12_1_CPP/binfile.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121CPP
{
    TEST_CLASS(UnitTest121CPP)
    {
    public:

        TEST_METHOD(TestCopyNonDigits)
        {
            // створюємо тестовий файл символів з відомим вмістом
            const char data[] = "a1b22c 3d!";               // 10 символів, 4 цифри
            ofstream f("test_12_1_f.dat", ios::binary);
            f.write(data, sizeof(data) - 1);
            f.close();

            int k = CopyNonDigits("test_12_1_f.dat", "test_12_1_g.dat");
            Assert::AreEqual(6, k);

            // перевіряємо вміст результуючого файлу
            char buf[20] = "";
            ifstream g("test_12_1_g.dat", ios::binary);
            g.read(buf, sizeof(buf));
            int n = (int)g.gcount();
            Assert::AreEqual(6, n);
            Assert::IsTrue(strncmp(buf, "abc d!", 6) == 0);
        }

        TEST_METHOD(TestFileNotFound)
        {
            Assert::AreEqual(-1, CopyNonDigits("no_such_file_12_1.dat", "test_12_1_g.dat"));
        }
    };
}
