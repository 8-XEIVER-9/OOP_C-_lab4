#include "../include/array.h"

void Array::resize(size_t newCapacity) {
    Figure** newFigures = new Figure*[newCapacity];
    
    for (size_t i = 0; i < m_size; ++i)
        newFigures[i] = m_figures[i];

    for (size_t i = m_size; i < newCapacity; ++i)
        newFigures[i] = nullptr;

    delete[] m_figures;

    m_figures = newFigures;
    m_capacity = newCapacity;
}

Array::Array(size_t capacity) : m_size(0), m_capacity(capacity) {
    m_figures = new Figure*[m_capacity];

    for (size_t i = 0; i < m_capacity; ++i)
        m_figures[i] = nullptr;
}

Array::Array(const Array& other) : m_size(other.m_size), m_capacity(other.m_capacity) {
    m_figures = new Figure*[m_capacity];

    for (size_t i = 0; i < m_size; ++i)
        m_figures[i] = other.m_figures[i]->clone().release();
}

Array::Array(Array&& other) noexcept
    : m_figures(other.m_figures), m_size(other.m_size), m_capacity(other.m_capacity) {
    other.m_figures = nullptr;
    other.m_size = 0;
    other.m_capacity = 0;
}

Array& Array::operator=(Array other) {
    std::swap(m_figures, other.m_figures);
    std::swap(m_size, other.m_size);
    std::swap(m_capacity, other.m_capacity);
    return *this;
}

Array& Array::operator=(Array&& other) noexcept {
    std::swap(m_figures, other.m_figures);
    std::swap(m_size, other.m_size);
    std::swap(m_capacity, other.m_capacity);
    return *this;
}

Array::~Array() {
    for (size_t i = 0; i < m_size; ++i)
        delete m_figures[i];

    delete[] m_figures;
}

void Array::addFigure(Figure* figure) {
    if (m_size >= m_capacity)
        resize(m_capacity * 2);

    m_figures[m_size++] = figure;
}

void Array::removeFigure(size_t index) {
    if (index >= m_size)
        return;

    delete m_figures[index];
    for (size_t i = index; i < m_size - 1; ++i)
        m_figures[i] = m_figures[i + 1];

    --m_size;
}

Figure* Array::getFigure(size_t index) const {
    if (index >= m_size)
        return nullptr;

    return m_figures[index];
}

size_t Array::getSize() const {
    return m_size;
}

size_t Array::getCapacity() const {
    return m_capacity;
}

double Array::calculateAllArea() const {
    double sum = 0;

    for (size_t i = 0; i < m_size; ++i)
        sum += static_cast<double>(*m_figures[i]);

    return sum;
}

void Array::printFigures() const {
    for (size_t i = 0; i < m_size; ++i) {
        std::cout << "Figure " << i + 1 << ": ";
        m_figures[i]->print(std::cout);

        Point center = m_figures[i]->getCenter();
        std::cout << "Center: (" << center.x << ", " << center.y << ") ";
        std::cout << "Area: " << static_cast<double>(*m_figures[i]) << std::endl;
    }
}

Figure* Array::operator[](size_t index) const {
    if (index >= m_size)
        return nullptr;
    return m_figures[index];
}