#include "../include/square.h"

#include <algorithm>
#include <cmath>

Square::Square() {
    m_size = 4;
    m_points = new Point[m_size];
}

Square::Square(const Point& point1, const Point& point2, const Point& point3, const Point& point4) {
    m_size = 4;
    m_points = new Point[m_size]{point1, point2, point3, point4};
}

Square::Square(const Square& other) {
    m_size = other.m_size;
    m_points = new Point[m_size];

    for (size_t i = 0; i < m_size; ++i)
        m_points[i] = other.m_points[i];
}

Point Square::getCenter() const {
    double cx = 0, cy = 0;

    for (size_t i = 0; i < m_size; ++i) {
        cx += m_points[i].x;
        cy += m_points[i].y;
    }

    return Point{cx / m_size, cy / m_size};
}

double Square::calcArea() const {
    double dx = m_points[1].x - m_points[0].x;
    double dy = m_points[1].y - m_points[0].y;

    double side = std::sqrt(dx * dx + dy * dy);
    return side * side;
}

void Square::print(std::ostream& os) const {
    for (size_t i = 0; i < m_size; ++i)
        os << "(" << m_points[i].x << "," << m_points[i].y << ") ";
}

void Square::read(std::istream& is) {
    if (m_points)
        delete[] m_points;

    m_size = 4;
    m_points = new Point[m_size];

    for (size_t i = 0; i < m_size; ++i)
        is >> m_points[i].x >> m_points[i].y;
}

Square& Square::operator=(const Square& other) {
    if (this == &other)
        return *this;

    Figure::operator=(other);
    return *this;
}

Square& Square::operator=(Square&& other) noexcept {
    if (this == &other)
        return *this;

    Figure::operator=(std::move(other));
    return *this;
}

bool Square::operator==(const Square& other) const {
    if (m_size != other.m_size)
        return false;

    Point sorted1[4];
    Point sorted2[4];
    std::copy(m_points, m_points + m_size, sorted1);
    std::copy(other.m_points, other.m_points + other.m_size, sorted2);

    auto cmp = [](const Point& a, const Point& b) {
        return (a.x < b.x) || (a.x == b.x && a.y < b.y);
    };

    std::sort(sorted1, sorted1 + m_size, cmp);
    std::sort(sorted2, sorted2 + m_size, cmp);

    for (size_t i = 0; i < m_size; ++i)
        if (!(sorted1[i] == sorted2[i]))
            return false;

    return true;
}

bool Square::operator==(const Figure& other) const {
    if (const Square* square = dynamic_cast<const Square*>(&other))
        return *this == *square;
    return false;
}

std::unique_ptr<Figure> Square::clone() const {
    return std::unique_ptr<Figure>(new Square(*this));
}