#pragma once

#include "point.h"
#include "figure.h"

template <Scalar T>
class Trapezoid : public Figure<T> {
protected:
    double calcArea() const override;
    using Figure<T>::m_points;
    using Figure<T>::m_size;

public:
    
    Trapezoid();

    Trapezoid(const Point<T>& point1, const Point<T>& point2, const Point<T>& point3, const Point<T>& point4);

    Trapezoid (const Trapezoid<T>& other);

    Point<T> getCenter() const override;

    void print(std::ostream& os) const override;

    void read(std::istream& is) override;

    Trapezoid<T>& operator=(const Trapezoid<T>& other);
    Trapezoid<T>& operator=(Trapezoid<T>&& other) noexcept;

    std::shared_ptr<Figure<T>> clone() const override;

    bool operator==(const Trapezoid<T>& other) const;
    bool operator==(const Figure<T>& other) const override;
};

#include "../src/trapezoid.cpp"
