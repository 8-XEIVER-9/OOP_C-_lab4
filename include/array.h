#pragma once

#include <iostream>

#include "figure.h"

class Array {
private:
    
    Figure** m_figures;
    size_t m_size;
    size_t m_capacity;

    void resize(size_t newCapacity);

public:
    
    ~Array();

    explicit Array(size_t capacity = 2);

    Array(const Array& other);

    Array(Array&& other) noexcept;

    Array& operator=(Array other); 
    Array& operator=(Array&& other) noexcept;

    void addFigure(Figure* figure);

    void removeFigure(size_t index);

    Figure* getFigure(size_t index) const;

    size_t getSize() const;
    
    size_t getCapacity() const;

    double calculateAllArea() const;

    void printFigures() const;

    Figure* operator[](size_t index) const;
};