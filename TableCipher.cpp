#include "TableCipher.h"
#include <vector>

TableCipher::TableCipher(int k) {
    key = getValidKey(k);
}

int TableCipher::getValidKey(int k) {
    if (k <= 0) {
        throw cipher_error("Invalid key: key must be greater than 0");
    }
    return k;
}

std::wstring TableCipher::getValidOpenText(const std::wstring& text) {
    if (text.empty()) {
        throw cipher_error("Empty open text");
    }
    return text;
}

std::wstring TableCipher::getValidCipherText(const std::wstring& text) {
    if (text.empty()) {
        throw cipher_error("Empty cipher text");
    }
    return text;
}

std::wstring TableCipher::encrypt(const std::wstring& text) {
    std::wstring validText = getValidOpenText(text);

    // Считаем количество строк в таблице
    int rows = validText.length() / key;
    if (validText.length() % key != 0) {
        rows++;
    }

    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));

    // Заполняем таблицу по строкам (слева направо, сверху вниз)
    size_t index = 0;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < key; c++) {
            if (index < validText.length()) {
                table[r][c] = validText[index++];
            }
        }
    }

    // Считываем по столбцам (справа налево, сверху вниз)
    std::wstring result;
    for (int c = key - 1; c >= 0; c--) {
        for (int r = 0; r < rows; r++) {
            result += table[r][c];
        }
    }

    return result;
}

std::wstring TableCipher::decrypt(const std::wstring& text) {
    std::wstring validText = getValidCipherText(text);

    int rows = validText.length() / key;
    if (validText.length() % key != 0) {
        rows++;
    }

    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));

    // Заполняем таблицу зашифрованным текстом по столбцам (справа налево, сверху вниз)
    size_t index = 0;
    for (int c = key - 1; c >= 0; c--) {
        for (int r = 0; r < rows; r++) {
            if (index < validText.length()) {
                table[r][c] = validText[index++];
            }
        }
    }

    // Считываем обратно по строкам (слева направо, сверху вниз)
    std::wstring result;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < key; c++) {
            result += table[r][c];
        }
    }

    return result;
}
