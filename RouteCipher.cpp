/**
 * @file RouteCipher.cpp
 * @author Ваше ФИО
 * @version 1.0
 * @date Текущая дата
 * @brief Реализация модуля шифрования методом маршрутной перестановки
 * @details Этот файл содержит реализацию всех методов класса RouteCipher
 */

#include "RouteCipher.h"
#include <locale>
#include <vector>
#include <algorithm>

/**
 * @brief Валидация ключа шифрования
 * @param k Ключ (количество столбцов)
 * @return Валидированный ключ
 * @details Проверяет, что ключ является положительным числом больше 1
 * @throw cipher_error При невалидном ключе
 */
int RouteCipher::getValidKey(const int k)
{
    if (k <= 1) {
        throw cipher_error("Ключ должен быть положительным числом, которое больше 1");
    }
    return k;
}

/**
 * @brief Валидация открытого текста
 * @param s Открытый текст
 * @return Валидированный текст
 * @details Проверяет, что текст не пустой
 * @throw cipher_error При пустом тексте
 */
std::wstring RouteCipher::getValidOpenText(const std::wstring& s)
{
    if (s.empty()) {
        throw cipher_error("Открытый текст не может быть пустым");
    }
    return s;
}

/**
 * @brief Валидация зашифрованного текста
 * @param s Зашифрованный текст
 * @return Валидированный шифротекст
 * @details Проверяет, что текст не пустой
 * @throw cipher_error При пустом тексте
 */
std::wstring RouteCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty()) {
        throw cipher_error("Зашифрованный текст не может быть пустым");
    }
    return s;
}

/**
 * @brief Конструктор класса RouteCipher
 * @param k Ключ шифрования (количество столбцов таблицы)
 * @details Инициализирует объект с указанным ключом
 * @throw cipher_error При невалидном ключе
 */
RouteCipher::RouteCipher(int k)
{
    key = getValidKey(k);
}

/**
 * @brief Шифрование открытого текста методом маршрутной перестановки
 * @param open_text Открытый текст
 * @return Зашифрованная строка
 * @details Алгоритм шифрования:
 *          1. Текст записывается в таблицу по горизонтали слева направо, сверху вниз
 *          2. Шифротекст считывается сверху вниз, справа налево
 * @throw cipher_error При пустом или невалидном открытом тексте
 */
std::wstring RouteCipher::encrypt(const std::wstring& open_text)
{
    std::wstring text = getValidOpenText(open_text);
    
    // Определяем количество строк
    int text_length = text.length();
    int rows = (text_length + key - 1) / key;
    
    // Создаем таблицу для записи
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));
    
    // Записываем текст в таблицу по горизонтали слева направо, сверху вниз
    int index = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < key; j++) {
            if (index < text_length) {
                table[i][j] = text[index++];
            }
        }
    }
    
    // Считываем текст сверху вниз, справа налево
    std::wstring cipher_text;
    for (int j = key - 1; j >= 0; j--) {
        for (int i = 0; i < rows; i++) {
            cipher_text.push_back(table[i][j]);
        }
    }
    
    return cipher_text;
}

/**
 * @brief Дешифрование шифротекста методом маршрутной перестановки
 * @param cipher_text Зашифрованный текст
 * @return Расшифрованная строка
 * @details Алгоритм дешифрования:
 *          1. Шифротекст записывается в таблицу сверху вниз, справа налево
 *          2. Открытый текст считывается по горизонтали слева направо, сверху вниз
 *          3. Удаляются лишние пробелы в конце строки
 * @throw cipher_error При пустом или невалидном шифротексте
 */
std::wstring RouteCipher::decrypt(const std::wstring& cipher_text)
{
    std::wstring text = getValidCipherText(cipher_text);
    
    // Определяем количество строк
    int text_length = text.length();
    int rows = (text_length + key - 1) / key;
    
    // Создаем таблицу для чтения
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));
    
    // Записываем зашифрованный текст в таблицу сверху вниз, справа налево
    int index = 0;
    for (int j = key - 1; j >= 0; j--) {
        for (int i = 0; i < rows; i++) {
            if (index < text_length) {
                table[i][j] = text[index++];
            }
        }
    }
    
    // Считываем текст по горизонтали слева направо, сверху вниз
    std::wstring open_text;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < key; j++) {
            open_text.push_back(table[i][j]);
        }
    }
    
    // УДАЛЯЕМ ЛИШНИЕ ПРОБЕЛЫ В КОНЦЕ
    // Находим позицию последнего не-пробельного символа
    size_t last_pos = open_text.find_last_not_of(L' ');
    if (last_pos != std::wstring::npos) {
        open_text = open_text.substr(0, last_pos + 1);
    } else {
        // Если вся строка состоит из пробелов, оставляем пустую строку
        open_text.clear();
    }
    
    return open_text;
}