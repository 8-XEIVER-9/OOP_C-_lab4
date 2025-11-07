// Этот файл должен быть включен в figure.h, т.к. содержит реализации шаблонов

template <Scalar T>
Figure<T>::operator double() const {
    return calcArea();
}

template <Scalar T>
size_t Figure<T>::getSize() const {
    return m_size;
}

template <Scalar T>
const Point<T>* Figure<T>::getPoints() const {
    return m_points.get();
}

template <Scalar T>
Figure<T>& Figure<T>::operator=(const Figure<T>& other) {
    if (this == &other)
        return *this;

    m_size = other.m_size;
    m_points = std::make_unique<Point<T>[]>(m_size);

    for (size_t i = 0; i < m_size; ++i)
        m_points[i] = other.m_points[i];
    return *this;
}

template <Scalar T>
Figure<T>& Figure<T>::operator=(Figure<T>&& other) noexcept {
    if (this == &other)
        return *this;

    m_points = std::move(other.m_points);
    m_size = other.m_size;
    other.m_size = 0;
    return *this;
}

template <Scalar T>
std::istream& operator>>(std::istream& is, Figure<T>& figure) {
    figure.read(is);
    return is;
}

template <Scalar T>
std::ostream& operator<<(std::ostream& os, const Figure<T>& figure) {
    figure.print(os);
    return os;
}
