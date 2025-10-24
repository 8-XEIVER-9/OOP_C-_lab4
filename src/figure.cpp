#include "../include/figure.h"

Figure::~Figure() {
    delete[] m_points;
}

Figure::operator double() const {
    return calcArea();
}

size_t Figure::getSize() const {
    return m_size;
}

const Point* Figure::getPoints() const {
    return m_points;
}

Figure& Figure::operator=(const Figure& other) {
    if (this == &other)
        return *this;

    delete[] m_points;
    m_size = other.m_size;
    m_points = new Point[m_size];

    for (size_t i = 0; i < m_size; ++i)
        m_points[i] = other.m_points[i];
    return *this;
}

Figure& Figure::operator=(Figure&& other) noexcept {
    if (this == &other)
        return *this;

    delete[] m_points;
    m_points = other.m_points;
    m_size = other.m_size;

    other.m_points = nullptr;
    other.m_size = 0;
    return *this;
}

std::istream& operator>>(std::istream& is, Figure& figure) {
    figure.read(is);
    return is;
}

std::ostream& operator<<(std::ostream& os, const Figure& figure) {
    figure.print(os);
    return os;
}