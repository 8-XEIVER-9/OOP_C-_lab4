#include "gtest/gtest.h"
#include <memory>

// Подключаем все наши хэдеры
#include "point.h"
#include "rectangle.h"
#include "rhombus.h"
#include "trapezoid.h"
#include "array.h"

// Используем double для всех тестов
using T = double;

// --- Тесты для Point ---
TEST(PointTest, ConstructorAndEquality) {
    Point<T> p1(1.5, 2.5);
    Point<T> p2(1.5, 2.5);
    Point<T> p3(0, 0);
    
    ASSERT_EQ(p1.x, 1.5);
    ASSERT_EQ(p1.y, 2.5);
    ASSERT_EQ(p1, p2);
    ASSERT_FALSE(p1 == p3);
}

// --- Тесты для Фигур ---
TEST(FigureTest, Rectangle) {
    auto rect = std::make_shared<Rectangle<T>>(
        Point<T>{0, 0}, Point<T>{4, 0}, Point<T>{4, 2}, Point<T>{0, 2}
    );
    
    Point<T> center = rect->getCenter();
    double area = static_cast<double>(*rect); // operator double()
    
    ASSERT_EQ(center, (Point<T>{2.0, 1.0}));
    ASSERT_DOUBLE_EQ(area, 8.0);
}

TEST(FigureTest, Rhombus) {
    // Ромб с диагоналями 6 (по X) и 4 (по Y)
    auto rhombus = std::make_shared<Rhombus<T>>(
        Point<T>{3, 0}, Point<T>{6, 2}, Point<T>{3, 4}, Point<T>{0, 2}
    );
    
    Point<T> center = rhombus->getCenter();
    double area = *rhombus; // Тестируем operator double
    
    ASSERT_EQ(center, (Point<T>{3.0, 2.0}));
    // Площадь = (d1 * d2) / 2 = (6 * 4) / 2 = 12
    ASSERT_DOUBLE_EQ(area, 12.0);
}

TEST(FigureTest, Trapezoid) {
    auto trap = std::make_shared<Trapezoid<T>>(
        Point<T>{0, 0}, Point<T>{5, 0}, Point<T>{3, 2}, Point<T>{1, 2}
    );
    
    Point<T> center = trap->getCenter();
    double area = *trap;
    
    ASSERT_EQ(center, (Point<T>{2.25, 1.0}));
    ASSERT_DOUBLE_EQ(area, 7.0);
}

// --- Тесты для Array ---
TEST(ArrayTest, ConstructorAndAdd) {
    Array<T> arr(2); // capacity = 2
    ASSERT_EQ(arr.getSize(), 0);
    ASSERT_EQ(arr.getCapacity(), 2);
    
    auto rect = std::make_shared<Rectangle<T>>(
        Point<T>{0, 0}, Point<T>{1, 0}, Point<T>{1, 1}, Point<T>{0, 1}
    );
    arr.addFigure(rect);
    
    ASSERT_EQ(arr.getSize(), 1);
    ASSERT_EQ(arr[0], rect);
}

TEST(ArrayTest, Resize) {
    Array<T> arr(1); // capacity = 1
    ASSERT_EQ(arr.getCapacity(), 1);
    
    arr.addFigure(std::make_shared<Rectangle<T>>()); // size 1
    arr.addFigure(std::make_shared<Rhombus<T>>());   // size 2, triggers resize
    
    ASSERT_EQ(arr.getSize(), 2);
    ASSERT_EQ(arr.getCapacity(), 2); // (1 * 2)
    
    arr.addFigure(std::make_shared<Trapezoid<T>>()); // size 3, triggers resize
    
    ASSERT_EQ(arr.getSize(), 3);
    ASSERT_EQ(arr.getCapacity(), 4); // (2 * 2)
}

TEST(ArrayTest, RemoveFigure) {
    Array<T> arr(2);
    auto rect1 = std::make_shared<Rectangle<T>>(Point<T>{0,0}, Point<T>{1,0}, Point<T>{1,1}, Point<T>{0,1});
    auto trap = std::make_shared<Trapezoid<T>>(Point<T>{0,0}, Point<T>{2,0}, Point<T>{2,1}, Point<T>{0,1});
    auto rect2 = std::make_shared<Rectangle<T>>(Point<T>{0,0}, Point<T>{3,0}, Point<T>{3,1}, Point<T>{0,1});
    
    arr.addFigure(rect1); // index 0
    arr.addFigure(trap);  // index 1
    arr.addFigure(rect2); // index 2
    
    ASSERT_EQ(arr.getSize(), 3);
    
    // Удаляем средний (trap)
    arr.removeFigure(1);
    
    ASSERT_EQ(arr.getSize(), 2);
    ASSERT_EQ(arr[0], rect1); // rect1 на месте
    ASSERT_EQ(arr[1], rect2); // rect2 сместился на index 1
}


TEST(ArrayTest, CalculateAllArea) {
    Array<T> arr(2);
    
    // rect1, area = 4.0
    arr.addFigure(std::make_shared<Rectangle<T>>(
        Point<T>{0, 0}, Point<T>{2, 0}, Point<T>{2, 2}, Point<T>{0, 2}
    )); 
    // rhombus, area = 12.0
    arr.addFigure(std::make_shared<Rhombus<T>>(
        Point<T>{3, 0}, Point<T>{6, 2}, Point<T>{3, 4}, Point<T>{0, 2}
    ));
    
    ASSERT_DOUBLE_EQ(arr.calculateAllArea(), 16.0);
    
    // Добавляем еще одну
    // rect2, area = 1.0
    arr.addFigure(std::make_shared<Rectangle<T>>(
        Point<T>{0, 0}, Point<T>{1, 0}, Point<T>{1, 1}, Point<T>{0, 1}
    ));
    
    ASSERT_DOUBLE_EQ(arr.calculateAllArea(), 17.0);
}
