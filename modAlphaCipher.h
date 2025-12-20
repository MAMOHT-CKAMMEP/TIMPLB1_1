/**
 * @file modAlphaCipher.h
 * @author Полежаев А.И.
 * @version 1.0
 * @date 20.12.2025
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * @brief Заголовочный файл для шифра Гронсфельда на русском языке
 */

#pragma once
#include <vector>
#include <string>
#include <map>
#include <stdexcept>
#include <locale>
#include <codecvt>

/**
 * @class cipher_error
 * @brief Класс исключений для обработки ошибок шифрования
 * 
 * Наследуется от std::invalid_argument для интеграции со стандартной библиотекой C++
 * Используется для обработки всех ошибок, связанных с шифрованием в данном модуле.
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор с std::string в качестве параметра
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}
    
    /**
     * @brief Конструктор с C-строкой в качестве параметра
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @class modAlphaCipher
 * @brief Класс, реализующий шифр Гронсфельда для русского алфавита
 * 
 * Шифр Гронсфельда является модификацией шифра Виженера, где вместо буквенного ключа
 * используется числовой ключ. В данной реализации поддерживается только русский алфавит.
 * 
 * @warning Поддерживает только русские буквы (33 буквы, включая Ё)
 * @note Алфавит: АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ
 */
class modAlphaCipher
{
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Русский алфавит для шифрования
    
    std::map<wchar_t, int> alphaNum; ///< Отображение букв на их числовые эквиваленты
    
    std::vector<int> key; ///< Числовой ключ шифрования

    /**
     * @brief Преобразование строки в вектор чисел
     * @param s Строка для преобразования
     * @return Вектор числовых значений букв строки
     */
    std::vector<int> convert(const std::wstring& s);
    
    /**
     * @brief Преобразование вектора чисел в строку
     * @param v Вектор числовых значений
     * @return Строка, соответствующая вектору чисел
     */
    std::wstring convert(const std::vector<int>& v);
    
    // Методы валидации
    
    /**
     * @brief Валидация ключа шифрования
     * @param s Ключ в виде строки
     * @return Валидированный ключ в верхнем регистре
     * @throw cipher_error если ключ пуст, содержит не-буквы или все символы одинаковые
     */
    std::wstring getValidKey(const std::wstring& s);
    
    /**
     * @brief Валидация открытого текста
     * @param s Открытый текст для шифрования
     * @return Валидированный текст в верхнем регистре (без не-букв)
     * @throw cipher_error если после удаления не-букв текст пуст
     */
    std::wstring getValidOpenText(const std::wstring& s);
    
    /**
     * @brief Валидация зашифрованного текста
     * @param s Зашифрованный текст
     * @return Валидированный зашифрованный текст
     * @throw cipher_error если текст пуст или содержит не заглавные русские буквы
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    /**
     * @brief Запрет конструктора без параметров
     * @details Для работы шифра обязательно нужен ключ
     */
    modAlphaCipher() = delete;
    
    /**
     * @brief Конструктор с параметром ключа
     * @param skey Ключ шифрования в виде строки
     * @throw cipher_error если ключ невалиден
     * @details Инициализирует алфавит и преобразует ключ в числовой формат
     */
    explicit modAlphaCipher(const std::wstring& skey);
    
    /**
     * @brief Шифрование текста
     * @param open_text Открытый текст для шифрования
     * @return Зашифрованный текст
     * @throw cipher_error если текст невалиден
     * @details Применяет алгоритм шифра Гронсфельда
     */
    std::wstring encrypt(const std::wstring& open_text);
    
    /**
     * @brief Дешифрование текста
     * @param cipher_text Зашифрованный текст
     * @return Расшифрованный текст
     * @throw cipher_error если текст невалиден
     * @details Выполняет обратную операцию шифрованию
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};