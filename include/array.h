#pragma once

#include <iostream>
#include <memory>
#include "figure.h"

template <Scalar T>
class Array {
private:
    
    std::shared_ptr<Figure<T>>* m_figures;
    size_t m_size;
    size_t m_capacity;

    void resize(size_t newCapacity);

public:
    
    ~Array();

    explicit Array(size_t capacity = 2);

    Array(const Array<T>& other);

    Array(Array<T>&& other) noexcept;

    Array<T>& operator=(Array<T> other); 
    Array<T>& operator=(Array<T>&& other) noexcept;

    void addFigure(std::shared_ptr<Figure<T>> figure);

    void removeFigure(size_t index);

    std::shared_ptr<Figure<T>> getFigure(size_t index) const;

    size_t getSize() const;
    
    size_t getCapacity() const;

    double calculateAllArea() const;

    void printFigures() const;

    std::shared_ptr<Figure<T>> operator[](size_t index) const;
};

#include "../src/array.cpp" // Включаем .cpp для шаблонов
