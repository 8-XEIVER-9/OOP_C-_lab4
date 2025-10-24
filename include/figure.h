#pragma once

#include <iostream>
#include <memory>

#include "point.h"

class Figure {
protected:
    Point* m_points = nullptr;
    size_t m_size = 0;
    
    virtual double calcArea() const = 0;

public:
    virtual ~Figure();

    virtual operator double() const;

    size_t getSize() const;

    const Point* getPoints() const;

    virtual Point getCenter() const = 0;

    virtual void print(std::ostream& os) const = 0;
    
    virtual void read(std::istream& is) = 0;

    Figure& operator=(const Figure& other); 
    Figure& operator=(Figure&& other) noexcept; 

    virtual bool operator==(const Figure& other) const = 0;
    virtual std::unique_ptr<Figure> clone() const = 0;

    friend std::istream& operator>>(std::istream& is, Figure& figure);
    friend std::ostream& operator<<(std::ostream& os, const Figure& figure);
};