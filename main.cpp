#include <iostream>
#include "include/binary.h" // Подключаем ваш класс

// Главная функция, точка входа
int main() {
    std::cout << "--- Демонстрация класса Binary ---\n";
    
    // Пример использования:
    try {
        Binary b1("101"); // Число 5
        Binary b2("011"); // Число 3
        
        std::cout << "B1: ";
        b1.print(std::cout) << std::endl; // Вывод: 101
        
        Binary sum = b1.add(b2); // Сложение
        std::cout << "B1 + B2 = ";
        sum.print(std::cout) << std::endl; // Вывод: 1000 (8)

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
    
    return 0;
}