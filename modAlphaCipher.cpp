/**
 * @file modAlphaCipher.cpp
 * @author Полежаев А.И.
 * @version 1.0
 * @date 20.12.2025
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * @brief Файл реализации методов класса modAlphaCipher (шифр Гронсфельда)
 */

#include "modAlphaCipher.h"
#include <algorithm>
#include "wide_utils.h"
#include <cwctype>
#include <iostream>
#include <locale>

/**
 * @brief Проверяет, является ли символ русской буквой
 * @param c Проверяемый символ
 * @return true если символ - русская буква, иначе false
 * @details Проверяет принадлежность символа к русскому алфавиту (включая Ё/ё)
 */
bool isRussianLetter(wchar_t c) {
    return (c >= L'А' && c <= L'Я') || 
           (c >= L'а' && c <= L'я') || 
           c == L'Ё' || c == L'ё';
}

/**
 * @brief Преобразует русскую букву в верхний регистр
 * @param c Исходная буква
 * @return Буква в верхнем регистре
 * @details Обрабатывает обычные русские буквы и букву Ё/ё
 */
wchar_t toUpperRussian(wchar_t c) {
    if (c >= L'а' && c <= L'я') {
        return L'А' + (c - L'а');
    }
    if (c == L'ё') {
        return L'Ё';
    }
    if (c >= L'А' && c <= L'Я') {
        return c;
    }
    if (c == L'Ё') {
        return c;
    }
    return c;
}

/**
 * @brief Валидация ключа шифрования
 * @param s Ключ в виде строки
 * @return Валидированный ключ в верхнем регистре
 * @throw cipher_error если ключ пуст, содержит не-буквы или все символы одинаковые
 * @details Проверяет, что ключ состоит только из русских букв и не является слабым
 */
std::wstring modAlphaCipher::getValidKey(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty key");
    
    std::wstring tmp;
    for (wchar_t c : s) {
        if (!isRussianLetter(c))
            throw cipher_error("Invalid key: contains non-alphabetic characters");
        tmp += toUpperRussian(c);
    }
    
    // Проверка на слабый ключ (все символы одинаковые)
    if (tmp.size() > 1) {
        wchar_t first = tmp[0];
        bool allSame = true;
        for (wchar_t c : tmp) {
            if (c != first) {
                allSame = false;
                break;
            }
        }
        if (allSame) {
            throw cipher_error("Weak key: all characters are the same");
        }
    }
    
    return tmp;
}

/**
 * @brief Валидация открытого текста
 * @param s Открытый текст для шифрования
 * @return Валидированный текст в верхнем регистре (без не-букв)
 * @throw cipher_error если после удаления не-букв текст пуст
 * @details Удаляет все не-буквенные символы и приводит текст к верхнему регистру
 */
std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s)
{
    std::wstring tmp;
    for (wchar_t c : s) {
        if (isRussianLetter(c)) {
            tmp += toUpperRussian(c);
        }
    }
    
    if (tmp.empty())
        throw cipher_error("Empty open text after removing non-alphabetic characters");
    
    return tmp;
}

/**
 * @brief Валидация зашифрованного текста
 * @param s Зашифрованный текст
 * @return Валидированный зашифрованный текст
 * @throw cipher_error если текст пуст или содержит не заглавные русские буквы
 * @details Проверяет, что текст состоит только из заглавных русских букв
 */
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty cipher text");
    
    for (wchar_t c : s) {
        if (!isRussianLetter(c) || !((c >= L'А' && c <= L'Я') || c == L'Ё'))
            throw cipher_error("Invalid cipher text: must contain only uppercase Russian letters");
    }
    
    return s;
}

/**
 * @brief Конструктор класса modAlphaCipher
 * @param skey Ключ шифрования в виде строки
 * @throw cipher_error если ключ невалиден
 * @details Инициализирует алфавит, создает отображение букв в числа и преобразует ключ
 */
modAlphaCipher::modAlphaCipher(const std::wstring& skey)
{
    // Инициализируем алфавит
    for (size_t i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    
    // Получаем валидный ключ и конвертируем
    key = convert(getValidKey(skey));
}

/**
 * @brief Преобразование строки в вектор чисел
 * @param s Строка для преобразования
 * @return Вектор числовых значений букв строки
 * @details Каждая буква заменяется на ее позицию в алфавите
 */
std::vector<int> modAlphaCipher::convert(const std::wstring& s)
{
    std::vector<int> result;
    for (wchar_t c : s) {
        auto it = alphaNum.find(c);
        if (it != alphaNum.end()) {
            result.push_back(it->second);
        }
    }
    return result;
}

/**
 * @brief Преобразование вектора чисел в строку
 * @param v Вектор числовых значений
 * @return Строка, соответствующая вектору чисел
 * @details Каждое число заменяется на букву из соответствующей позиции в алфавите
 */
std::wstring modAlphaCipher::convert(const std::vector<int>& v)
{
    std::wstring result;
    for (int i : v) {
        if (i >= 0 && i < static_cast<int>(numAlpha.size())) {
            result.push_back(numAlpha[i]);
        }
    }
    return result;
}

/**
 * @brief Шифрование текста методом Гронсфельда
 * @param open_text Открытый текст для шифрования
 * @return Зашифрованный текст
 * @throw cipher_error если текст невалиден
 * @details Применяет формулу: (Pi + Ki) mod N, где N - размер алфавита
 */
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text)
{
    std::wstring valid_text = getValidOpenText(open_text);
    std::vector<int> work = convert(valid_text);
    for (size_t i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % numAlpha.size();
    }
    return convert(work);
}

/**
 * @brief Дешифрование текста методом Гронсфельда
 * @param cipher_text Зашифрованный текст
 * @return Расшифрованный текст
 * @throw cipher_error если текст невалиден
 * @details Применяет формулу: (Ci - Ki + N) mod N, где N - размер алфавита
 */
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text)
{
    std::wstring valid_text = getValidCipherText(cipher_text);
    std::vector<int> work = convert(valid_text);
    for (size_t i = 0; i < work.size(); i++) {
        work[i] = (work[i] + numAlpha.size() - key[i % key.size()]) % numAlpha.size();
    }
    return convert(work);
}