#include <iostream>
#include <locale>
#include <codecvt>
#include "modAlphaCipher.h"

bool isValid(const std::wstring& s)
{
    std::locale loc("ru_RU.UTF-8");
    for (wchar_t c : s) {
        if (!std::isalpha(c, loc)) {
            return false;
        }
    }
    return true;
}

int main()
{
    std::locale::global(std::locale("ru_RU.UTF-8"));
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    std::wstring key, text;
    unsigned op;

    std::wcout << L"Cipher ready. Input key: ";
    std::wcin >> key;

    if (!isValid(key)) {
        std::wcerr << L"Key not valid\n";
        return 1;
    }

    modAlphaCipher cipher(key);
    std::wcout << L"Key loaded\n";

    do {
        std::wcout << L"Cipher ready. Input operation (0-exit, 1-encrypt, 2-decrypt): ";
        std::wcin >> op;

        if (op > 2) {
            std::wcout << L"Illegal operation\n";
        } else if (op > 0) {
            std::wcout << L"Cipher ready. Input text: ";
            std::wcin.ignore();
            std::getline(std::wcin, text);

            if (op == 1) {
                std::wstring encrypted = cipher.encrypt(text);
                std::wcout << L"Encrypted text: " << encrypted << std::endl;
            } else {
                std::wstring decrypted = cipher.decrypt(text);
                std::wcout << L"Decrypted text: " << decrypted << std::endl;
            }
        }
    } while (op != 0);

    return 0;
}