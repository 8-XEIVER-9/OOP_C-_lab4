#pragma once

#include <string>
#include <iostream>

class Binary {
public:
    // === КОНСТРУКТОРЫ ===
    
    // Конструктор по умолчанию
    Binary();
    
    // Конструктор с заполнением (размер + значение по умолчанию)
    Binary(const size_t& BinarySize, unsigned char defaultValue = 0);
    
    // Конструктор из списка инициализации (C++11)
    Binary(const std::initializer_list<unsigned char>& initialValues);
    
    // Конструктор из строки
    Binary(const std::string& sourceString);
    
    // === КОПИРУЮЩИЕ И ПЕРЕМЕЩАЮЩИЕ ОПЕРАЦИИ ===
    
    // Копирующий конструктор (Правило пяти)
    Binary(const Binary& other);
    
    // Перемещающий конструктор (C++11) - Правило пяти
    Binary(Binary&& other) noexcept;

    // === ОПЕРАЦИИ С МАССИВАМИ ===
    
    // Сложение массивов (создает новый массив)
    Binary add(const Binary& other) const;
    
    // Вычитание массивов (может выбрасывать исключение)
    Binary sub(const Binary& other) const;

    // Имитируют +=, возвращая НОВЫЙ объект
    Binary plus_assign(const Binary& other) const; 
    
    // Имитируют -=, возвращая НОВЫЙ объект
    Binary minus_assign(const Binary& other) const; 

    //копирование массива
    Binary copy(const Binary& other);
    
    // Сравнение массивов по размеру
    bool equals(const Binary& other) const;
    
    bool greater(const Binary& other) const;

    bool less(const Binary& other) const;
    
    // Вывод массива в поток
    std::ostream& print(std::ostream& outputStream) const;

    // === ДЕСТРУКТОР ===
    
    // Виртуальный деструктор (Правило пяти)
    virtual ~Binary() noexcept;

    // === МЕТОДЫ ДОСТУПА ===
    std::size_t getSize() const noexcept;
    unsigned char getBit(std::size_t index) const;

private:
    // === ДАННЫЕ-ЧЛЕНЫ ===
    
    size_t BinarySize;           // Размер массива
    unsigned char* dataBinary;   // Указатель на динамический массив
};