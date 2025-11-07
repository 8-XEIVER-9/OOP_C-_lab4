#include <algorithm>
#include <cmath>

template <Scalar T>
Trapezoid<T>::Trapezoid() {
    m_size = 4;
    m_points = std::make_unique<Point<T>[]>(m_size);
}

template <Scalar T>
Trapezoid<T>::Trapezoid(const Point<T>& point1, const Point<T>& point2, const Point<T>& point3,
                     const Point<T>& point4) {
    m_size = 4;
    m_points = std::make_unique<Point<T>[]>(m_size);
    m_points[0] = point1;
    m_points[1] = point2;
    m_points[2] = point3;
    m_points[3] = point4;
}

template <Scalar T>
Trapezoid<T>::Trapezoid(const Trapezoid<T>& other) {
    m_size = other.m_size;
    m_points = std::make_unique<Point<T>[]>(m_size);

    for (size_t i = 0; i < m_size; ++i)
        m_points[i] = other.m_points[i];
}

template <Scalar T>
Point<T> Trapezoid<T>::getCenter() const {
    double cx = 0, cy = 0;

    for (size_t i = 0; i < m_size; ++i) {cx += m_points[i].x;
        cy += m_points[i].y;
    }

    return Point<T>{static_cast<T>(cx / m_size), static_cast<T>(cy / m_size)};
}

template <Scalar T>
double Trapezoid<T>::calcArea() const {
    // Формула из твоего файла
    double a = std::sqrt(std::pow(m_points[1].x - m_points[0].x, 2) +
                         std::pow(m_points[1].y - m_points[0].y, 2));
    double b = std::sqrt(std::pow(m_points[3].x - m_points[2].x, 2) +
                         std::pow(m_points[3].y - m_points[2].y, 2));

    double h = std::abs(m_points[0].y - m_points[2].y);
    return (a + b) / 2.0 * h;
}

template <Scalar T>
void Trapezoid<T>::print(std::ostream& os) const {
    for (size_t i = 0; i < m_size; ++i)
        os << "(" << m_points[i].x << "," << m_points[i].y << ") ";
}

template <Scalar T>
void Trapezoid<T>::read(std::istream& is) {
    m_size = 4;
    m_points = std::make_unique<Point<T>[]>(m_size);

    for (size_t i = 0; i < m_size; ++i)
        is >> m_points[i].x >> m_points[i].y;
}

template <Scalar T>
Trapezoid<T>& Trapezoid<T>::operator=(const Trapezoid<T>& other) {
    if (this == &other)
        return *this;

    Figure<T>::operator=(other);
    return *this;
}

template <Scalar T>
Trapezoid<T>& Trapezoid<T>::operator=(Trapezoid<T>&& other) noexcept {
    if (this == &other)
        return *this;

    Figure<T>::operator=(std::move(other));
    return *this;
}

template <Scalar T>
bool Trapezoid<T>::operator==(const Trapezoid<T>& other) const {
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
bool Trapezoid<T>::operator==(const Figure<T>& other) const {
    if (const Trapezoid<T>* trapezoid = dynamic_cast<const Trapezoid<T>*>(&other))
        return *this == *trapezoid;
    return false;
}

template <Scalar T>
std::shared_ptr<Figure<T>> Trapezoid<T>::clone() const {
    return std::make_shared<Trapezoid<T>>(*this);
}
