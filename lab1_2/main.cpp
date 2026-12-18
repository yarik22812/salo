#include <iostream>
#include <string>
#include <locale>
#include "modAlphaCipher.h"

using namespace std;

void check(const wstring& Text, const wstring& key, const bool destructCipherText = false)
{
    try {
        wstring cipherText;
        wstring decryptedText;
        modAlphaCipher cipher(key);
        cipherText = cipher.encrypt(Text);
        if (destructCipherText) {
            cipherText.front() = L'а';
        }
        decryptedText = cipher.decrypt(cipherText);
        wcout << L"key=" << key << endl;
        wcout << Text << endl;
        wcout << cipherText << endl;
        wcout << decryptedText << endl;
        if (Text == decryptedText)
            wcout << L"Ok\n";
        else
            wcout << L"Err\n";
    } catch (const cipher_error& e) {
        wcerr << L"Error: " << e.what() << endl;
    }
}

int main()
{
    setlocale(LC_ALL, "");
    wcin.imbue(locale(""));
    wcout.imbue(locale(""));
    wcerr.imbue(locale(""));

    check(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ", L"КЛЮЧ");
    check(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ", L"ключ");
    check(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ", L"");
    check(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ", L"КЛЮЧ123");
    check(L"12345", L"КЛЮЧ");
    check(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ", L"СЕКРЕТ", true);

    return 0;
}
