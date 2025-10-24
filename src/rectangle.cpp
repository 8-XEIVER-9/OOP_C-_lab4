#include "../include/rectangle.h"

#include <algorithm>
#include <cmath>

Rectangle::Rectangle() {
    m_size = 4;
    m_points = new Point[m_size];
}

Rectangle::Rectangle(const Point& point1, const Point& point2, const Point& point3,
                     const Point& point4) {
    m_size = 4;
    m_points = new Point[m_size]{point1, point2, point3, point4};
}

Rectangle::Rectangle(const Rectangle& other) {
    m_size = other.m_size;
    m_points = new Point[m_size];

    for (size_t i = 0; i < m_size; ++i)
        m_points[i] = other.m_points[i];
}

Point Rectangle::getCenter() const {
    double cx = 0, cy = 0;

    for (size_t i = 0; i < m_size; ++i) {
        cx += m_points[i].x;
        cy += m_points[i].y;
    }

    return Point{cx / m_size, cy / m_size};
}

double Rectangle::calcArea() const {
    double width = std::sqrt(std::pow(m_points[1].x - m_points[0].x, 2) +
                             std::pow(m_points[1].y - m_points[0].y, 2));
    double height = std::sqrt(std::pow(m_points[3].x - m_points[0].x, 2) +
                              std::pow(m_points[3].y - m_points[0].y, 2));
    return width * height;
}

void Rectangle::print(std::ostream& os) const {
    for (size_t i = 0; i < m_size; ++i)
        os << "(" << m_points[i].x << "," << m_points[i].y << ") ";
}

void Rectangle::read(std::istream& is) {
    if (m_points)
        delete[] m_points;

    m_size = 4;
    m_points = new Point[m_size];

    for (size_t i = 0; i < m_size; ++i)
        is >> m_points[i].x >> m_points[i].y;
}

Rectangle& Rectangle::operator=(const Rectangle& other) {
    if (this == &other)
        return *this;

    Figure::operator=(other);
    return *this;
}

Rectangle& Rectangle::operator=(Rectangle&& other) noexcept {
    if (this == &other)
        return *this;

    Figure::operator=(std::move(other));
    return *this;
}

bool Rectangle::operator==(const Rectangle& other) const {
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

bool Rectangle::operator==(const Figure& other) const {
    if (const Rectangle* rectangle = dynamic_cast<const Rectangle*>(&other))
        return *this == *rectangle;
    return false;
}

std::unique_ptr<Figure> Rectangle::clone() const {
    return std::unique_ptr<Figure>(new Rectangle(*this));
}