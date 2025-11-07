#pragma once

#include "point.h"
#include "figure.h"

template <Scalar T>
class Rhombus : public Figure<T> {
protected:
    double calcArea() const override;
    using Figure<T>::m_points;
    using Figure<T>::m_size;

public:
    
    Rhombus();

    Rhombus(const Point<T>& point1, const Point<T>& point2, const Point<T>& point3, const Point<T>& point4);

    Rhombus (const Rhombus<T>& other);

    Point<T> getCenter() const override;

    void print(std::ostream& os) const override;

    void read(std::istream& is) override;

    Rhombus<T>& operator=(const Rhombus<T>& other);
    Rhombus<T>& operator=(Rhombus<T>&& other) noexcept;

    std::shared_ptr<Figure<T>> clone() const override;

    bool operator==(const Rhombus<T>& other) const;
    bool operator==(const Figure<T>& other) const override;
};

#include "../src/rhombus.cpp" // Включаем .cpp для шаблонов
