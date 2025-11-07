#pragma once

#include "point.h"
#include "figure.h"

template <Scalar T>
class Rectangle : public Figure<T> {
protected:
    double calcArea() const override;
    using Figure<T>::m_points; // Делаем m_points видимым
    using Figure<T>::m_size;

public:
    
    Rectangle();

    Rectangle(const Point<T>& point1, const Point<T>& point2, const Point<T>& point3, const Point<T>& point4);

    Rectangle (const Rectangle<T>& other);

    Point<T> getCenter() const override;

    void print(std::ostream& os) const override;

    void read(std::istream& is) override;

    Rectangle<T>& operator=(const Rectangle<T>& other);
    Rectangle<T>& operator=(Rectangle<T>&& other) noexcept;

    std::shared_ptr<Figure<T>> clone() const override;

    bool operator==(const Rectangle<T>& other) const;
    bool operator==(const Figure<T>& other) const override;
};

#include "../src/rectangle.cpp" // Включаем .cpp для шаблонов
