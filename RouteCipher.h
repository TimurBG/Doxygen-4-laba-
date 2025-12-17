/**
 * @file RouteCipher.h
 * @author Ваше ФИО
 * @version 1.0
 * @date Текущая дата
 * @brief Заголовочный файл для модуля шифрования методом маршрутной перестановки
 */

#pragma once
#include <string>
#include <stdexcept>

/**
 * @brief Класс исключения для шифра маршрутной перестановки
 */
class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg) : 
        std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg) : 
        std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс для шифрования методом табличной маршрутной перестановки
 * @details Маршрут записи: по горизонтали слева направо, сверху вниз.
 *          Маршрут считывания: сверху вниз, справа налево.
 */
class RouteCipher
{
private:
    int key; ///< Количество столбцов таблицы
    
    int getValidKey(const int k); ///< Валидация ключа
    std::wstring getValidOpenText(const std::wstring& s); ///< Валидация открытого текста
    std::wstring getValidCipherText(const std::wstring& s); ///< Валидация шифротекста
    
public:
    RouteCipher() = delete; ///< Запрет конструктора без параметров
    
    /**
     * @brief Конструктор с ключом
     * @param k Ключ шифрования (количество столбцов)
     * @throw cipher_error При невалидном ключе (<=1)
     */
    RouteCipher(int k);
    
    /**
     * @brief Шифрование открытого текста
     * @param open_text Открытый текст
     * @return Зашифрованная строка
     * @throw cipher_error При пустом тексте
     */
    std::wstring encrypt(const std::wstring& open_text);
    
    /**
     * @brief Дешифрование шифротекста
     * @param cipher_text Зашифрованный текст
     * @return Расшифрованная строка
     * @throw cipher_error При пустом шифротексте
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};