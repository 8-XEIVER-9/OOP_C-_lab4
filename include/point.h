#pragma once

#include <iostream>
#include <concepts>

template <class T>
concept Scalar = std::is_scalar_v<T>;

template <Scalar T>
struct Point {
    T x{};
    T y{};

    Point(T x_val = 0.0, T y_val = 0.0) : x(x_val), y(y_val) {}

    bool operator==(const Point<T>& other) const {
        return x == other.x && y == other.y;
    }
};

template <Scalar T>
std::istream& operator>>(std::istream& is, Point<T>& point) {
    return is >> point.x >> point.y;
}

template <Scalar T>
std::ostream& operator<<(std::ostream& os, const Point<T>& point) {
    return os << "(" << point.x << ", " << point.y << ")";
}
