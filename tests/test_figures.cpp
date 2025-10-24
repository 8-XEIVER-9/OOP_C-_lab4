#include "gtest/gtest.h"
#include "../include/point.h"
#include "../include/figure.h"
#include "../include/array.h"
#include "../include/rectangle.h"
#include "../include/square.h"
#include "../include/trapezoid.h"

#include <sstream>
#include <cmath>
#include <memory>

// Эпсилон для сравнения чисел с плавающей точкой
const double EPSILON = 1e-6;

// --- Point Tests ---
TEST(PointTest, Equality) {
    Point p1 = {1.0, 2.0};
    Point p2 = {1.0, 2.0};
    Point p3 = {2.0, 1.0};
    
    ASSERT_TRUE(p1 == p2);
    ASSERT_FALSE(p1 == p3);
}

// --- Square Tests ---
TEST(SquareTest, AreaCalculation) {
    // Сторона 2.0, площадь 4.0
    Point p1 = {0.0, 0.0};
    Point p2 = {2.0, 0.0};
    Point p3 = {2.0, 2.0};
    Point p4 = {0.0, 2.0};
    Square sq(p1, p2, p3, p4);
    
    ASSERT_NEAR(static_cast<double>(sq), 4.0, EPSILON);
}

TEST(SquareTest, CenterCalculation) {
    Point p1 = {1.0, 1.0};
    Point p2 = {3.0, 1.0};
    Point p3 = {3.0, 3.0};
    Point p4 = {1.0, 3.0};
    Square sq(p1, p2, p3, p4);
    
    Point center = sq.getCenter();
    ASSERT_NEAR(center.x, 2.0, EPSILON);
    ASSERT_NEAR(center.y, 2.0, EPSILON);
}

TEST(SquareTest, CopyAndAssignment) {
    Point p1 = {0.0, 0.0};
    Point p2 = {1.0, 0.0};
    Point p3 = {1.0, 1.0};
    Point p4 = {0.0, 1.0};
    Square original(p1, p2, p3, p4);

    // Копирование
    Square copy = original;
    ASSERT_TRUE(original == copy);

    // Присваивание
    Square assigned;
    assigned = original;
    ASSERT_TRUE(original == assigned);
}

// --- Rectangle Tests ---
TEST(RectangleTest, AreaCalculation) {
    // Стороны 3.0 и 2.0, площадь 6.0
    Point p1 = {0.0, 0.0};
    Point p2 = {3.0, 0.0};
    Point p3 = {3.0, 2.0};
    Point p4 = {0.0, 2.0};
    Rectangle rect(p1, p2, p3, p4);
    
    ASSERT_NEAR(static_cast<double>(rect), 6.0, EPSILON);
}

// --- Trapezoid Tests ---
TEST(TrapezoidTest, AreaCalculation) {
    // Основания a=2, b=4, высота h=3. Площадь: (2+4)/2 * 3 = 9
    Point p1 = {1.0, 0.0};
    Point p2 = {3.0, 0.0}; // Нижнее основание 2
    Point p3 = {0.0, 3.0};
    Point p4 = {4.0, 3.0}; // Верхнее основание 4. (Трапеция должна иметь параллельные стороны, здесь p1-p2 || p3-p4)
    Trapezoid trap(p1, p2, p4, p3); // порядок точек для формулы: p1, p2, p4, p3.
    
    // Переопределим точки для более простого примера, где P1-P2 параллельно P3-P4
    Point t1 = {1.0, 0.0}; 
    Point t2 = {4.0, 0.0}; // Основание 3.0
    Point t3 = {2.0, 3.0}; 
    Point t4 = {3.0, 3.0}; // Основание 1.0. Высота 3.0
    // Площадь (3.0 + 1.0) / 2 * 3.0 = 6.0
    Trapezoid correct_trap(t1, t2, t4, t3); 

    ASSERT_NEAR(static_cast<double>(correct_trap), 6.0, EPSILON);
}

// --- Array Tests ---
TEST(ArrayTest, AddAndRemove) {
    Array arr(1);
    
    Figure* sq1 = new Square({0, 0}, {1, 0}, {1, 1}, {0, 1}); // Area 1
    Figure* sq2 = new Square({0, 0}, {2, 0}, {2, 2}, {0, 2}); // Area 4

    arr.addFigure(sq1);
    ASSERT_EQ(arr.getSize(), 1);
    ASSERT_NEAR(arr.calculateAllArea(), 1.0, EPSILON);

    arr.addFigure(sq2);
    ASSERT_EQ(arr.getSize(), 2);
    ASSERT_NEAR(arr.calculateAllArea(), 5.0, EPSILON);

    arr.removeFigure(0); // Удаляем sq1 (Area 1)
    ASSERT_EQ(arr.getSize(), 1);
    ASSERT_NEAR(arr.calculateAllArea(), 4.0, EPSILON);

    // sq2 должен быть на месте 0
    ASSERT_TRUE(arr.getFigure(0) != nullptr);
    ASSERT_NEAR(static_cast<double>(*arr.getFigure(0)), 4.0, EPSILON);
}

TEST(ArrayTest, DeepCopy) {
    Array original(1);
    Figure* sq = new Square({0, 0}, {1, 0}, {1, 1}, {0, 1});
    original.addFigure(sq);
    
    Array copied = original;

    // Проверяем, что объекты идентичны
    ASSERT_EQ(original.getSize(), 1);
    ASSERT_EQ(copied.getSize(), 1);
    ASSERT_TRUE(*original.getFigure(0) == *copied.getFigure(0));
    
    // Проверяем, что это глубокая копия (разные указатели)
    ASSERT_NE(original.getFigure(0), copied.getFigure(0));
}

TEST(ArrayTest, TotalArea) {
    Array arr(3);
    Figure* sq = new Square({0, 0}, {1, 0}, {1, 1}, {0, 1}); // Area 1
    Figure* rect = new Rectangle({0, 0}, {3, 0}, {3, 2}, {0, 2}); // Area 6
    
    arr.addFigure(sq);
    arr.addFigure(rect);
    
    ASSERT_NEAR(arr.calculateAllArea(), 7.0, EPSILON);
}