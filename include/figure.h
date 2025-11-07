#pragma once

#include <iostream>
#include <memory>

#include "point.h"

template <Scalar T>
class Figure {
protected:
    std::unique_ptr<Point<T>[]> m_points;
    size_t m_size = 0;
    
    virtual double calcArea() const = 0;

public:
    virtual ~Figure() = default;

    virtual operator double() const;

    size_t getSize() const;

    const Point<T>* getPoints() const;

    virtual Point<T> getCenter() const = 0;

    virtual void print(std::ostream& os) const = 0;
    
    virtual void read(std::istream& is) = 0;Figure<T>& operator=(const Figure<T>& other); 
    Figure<T>& operator=(Figure<T>&& other) noexcept; 

    virtual bool operator==(const Figure<T>& other) const = 0;
    virtual std::shared_ptr<Figure<T>> clone() const = 0;

    template <Scalar U>
    friend std::istream& operator>>(std::istream& is, Figure<U>& figure);
    
    template <Scalar U>
    friend std::ostream& operator<<(std::ostream& os, const Figure<U>& figure);
};

#include "../src/figure.cpp" // Включаем .cpp для шаблонов
