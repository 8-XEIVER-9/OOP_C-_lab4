#include <algorithm>
#include <cmath>

// Расчет расстояния
template <Scalar T>
double dist(const Point<T>& p1, const Point<T>& p2) {
    return std::sqrt(std::pow(p1.x - p2.x, 2) + std::pow(p1.y - p2.y, 2));
}

template <Scalar T>
Rhombus<T>::Rhombus() {
    m_size = 4;
    m_points = std::make_unique<Point<T>[]>(m_size);
}

template <Scalar T>
Rhombus<T>::Rhombus(const Point<T>& point1, const Point<T>& point2, const Point<T>& point3,
                   const Point<T>& point4) {
    m_size = 4;
    m_points = std::make_unique<Point<T>[]>(m_size);
    m_points[0] = point1;
    m_points[1] = point2;
    m_points[2] = point3;
    m_points[3] = point4;
}template <Scalar T>
Rhombus<T>::Rhombus(const Rhombus<T>& other) {
    m_size = other.m_size;
    m_points = std::make_unique<Point<T>[]>(m_size);

    for (size_t i = 0; i < m_size; ++i)
        m_points[i] = other.m_points[i];
}

template <Scalar T>
Point<T> Rhombus<T>::getCenter() const {
    double cx = 0, cy = 0;

    for (size_t i = 0; i < m_size; ++i) {
        cx += m_points[i].x;
        cy += m_points[i].y;
    }

    return Point<T>{static_cast<T>(cx / m_size), static_cast<T>(cy / m_size)};
}

template <Scalar T>
double Rhombus<T>::calcArea() const {
    // Площадь ромба = (d1 * d2) / 2
    // Предполагаем, что точки 0 и 2, 1 и 3 - противоположные
    double d1 = dist(m_points[0], m_points[2]);
    double d2 = dist(m_points[1], m_points[3]);
    return (d1 * d2) / 2.0;
}

template <Scalar T>
void Rhombus<T>::print(std::ostream& os) const {
    for (size_t i = 0; i < m_size; ++i)
        os << "(" << m_points[i].x << "," << m_points[i].y << ") ";
}

template <Scalar T>
void Rhombus<T>::read(std::istream& is) {
    m_size = 4;
    m_points = std::make_unique<Point<T>[]>(m_size);

    for (size_t i = 0; i < m_size; ++i)
        is >> m_points[i].x >> m_points[i].y;
}

template <Scalar T>
Rhombus<T>& Rhombus<T>::operator=(const Rhombus<T>& other) {
    if (this == &other)
        return *this;

    Figure<T>::operator=(other);
    return *this;
}

template <Scalar T>
Rhombus<T>& Rhombus<T>::operator=(Rhombus<T>&& other) noexcept {
    if (this == &other)
        return *this;

    Figure<T>::operator=(std::move(other));
    return *this;
}

template <Scalar T>
bool Rhombus<T>::operator==(const Rhombus<T>& other) const {
    if (m_size != other.m_size)
        return false;

    Point<T> sorted1[4];
    Point<T> sorted2[4];
    std::copy(m_points.get(), m_points.get() + m_size, sorted1);
    std::copy(other.m_points.get(), other.m_points.get() + other.m_size, sorted2);

    auto cmp = [](const Point<T>& a, const Point<T>& b) {
        return (a.x < b.x) || (a.x == b.x && a.y < b.y);
    };

    std::sort(sorted1, sorted1 + m_size, cmp);
    std::sort(sorted2, sorted2 + m_size, cmp);

    for (size_t i = 0; i < m_size; ++i)
        if (!(sorted1[i] == sorted2[i]))
            return false;

    return true;
}

template <Scalar T>
bool Rhombus<T>::operator==(const Figure<T>& other) const {
    if (const Rhombus<T>* rhombus = dynamic_cast<const Rhombus<T>*>(&other))
        return *this == *rhombus;
    return false;
}

template <Scalar T>
std::shared_ptr<Figure<T>> Rhombus<T>::clone() const {
    return std::make_shared<Rhombus<T>>(*this);
}
