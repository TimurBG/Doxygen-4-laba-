/**
 * @file modAlphaCipher.cpp
 * @author Ваше ФИО
 * @version 1.0
 * @date Текущая дата
 * @brief Реализация модуля шифрования методом Гронсфельда
 * @details Этот файл содержит реализацию всех методов класса modAlphaCipher
 */

#include "modAlphaCipher.h"
#include <algorithm>
#include <locale>

/**
 * @brief Конструктор класса modAlphaCipher
 * @param skey Ключ шифрования в виде строки
 * @details Инициализирует ассоциативный массив alphaNum и преобразует ключ в числовой вектор
 * @throw cipher_error При невалидном ключе или слабом ключе
 */
modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    // Инициализация ассоциативного массива "символ -> номер"
    for (unsigned i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    
    // Валидация и преобразование ключа
    key = convert(getValidKey(skey));

    // Проверка на слабый ключ (более половины символов имеют нулевой сдвиг)
    size_t n = 0;
    for (auto e:key) {
        if (e==0) {
            n++;
        }
    }
    if (2*n > key.size()) {
        throw cipher_error("WeakKey");
    }
}

/**
 * @brief Шифрование открытого текста
 * @param open_text Открытый текст для шифрования
 * @return Зашифрованная строка
 * @details Преобразует текст в числовой вектор, применяет ключ шифрования циклически,
 *          затем преобразует результат обратно в строку
 * @throw cipher_error При пустом или невалидном открытом тексте
 */
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    std::vector<int> work = convert(getValidOpenText(open_text));
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

/**
 * @brief Дешифрование шифротекста
 * @param cipher_text Зашифрованный текст
 * @return Расшифрованная строка
 * @details Преобразует шифротекст в числовой вектор, применяет обратное преобразование с ключом,
 *          затем преобразует результат обратно в строку
 * @throw cipher_error При пустом или невалидном шифротексте
 */
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + alphaNum.size() - key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

/**
 * @brief Преобразование строки в вектор чисел
 * @param s Входная строка
 * @return Вектор чисел, соответствующих символам строки в алфавите
 * @details Каждый символ строки заменяется его порядковым номером в алфавите
 */
std::vector<int> modAlphaCipher::convert(const std::wstring& s) {
    std::vector<int> result;
    for (auto c : s) {
        result.push_back(alphaNum[c]);
    }
    return result;
}

/**
 * @brief Преобразование вектора чисел в строку
 * @param v Входной вектор чисел
 * @return Строка, составленная из символов алфавита
 * @details Каждое число заменяется символом с соответствующим порядковым номером в алфавите
 */
std::wstring modAlphaCipher::convert(const std::vector<int>& v) {
    std::wstring result;
    for (auto i : v) {
        result.push_back(numAlpha[i]);
    }
    return result;
}

/**
 * @brief Валидация ключа шифрования
 * @param s Ключ в виде строки
 * @return Валидированный ключ
 * @details Проверяет, что ключ не пустой и содержит только символы русского алфавита
 * @throw cipher_error При пустом ключе или наличии недопустимых символов
 */
std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty()) {
        throw cipher_error("Пустой ключ");
    }
    
    std::wstring tmp(s);
    for (auto& c : tmp) {
        if (numAlpha.find(c) == std::wstring::npos) {
            throw cipher_error("Недопустимый символ в ключе");
        }
    }
    return tmp;
}

/**
 * @brief Валидация открытого текста
 * @param s Открытый текст
 * @return Очищенный текст
 * @details Удаляет из текста все символы, не являющиеся русскими буквами
 * @throw cipher_error Если после очистки текст становится пустым
 */
std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    
    // Удаляем все символы, не являющиеся русскими буквами
    for (auto c : s) {
        if (numAlpha.find(c) != std::wstring::npos) {
            tmp.push_back(c);
        }
    }
    
    if (tmp.empty()) {
        throw cipher_error("Пустой открытый текст после удаления не-букв");
    }
    
    return tmp;
}

/**
 * @brief Валидация зашифрованного текста
 * @param s Зашифрованный текст
 * @return Валидированный шифротекст
 * @details Проверяет, что текст не пустой и содержит только русские буквы
 * @throw cipher_error При пустом тексте или наличии недопустимых символов
 */
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty()) {
        throw cipher_error("Пустой зашифрованный текст");
    }
    
    for (auto c : s) {
        if (numAlpha.find(c) == std::wstring::npos) {
            throw cipher_error("Недопустимый символ в зашифрованном тексте");
        }
    }
    
    return s;
}