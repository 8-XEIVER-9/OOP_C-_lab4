#include <iostream>
#include <memory>
#include "include/array.h"
#include "include/rectangle.h"
#include "include/trapezoid.h"
#include "include/rhombus.h"

int main() {
    try {
        std::cout << "--- Тестируем Array<double> ---" << std::endl;
        
        // Создаем массив (R6)
        Array<double> arr_double(2);

        // Добавляем фигуры (R10)
        arr_double.addFigure(
            std::make_shared<Rectangle<double>>(
                Point<double>{0, 0}, Point<double>{2, 0}, Point<double>{2, 2}, Point<double>{0, 2}
            )
        );

        arr_double.addFigure(
            std::make_shared<Trapezoid<double>>(
                Point<double>{1, 1}, Point<double>{4, 1}, Point<double>{5, 3}, Point<double>{0, 3}
            )
        );

        // Тестируем resize()
        arr_double.addFigure(
            std::make_shared<Rhombus<double>>(
                Point<double>{5, 0}, Point<double>{7, 2}, Point<double>{5, 4}, Point<double>{3, 2}
            )
        );

        // Печатаем инфу по R10
        std::cout << "Массив после добавления 3х фигур (емкость должна была увеличиться):" << std::endl;
        arr_double.printFigures();

        // Тестируем общую площадь (R11)
        std::cout << "\nОбщая площадь: " << arr_double.calculateAllArea() << std::endl;

        // Тестируем удаление (R12)
        std::cout << "\n--- Удаляем фигуру с индексом 1 (Трапецию) ---" << std::endl;
        arr_double.removeFigure(1);
        arr_double.printFigures();

        // --- Тестируем Array<int> (R13) ---
        std::cout << "\n\n--- Тестируем Array<int> ---" << std::endl;
        Array<int> arr_int(1);
        arr_int.addFigure(
            std::make_shared<Rectangle<int>>(
                Point<int>{0, 0}, Point<int>{10, 0}, Point<int>{10, 10}, Point<int>{0, 10}
            )
        );
        arr_int.printFigures();
        
        // --- Тестируем ввод с std::cin (R8) ---
        std::cout << "\n\n--- Тестируем std::cin ---" << std::endl;
        std::cout << "Введите 4 пары (x y) для нового Прямоугольника (double):" << std::endl;
        
        std::shared_ptr<Figure<double>> user_fig = std::make_shared<Rectangle<double>>();
        std::cin >> *user_fig; // Тестируем operator>>
        
        arr_double.addFigure(user_fig);
        std::cout << "\nМассив double после добавления фигуры из cin:" << std::endl;
        arr_double.printFigures();


    } catch (const std::exception& e) {
        std::cerr << "Поймали исключение: " << e.what() << std::endl;
    }

    return 0;
}
