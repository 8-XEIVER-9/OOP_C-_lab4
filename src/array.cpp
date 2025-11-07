template <Scalar T>
void Array<T>::resize(size_t newCapacity) {
    std::shared_ptr<Figure<T>>* newFigures = new std::shared_ptr<Figure<T>>[newCapacity];
    
    for (size_t i = 0; i < m_size; ++i)
        newFigures[i] = m_figures[i]; // shared_ptr просто копируется

    delete[] m_figures;

    m_figures = newFigures;
    m_capacity = newCapacity;
}template <Scalar T>
Array<T>::Array(size_t capacity) : m_size(0), m_capacity(capacity) {
    m_figures = new std::shared_ptr<Figure<T>>[m_capacity];
}

template <Scalar T>
Array<T>::Array(const Array<T>& other) : m_size(other.m_size), m_capacity(other.m_capacity) {
    m_figures = new std::shared_ptr<Figure<T>>[m_capacity];

    for (size_t i = 0; i < m_size; ++i)
        m_figures[i] = other.m_figures[i]->clone(); // clone() возвращает shared_ptr
}

template <Scalar T>
Array<T>::Array(Array<T>&& other) noexcept
    : m_figures(other.m_figures), m_size(other.m_size), m_capacity(other.m_capacity) {
    other.m_figures = nullptr;
    other.m_size = 0;
    other.m_capacity = 0;
}

template <Scalar T>
Array<T>& Array<T>::operator=(Array<T> other) {
    std::swap(m_figures, other.m_figures);
    std::swap(m_size, other.m_size);
    std::swap(m_capacity, other.m_capacity);
    return *this;
}

template <Scalar T>
Array<T>& Array<T>::operator=(Array<T>&& other) noexcept {
    std::swap(m_figures, other.m_figures);
    std::swap(m_size, other.m_size);
    std::swap(m_capacity, other.m_capacity);
    return *this;
}

template <Scalar T>
Array<T>::~Array() {
    delete[] m_figures;
}

template <Scalar T>
void Array<T>::addFigure(std::shared_ptr<Figure<T>> figure) {
    if (m_size >= m_capacity)
        resize(m_capacity * 2);

    m_figures[m_size++] = figure;
}

template <Scalar T>
void Array<T>::removeFigure(size_t index) {
    if (index >= m_size)
        return;

    for (size_t i = index; i < m_size - 1; ++i)
        m_figures[i] = m_figures[i + 1];

    m_figures[m_size - 1] = nullptr; 
    --m_size;
}

template <Scalar T>
std::shared_ptr<Figure<T>> Array<T>::getFigure(size_t index) const {
    if (index >= m_size)
        return nullptr;

    return m_figures[index];
}

template <Scalar T>
size_t Array<T>::getSize() const {
    return m_size;
}

template <Scalar T>
size_t Array<T>::getCapacity() const {
    return m_capacity;
}

template <Scalar T>
double Array<T>::calculateAllArea() const {
    double sum = 0;

    for (size_t i = 0; i < m_size; ++i)
        sum += static_cast<double>(*m_figures[i]);

    return sum;
}

template <Scalar T>
void Array<T>::printFigures() const {
    std::cout << "Array (Size: " << m_size << ", Capacity: " << m_capacity << ")" << std::endl;
    for (size_t i = 0; i < m_size; ++i) {
        std::cout << "  Figure " << i << ": ";
        m_figures[i]->print(std::cout);

        Point<T> center = m_figures[i]->getCenter();
        std::cout << "\n    Center: (" << center.x << ", " << center.y << ") ";
        std::cout << "Area: " << static_cast<double>(*m_figures[i]) << std::endl;
    }
}

template <Scalar T>
std::shared_ptr<Figure<T>> Array<T>::operator[](size_t index) const {
    if (index >= m_size)
        return nullptr;
    return m_figures[index];
}
