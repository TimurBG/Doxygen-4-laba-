/**
 * @file modAlphaCipher.h
 * @author Ваше ФИО
 * @version 1.0
 * @date Текущая дата
 * @brief Заголовочный файл для модуля шифрования методом Гронсфельда
 * @warning Реализация для русского алфавита (33 буквы)
 */

#pragma once
#include <vector>
#include <string>
#include <map>
#include <stdexcept>
#include <cwctype>

/**
 * @brief Класс исключения для шифра Гронсфельда
 * @details Наследуется от std::invalid_argument
 */
class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg) : 
        std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg) : 
        std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс для шифрования методом Гронсфельда
 * @details Ключ устанавливается в конструкторе.
 *          Для зашифровывания и расшифровывания предназначены методы encrypt и decrypt.
 */
class modAlphaCipher {
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит
    std::map<wchar_t, int> alphaNum; ///< Ассоциативный массив "символ -> номер"
    std::vector<int> key; ///< Ключ в числовом виде
    
    std::vector<int> convert(const std::wstring& s); ///< Преобразование строки в вектор чисел
    std::wstring convert(const std::vector<int>& v); ///< Преобразование вектора чисел в строку
    
    std::wstring getValidKey(const std::wstring& s); ///< Валидация ключа
    std::wstring getValidOpenText(const std::wstring& s); ///< Валидация открытого текста
    std::wstring getValidCipherText(const std::wstring& s); ///< Валидация шифротекста
    
public:
    modAlphaCipher() = delete; ///< Запрет конструктора без параметров
    
    /**
     * @brief Конструктор с ключом
     * @param skey Ключ шифрования (строка)
     * @throw cipher_error При невалидном ключе
     */
    modAlphaCipher(const std::wstring& skey);
    
    /**
     * @brief Шифрование открытого текста
     * @param open_text Открытый текст
     * @return Зашифрованная строка
     * @throw cipher_error При пустом или невалидном тексте
     */
    std::wstring encrypt(const std::wstring& open_text);
    
    /**
     * @brief Дешифрование шифротекста
     * @param cipher_text Зашифрованный текст
     * @return Расшифрованная строка
     * @throw cipher_error При пустом или невалидном шифротексте
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};