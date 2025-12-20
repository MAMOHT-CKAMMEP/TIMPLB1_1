/**
 * @file main.cpp
 * @author Полежаев А.И.
 * @version 1.1
 * @date 20.12.2025
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * @brief Основной файл программы с интерфейсом командной строки для шифра Гронсфельда на русском языке
 */

#include <iostream>
#include <locale>
#include <codecvt>
#include <limits>
#include "modAlphaCipher.h"

/**
 * @brief Главная функция программы
 * @return 0 при успешном завершении
 * 
 * Программа предоставляет интерфейс командной строки для:
 * - Шифрования текста методом Гронсфельда на русском языке
 * - Дешифрования ранее зашифрованного текста
 * 
 * @details Программа работает в интерактивном режиме и поддерживает русский язык.
 *          Используется шифр Гронсфельда - модификация шифра Виженера.
 * 
 * @note Для выхода из программы выберите операцию 0
 * @warning Программа требует поддержки UTF-8 и русского языка в системе
 */
int main()
{
    // Установка локали для поддержки русского языка
    std::locale::global(std::locale("ru_RU.UTF-8"));
    std::wcout.imbue(std::locale("ru_RU.UTF-8"));
    std::wcin.imbue(std::locale("ru_RU.UTF-8"));
    
    std::wstring key, text;
    unsigned op;

    // Цикл ввода ключа (пока не будет введен корректный)
    while (true) {
        std::wcout << L"Cipher ready. Input key (only Russian letters): ";
        std::getline(std::wcin, key);

        try {
            // Создание объекта шифра с указанным ключом
            modAlphaCipher cipher(key);
            std::wcout << L"Key loaded\n";
            
            // Основной цикл программы
            do {
                std::wcout << L"Cipher ready. Input operation (0-exit, 1-encrypt, 2-decrypt): ";
                std::wcin >> op;

                // Очистка буфера ввода
                std::wcin.ignore(std::numeric_limits<std::streamsize>::max(), L'\n');

                if (op > 2) {
                    std::wcout << L"Illegal operation\n";
                } else if (op > 0) {
                    std::wcout << L"Cipher ready. Input text: ";
                    std::getline(std::wcin, text);

                    try {
                        if (op == 1) {
                            // Шифрование текста
                            std::wstring encrypted = cipher.encrypt(text);
                            std::wcout << L"Encrypted text: " << encrypted << std::endl;
                        } else {
                            // Дешифрование текста
                            std::wstring decrypted = cipher.decrypt(text);
                            std::wcout << L"Decrypted text: " << decrypted << std::endl;
                        }
                    } catch (const cipher_error& e) {
                        // Обработка ошибок при шифровании/дешифровании
                        std::wcerr << L"Error in operation: " << e.what() << std::endl;
                    }
                }
            } while (op != 0);
            
            break; // Успешное завершение, выходим из цикла ввода ключа
            
        } catch (const cipher_error& e) {
            // Обработка ошибок инициализации шифра
            std::wcerr << L"Error initializing cipher: " << e.what() << std::endl;
            std::wcerr << L"Please try again.\n";
        }
    }

    return 0;
}