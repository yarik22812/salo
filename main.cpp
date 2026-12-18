#include <iostream>
#include <string>
#include <locale>
#include "TableCipher.h"

using namespace std;

void check(const wstring& Text, int key)
{
    try {
        TableCipher cipher(key);
        wstring cipherText = cipher.encrypt(Text);
        wstring decryptedText = cipher.decrypt(cipherText);
        wcout << L"key=" << key << endl;
        wcout << L"Text: " << Text << endl;
        wcout << L"Cipher: " << cipherText << endl;
        wcout << L"Decrypt: " << decryptedText << endl;
    } catch (const cipher_error& e) {
        wcerr << L"Error: " << e.what() << endl;
    }
}

int main() {
    setlocale(LC_ALL, "");
    wcin.imbue(locale(""));
    wcout.imbue(locale(""));
    wcerr.imbue(locale(""));

    check(L"ПРОГРАММИРОВАНИЕ", 4);
    check(L"ПРОГРАММИРОВАНИЕ", 0);
    check(L"ПРОГРАММИРОВАНИЕ", -3);
    check(L"", 4);

    try {
        TableCipher cipher(4);
        cipher.decrypt(L"");
    } catch (const cipher_error& e) {
        wcerr << L"Error: " << e.what() << endl;
    }

    return 0;
}
