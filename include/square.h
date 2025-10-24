#pragma once

#include <iostream>
#include "point.h"
#include "figure.h"

class Square : public Figure {
protected:
    double calcArea() const override;

public:
    
    Square();

    Square(const Point& point1, const Point& point2, const Point& point3, const Point& point4);

    Square (const Square& other);

    Point getCenter() const override;

    void print(std::ostream& os) const override;

    void read(std::istream& is) override;

    Square& operator=(const Square& other);
    Square& operator=(Square&& other) noexcept;

    std::unique_ptr<Figure> clone() const override;

    bool operator==(const Square& other) const;
    bool operator==(const Figure& other) const override;
};