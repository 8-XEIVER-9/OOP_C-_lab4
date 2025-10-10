#include "../include/binary.h"

// === РЕАЛИЗАЦИЯ КОНСТРУКТОРОВ ===

// Конструктор по умолчанию
Binary::Binary() : BinarySize(0), dataBinary(nullptr) {}

// Конструктор с заполнением
Binary::Binary(const size_t& BinarySize, unsigned char defaultValue) {
    if (defaultValue != 0 && defaultValue != 1)
        throw std::invalid_argument("бит может быть только 0 или 1");
    this->BinarySize = BinarySize;
    this->dataBinary = new unsigned char[BinarySize];
    
    // Заполняем массив значением по умолчанию
    for (size_t i = 0; i < BinarySize; ++i) {
        this->dataBinary[i] = defaultValue;
    }
}

// Конструктор из списка инициализации (C++11)
Binary::Binary(const std::initializer_list<unsigned char>& initialValues) {
    
    BinarySize = initialValues.size();
    dataBinary = new unsigned char[BinarySize];
    
    // Копируем значения из списка инициализации
    size_t index = 0;
    //итерация в обратном порядке так как требет условие: младший бит - младший индекс
    for (auto iter = initialValues.end(); iter != initialValues.begin();) {
        --iter;
        unsigned char bit = *iter;
        if (bit != 0 && bit != 1) {
            delete [] dataBinary;
            throw std::invalid_argument("бит может быть только 0 или 1");
        }
        dataBinary[index++] = bit;
    }
}

// Конструктор из строки
Binary::Binary(const std::string& sourceString) {
    BinarySize = sourceString.size();
    dataBinary = new unsigned char[BinarySize];
    
    // Копируем символы из строки
    size_t j = 0;
    for (size_t i = BinarySize; i-- > 0;) {
        unsigned char bit_char = sourceString[i];
        if (bit_char != '0' && bit_char != '1') {
            delete [] dataBinary;
            throw std::invalid_argument("бит может быть только 0 или 1");
        }
        dataBinary[j] = bit_char - '0';
        j++;
    }
}

// Копирующий конструктор (глубокое копирование)
Binary::Binary(const Binary& other) {
    BinarySize = other.BinarySize;
    dataBinary = new unsigned char[BinarySize];
    
    // Глубокое копирование данных
    for (size_t i = 0; i < BinarySize; ++i) {
        dataBinary[i] = other.dataBinary[i];
    }
}

// Перемещающий конструктор (C++11) - "крадет" ресурсы
Binary::Binary(Binary&& other) noexcept {
    // "Крадем" ресурсы у другого объекта
    BinarySize = other.BinarySize;
    dataBinary = other.dataBinary;
    
    // Обнуляем другой объект, чтобы деструктор не освободил память
    other.BinarySize = 0;
    other.dataBinary = nullptr;
}

// === МЕТОДЫ ДОСТУПА ===
size_t Binary::getSize() const noexcept {
    return BinarySize;
}

unsigned char Binary::getBit(size_t index) const {
    if (index >= BinarySize)
        throw std::out_of_range("некорректный индекс");
    return dataBinary[index];
}

// === РЕАЛИЗАЦИЯ ОПЕРАЦИЙ ===

// Сложение массивов 
Binary Binary::add(const Binary& other) const {
    if (BinarySize != other.BinarySize) {
        throw std::length_error("числа разной длины");
    }
    unsigned char transfer_bit = 0;
    
    Binary new_arr(BinarySize, 0);
    for (size_t i = 0; i < BinarySize; ++i) {
        unsigned char res = dataBinary[i] + other.dataBinary[i] + transfer_bit;
        new_arr.dataBinary[i] = res % 2;
        transfer_bit = res / 2;
    }
    if (transfer_bit != 0) {
        throw std::overflow_error("переполнение при сложении");
    }
    return new_arr;
}

// Вычитание массивов (может выбрасывать исключение)
Binary Binary::sub(const Binary& other) const {
    if (BinarySize != other.BinarySize) {
        throw std::length_error("числа разной длины");
    }
    Binary new_arr(BinarySize, 0);       // результат той же длины
    unsigned char borrow = 0;

    for (size_t i = 0; i < BinarySize; ++i) {
        int diff = dataBinary[i] - other.dataBinary[i] - borrow;
 
        if (diff < 0) {
            diff += 2;       // "занимаем" единицу из старшего разряда
            borrow = 1;      // нужно учесть заимствование
        } else {
            borrow = 0;
        }

        new_arr.dataBinary[i] = diff; // сохраняем бит результата
    }
    if (borrow != 0) {
        throw std::runtime_error("результат вычитания отрицательный");
    }
    return new_arr;
}

// Соответствует логике оператора += (но возвращает новый объект)
Binary Binary::plus_assign(const Binary& other) const {
    return this->add(other); 
}

// Соответствует логике оператора -= (но возвращает новый объект)
Binary Binary::minus_assign(const Binary& other) const {
    return this->sub(other); 
}

Binary Binary::copy(const Binary& other) {
    if (this != &other) {
        // Освобождаем старую память
        delete[] dataBinary; 

        // Копируем размер и выделяем новую память
        BinarySize = other.BinarySize;
        dataBinary = new unsigned char[BinarySize];
        
        // Глубокое копирование данных
        for (size_t i = 0; i < BinarySize; ++i) {
            dataBinary[i] = other.dataBinary[i];
        }
    }
    return *this;
}

// Сравнение массивов по размеру
bool Binary::equals(const Binary& other) const {
    if (BinarySize != other.BinarySize) {
        return false;
    }
    for (std::size_t i = 0; i < BinarySize; ++i) {
        if (dataBinary[i] != other.dataBinary[i])
            return false;
    }

    return true;

}

bool Binary::greater(const Binary& other) const {
    for (size_t i = BinarySize; i-- > 0;) {
        if (dataBinary[i] > other.dataBinary[i])
            return true;
        if (dataBinary[i] < other.dataBinary[i])
            return false;
    }
    return false;
}

bool Binary::less(const Binary& other) const {
    for (size_t i = BinarySize; i-- > 0; ) {
        if (dataBinary[i] < other.dataBinary[i])
            return true;
        if (dataBinary[i] > other.dataBinary[i])
            return false;
    }
    return false;
}


// Вывод массива в поток
std::ostream& Binary::print(std::ostream& outputStream) const{
    for (size_t i = BinarySize; i-- > 0;) {
        outputStream << static_cast<int>(dataBinary[i]);
    }
    return outputStream;
}

// === РЕАЛИЗАЦИЯ ДЕСТРУКТОРА ===

// Деструктор - освобождает динамическую память
Binary::~Binary() noexcept {

    // Освобождаем память, если она была выделена
    if (dataBinary != nullptr) {
        delete[] dataBinary;
        dataBinary = nullptr;
    }
    
    // Обнуляем размер для безопасности
    BinarySize = 0;
}