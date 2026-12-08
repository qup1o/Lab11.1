// Lab 11.1
// Пошук символів у текстовому файлі
// Варіант 28

// Дано текстовий файл t. Вияснити, чи є в цьому файлі всі букви, що входять
// у слово "while" (оформлено у вигляді функції).

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

bool   FileExists(const string& fname);
string InputFileName(const string& prompt);
char   ToLowerAscii(const char ch);
string UniqueLetters(const string& word);
bool   ContainsAllLetters(const string& fname, const string& word);

int main()
{
    const string word = "while";

    string fname;
    do
    {
        fname = InputFileName("Enter file name: ");
        if (fname.empty())                       // кінець вводу
            return 1;
        if (!FileExists(fname))
            cout << "Error: file \"" << fname << "\" cannot be opened" << endl;
    } while (!FileExists(fname));

    cout << "The file " << (ContainsAllLetters(fname, word) ? "contains" : "does not contain")
        << " all letters of the word \"" << word << "\"" << endl;

    return 0;
}

// перевірка, чи можна відкрити файл для читання
bool FileExists(const string& fname)
{
    ifstream fin(fname);
    return (bool)fin;
}

// введення непорожнього імені файлу (порожній рядок - ознака кінця вводу)
string InputFileName(const string& prompt)
{
    string fname;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, fname))
            return "";
        if (!fname.empty())
            return fname;
        cout << "Error: the file name must not be empty" << endl;
    }
}

// переведення латинської літери у нижній регістр (інші символи не змінюються)
char ToLowerAscii(const char ch)
{
    return (char)tolower((unsigned char)ch);
}

// літери слова без повторень, у нижньому регістрі
string UniqueLetters(const string& word)
{
    string letters = "";
    for (size_t i = 0; i < word.length(); i++)
    {
        const char c = ToLowerAscii(word[i]);
        if (letters.find(c) == string::npos)
            letters += c;
    }
    return letters;
}

// чи є у файлі fname всі букви, що входять у слово word
// (регістр не враховується); якщо файл не відкрито - повертає false
bool ContainsAllLetters(const string& fname, const string& word)
{
    ifstream fin(fname);
    if (!fin)
        return false;

    string rest = UniqueLetters(word);   // літери, яких ще не знайдено у файлі
    char ch;
    while (!rest.empty() && fin.get(ch))     // послідовний пошук у файлі
    {
        const size_t pos = rest.find(ToLowerAscii(ch));
        if (pos != string::npos)
            rest.erase(pos, 1);              // літеру знайдено - викреслюємо
    }
    return rest.empty();
}
