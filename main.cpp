#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>

#include "gtest/gtest.h"
#include "include/point.h"
#include "include/figure.h"
#include "include/array.h"
#include "include/rectangle.h"
#include "include/square.h"
#include "include/trapezoid.h"

using namespace std;

void printMenu() {
    cout << "\n============================================\n";
    cout << "Выберите действие:\n";
    cout << "1. Добавить фигуру (Квадрат/Прямоугольник/Трапеция)\n";
    cout << "2. Удалить фигуру по индексу\n";
    cout << "3. Вывести все фигуры и их свойства\n";
    cout << "4. Вывести общую площадь всех фигур\n";
    cout << "0. Выход\n";
    cout << "============================================\n";
    cout << ">> ";
}

void addFigure(Array& arr) {
    int choice;
    cout << "Выберите тип фигуры (1: Квадрат, 2: Прямоугольник, 3: Трапеция): ";
    cin >> choice;

    unique_ptr<Figure> figure;

    switch (choice) {
        case 1:
            figure.reset(new Square());
            cout << "Введите 4 пары координат (x y) для Квадрата:\n";
            break;
        case 2:
            figure.reset(new Rectangle());
            cout << "Введите 4 пары координат (x y) для Прямоугольника:\n";
            break;
        case 3:
            figure.reset(new Trapezoid());
            cout << "Введите 4 пары координат (x y) для Трапеции:\n";
            break;
        default:
            cout << "Неверный выбор.\n";
            return;
    }

    try {
        if (figure) {
            cin >> *figure; 
            arr.addFigure(figure.release()); 
            cout << "Фигура успешно добавлена!\n";
        }
    } catch (const exception& e) {
        cout << "Ошибка ввода: " << e.what() << "\n";
    }
}

void removeFigure(Array& arr) {
    size_t index;
    if (arr.getSize() == 0) {
        cout << "Массив фигур пуст.\n";
        return;
    }
    cout << "Введите индекс фигуры для удаления (0 до " << arr.getSize() - 1 << "): ";
    if (!(cin >> index)) {
        cout << "Некорректный ввод.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    
    if (index < arr.getSize()) {
        arr.removeFigure(index);
        cout << "Фигура под индексом " << index << " удалена.\n";
    } else {
        cout << "Неверный индекс.\n";
    }
}

int main() {
    // Устанавливаем русский язык для потоков, если возможно
    setlocale(LC_ALL, "ru_RU.UTF-8"); 

    Array figureArray;
    int choice;

    do {
        printMenu();
        if (!(cin >> choice)) {
            // Обработка ошибки ввода
            cout << "Некорректный ввод. Выход.\n";
            break;
        }

        switch (choice) {
            case 1:
                addFigure(figureArray);
                break;
            case 2:
                removeFigure(figureArray);
                break;
            case 3:
                cout << "\n--- Список фигур ---\n";
                figureArray.printFigures();
                cout << "----------------------\n";
                break;
            case 4:
                cout << "\nОбщая площадь всех фигур: " << figureArray.calculateAllArea() << "\n";
                break;
            case 0:
                cout << "Выход из программы.\n";
                break;
            default:
                cout << "Неверный пункт меню. Попробуйте еще раз.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}