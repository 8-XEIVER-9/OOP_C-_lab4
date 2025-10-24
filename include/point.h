#pragma once

#include <iostream>

struct Point {
    double x{};
    double y{};

    Point(double x_val = 0.0, double y_val = 0.0) : x(x_val), y(y_val) {}

    bool operator==(const Point& other) const;
};

std::istream& operator>>(std::istream& is, Point& point);

std::ostream& operator<<(std::ostream& os, const Point& point);