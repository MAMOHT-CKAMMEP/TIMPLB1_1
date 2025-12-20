#include <UnitTest++/UnitTest++.h>
#include "modAlphaCipher.h"
#include "wide_utils.h"
#include <iostream>
#include <locale>

// Специальный макрос для сравнения wstring
#define CHECK_WIDE_EQUAL(expected, actual) \
    CHECK_EQUAL(ws2s(expected), ws2s(actual))

// Фикстура для тестов с ключом Б
struct KeyBFixture {
    modAlphaCipher* p;
    KeyBFixture() {
        p = new modAlphaCipher(L"Б");
    }
    ~KeyBFixture() {
        delete p;
    }
};

// Тесты для конструктора
SUITE(ConstructorTests) {
    TEST(ValidKey) {
        // Тест с корректным ключом
        modAlphaCipher cipher(L"Б");
        std::wstring result = cipher.encrypt(L"ПРИВЕТ");
        CHECK_WIDE_EQUAL(L"РСЙГЁУ", result);
    }
    
    TEST(LongKey) {
        // Ключ длиннее сообщения
        modAlphaCipher cipher(L"БВГДЕЖЗИЙК");
        std::wstring result = cipher.encrypt(L"ААААА");
        CHECK_WIDE_EQUAL(L"БВГДЕ", result);
    }
    
    TEST(LowercaseKey) {
        // Ключ в нижнем регистре должен работать
        modAlphaCipher cipher(L"б");
        std::wstring result = cipher.encrypt(L"ПРИВЕТ");
        CHECK_WIDE_EQUAL(L"РСЙГЁУ", result);
    }
    
    TEST(DigitsInKey) {
        // Цифры в ключе должны вызывать исключение
        CHECK_THROW(modAlphaCipher(L"Б1"), cipher_error);
    }
    
    TEST(PunctuationInKey) {
        // Знаки препинания в ключе должны вызывать исключение
        CHECK_THROW(modAlphaCipher(L"Б,В"), cipher_error);
    }
    
    TEST(WhitespaceInKey) {
        // Пробелы в ключе должны вызывать исключение
        CHECK_THROW(modAlphaCipher(L"Б В"), cipher_error);
    }
    
    TEST(EmptyKey) {
        // Пустой ключ должен вызывать исключение
        CHECK_THROW(modAlphaCipher(L""), cipher_error);
    }
    
    TEST(WeakKey) {
        // Слабый ключ (все одинаковые символы) должен вызывать исключение
        CHECK_THROW(modAlphaCipher(L"ААА"), cipher_error);
    }
}

// Тесты для метода encrypt
SUITE(EncryptTests) {
    TEST_FIXTURE(KeyBFixture, UpperCaseString) {
        // Шифрование строки в верхнем регистре
        std::wstring result = p->encrypt(L"ПРИВЕТ");
        CHECK_WIDE_EQUAL(L"РСЙГЁУ", result);
    }
    
    TEST_FIXTURE(KeyBFixture, LowerCaseString) {
        // Шифрование строки в нижнем регистре
        std::wstring result = p->encrypt(L"привет");
        CHECK_WIDE_EQUAL(L"РСЙГЁУ", result);
    }
    
    TEST_FIXTURE(KeyBFixture, StringWithWhitespaceAndPunct) {
        // Шифрование строки с пробелами и знаками препинания
        std::wstring result = p->encrypt(L"ПРИВЕТ, МИР!");
        CHECK_WIDE_EQUAL(L"РСЙГЁУНЙС", result);
    }
    
    TEST_FIXTURE(KeyBFixture, StringWithNumbers) {
    // "А1Б2В3" -> после удаления цифр: "АБВ"
    // "АБВ" с ключом "Б" (сдвиг 1): А->Б, Б->В, В->Г
        std::wstring result = p->encrypt(L"А1Б2В3");
        CHECK_WIDE_EQUAL(L"БВГ", result);
    }
    
    TEST_FIXTURE(KeyBFixture, EmptyString) {
        // Пустая строка должна вызывать исключение
        CHECK_THROW(p->encrypt(L""), cipher_error);
    }
    
    TEST_FIXTURE(KeyBFixture, NoAlphaString) {
        // Строка без букв должна вызывать исключение
        CHECK_THROW(p->encrypt(L"12345+6789=9999"), cipher_error);
    }
    
    TEST(MaxShiftKey) {
        // Тест с максимальным сдвигом (ключ "Я")
        modAlphaCipher cipher(L"Я");
        std::wstring result = cipher.encrypt(L"ПРИВЕТМИР");
        // П->О, Р->П, И->З, В->Б, Е->Д, Т->С, М->Л, И->З, Р->П
        CHECK_WIDE_EQUAL(L"ОПЗБДСЛЗП", result);
    }
}

// Тесты для метода decrypt
SUITE(DecryptTests) {
    TEST_FIXTURE(KeyBFixture, UpperCaseString) {
        // Корректное дешифрование
        std::wstring encrypted = p->encrypt(L"ПРИВЕТМИР");
        std::wstring decrypted = p->decrypt(encrypted);
        CHECK_WIDE_EQUAL(L"ПРИВЕТМИР", decrypted);
    }
    
    TEST_FIXTURE(KeyBFixture, LowerCaseCipherText) {
        // Шифротекст в нижнем регистре должен вызывать исключение
        CHECK_THROW(p->decrypt(L"рсйгёунйс"), cipher_error);
    }
    
    TEST_FIXTURE(KeyBFixture, WhitespaceInCipherText) {
        // Пробелы в шифротексте должны вызывать исключение
        CHECK_THROW(p->decrypt(L"РСЙГЁУ НЙС"), cipher_error);
    }
    
    TEST_FIXTURE(KeyBFixture, DigitsInCipherText) {
        // Цифры в шифротексте должны вызывать исключение
        CHECK_THROW(p->decrypt(L"ТОПХЫН2024ДПВЕ"), cipher_error);
    }
    
    TEST_FIXTURE(KeyBFixture, PunctInCipherText) {
        // Знаки препинания в шифротексте должны вызывать исключение
        CHECK_THROW(p->decrypt(L"ЗДРАВСТВУЙТЕ,МИР"), cipher_error);
    }
    
    TEST_FIXTURE(KeyBFixture, EmptyCipherText) {
        // Пустой шифротекст должен вызывать исключение
        CHECK_THROW(p->decrypt(L""), cipher_error);
    }
    
    TEST(MaxShiftKeyDecrypt) {
        // Дешифрование с максимальным сдвигом
        modAlphaCipher cipher(L"Я");
        std::wstring decrypted = cipher.decrypt(L"ОПЗБДСЛЗП");
        CHECK_WIDE_EQUAL(L"ПРИВЕТМИР", decrypted);
    }
}

int main() {
    // Устанавливаем локаль для правильной работы с русскими символами
    std::locale::global(std::locale("ru_RU.UTF-8"));
    
    // Запускаем все тесты
    return UnitTest::RunAllTests();
}