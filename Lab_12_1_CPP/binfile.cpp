//////////////////////////////////////////////////////////////////////////////
// binfile.cpp
// файл реалізації – функції опрацювання бінарного файлу символів (засоби С++)

#include <iostream>
#include <fstream>
#include <string>

#include "binfile.h"

using namespace std;

void CreateBIN(const char *fname)   // створення файлу символів з введених рядків
{
    ofstream fout(fname, ios::binary);  // відкрили файл для запису
    if (!fout)
    {
        cerr << "Помилка відкриття файлу '" << fname << "'" << endl;
        return;
    }
    char ch;                  // відповідь користувача – чи продовжувати введення
    string s;                 // введений користувачем рядок
    do
    {
        cin.get();            // очищуємо буфер клавіатури – щоб не було символу
        cin.sync();           // "кінець рядка", який залишився після вводу числа
        cout << "введіть рядок: "; getline(cin, s);   // ввели рядок
        for (unsigned i=0; i<s.length(); i++)          // скануємо введений рядок
            fout.write((char*)&s[i], sizeof(s[i]));    // записали символ у файл
        cout << "продовжити? (y/n): "; cin >> ch;
    }
    while (ch == 'y' || ch == 'Y');
    cout << endl;
}

void PrintBIN(const char *fname)    // виведення файлу на екран
{
    ifstream fin(fname, ios::binary);         // відкрили файл для зчитування
    if (!fin)
    {
        cerr << "Помилка відкриття файлу '" << fname << "'" << endl;
        return;
    }
    char c;                                   // прочитаний символ
    while ( fin.read((char*)&c, sizeof(c)) )  // поки можна прочитати символ
    {
        cout << c << endl;                    // виводимо його на екран
    }
    cout << endl;
}

int CopyNonDigits(const char *fname, const char *gname)
{                                            // переписати із файлу f у файл g
                                              // символи, які не є цифрами
    ifstream f(fname, ios::binary);           // відкрили файл для зчитування
    if (!f)
        return -1;
    ofstream g(gname, ios::binary);           // відкрили файл для запису
    if (!g)
        return -1;
    char c;                                   // прочитаний символ
    int k = 0;                                // кількість переписаних символів
    while ( f.read((char*)&c, sizeof(c)) )    // поки можна прочитати символ
    {
        if ( !(c >= '0' && c <= '9') )        // якщо символ не є цифрою
        {
            g.write((char*)&c, sizeof(c));    // записуємо його у файл g
            k++;
        }
    }
    return k;
}
