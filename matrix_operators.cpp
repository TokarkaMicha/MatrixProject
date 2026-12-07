#include "matrix.h"

#include <ostream>
#include <stdexcept>

std::ostream& operator<<(std::ostream& o, const matrix& m) {
    for (int row = 0; row < m.n; ++row) {
        for (int column = 0; column < m.n; ++column) {
            if (column > 0) {
                o << '\t';
            }
            o << m.data[row * m.n + column];
        }
        o << '\n';
    }

    return o;
}

matrix matrix::operator+(const matrix& m) const {
    if (n != m.n) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    matrix result(n);
    for (int i = 0; i < n * n; ++i) {
        result.data[i] = data[i] + m.data[i];
    }

    return result;
}

matrix matrix::operator*(const matrix& m) const {
    if (n != m.n) {
        throw std::invalid_argument("Matrix dimensions must match for multiplication");
    }

    std::unique_ptr<int[]> result_data(new int[n * n]());
    for (int row = 0; row < n; ++row) {
        for (int column = 0; column < n; ++column) {
            for (int k = 0; k < n; ++k) {
                result_data[row * n + column] += data[row * n + k] * m.data[k * n + column];
            }
        }
    }

    matrix result(n);
    for (int i = 0; i < n * n; ++i) {
        result.data[i] = result_data[i];
    }

    return result;
}

matrix matrix::operator+(int a) const {
    matrix result(n);
    for (int i = 0; i < n * n; ++i) {
        result.data[i] = data[i] + a;
    }

    return result;
}

matrix matrix::operator*(int a) const {
    matrix result(n);
    for (int i = 0; i < n * n; ++i) {
        result.data[i] = data[i] * a;
    }

    return result;
}

matrix matrix::operator-(int a) const {
    matrix result(n);
    for (int i = 0; i < n * n; ++i) {
        result.data[i] = data[i] - a;
    }

    return result;
}

matrix operator+(int x, const matrix& m) {
    matrix result(m.n);
    for (int i = 0; i < m.n * m.n; ++i) {
        result.data[i] = x + m.data[i];
    }

    return result;
}

matrix operator*(int x, const matrix& m) {
    matrix result(m.n);
    for (int i = 0; i < m.n * m.n; ++i) {
        result.data[i] = x * m.data[i];
    }

    return result;
}

matrix operator-(int x, const matrix& m) {
    matrix result(m.n);
    for (int i = 0; i < m.n * m.n; ++i) {
        result.data[i] = x - m.data[i];
    }

    return result;
}

matrix matrix::operator++(int) {
    matrix previous(n);
    for (int i = 0; i < n * n; ++i) {
        previous.data[i] = data[i];
        ++data[i];
    }

    return previous;
}

matrix matrix::operator--(int) {
    matrix previous(n);
    for (int i = 0; i < n * n; ++i) {
        previous.data[i] = data[i];
        --data[i];
    }

    return previous;
}

matrix& matrix::operator+=(const matrix& m) {
    if (n != m.n) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    for (int i = 0; i < n * n; ++i) {
        data[i] += m.data[i];
    }
    return *this;
}

matrix& matrix::operator-=(const matrix& m) {
    if (n != m.n) {
        throw std::invalid_argument("Matrix dimensions must match for subtraction");
    }

    for (int i = 0; i < n * n; ++i) {
        data[i] -= m.data[i];
    }
    return *this;
}

matrix& matrix::operator*=(const matrix& m) {
    if (n != m.n) {
        throw std::invalid_argument("Matrix dimensions must match for multiplication");
    }

    std::unique_ptr<int[]> result_data(new int[n * n]());
    for (int row = 0; row < n; ++row) {
        for (int column = 0; column < n; ++column) {
            for (int k = 0; k < n; ++k) {
                result_data[row * n + column] += data[row * n + k] * m.data[k * n + column];
            }
        }
    }
    for (int i = 0; i < n * n; ++i) {
        data[i] = result_data[i];
    }
    return *this;
}

matrix& matrix::operator+=(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] += a;
    }

    return *this;
}

matrix& matrix::operator-=(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] -= a;
    }

    return *this;
}

matrix& matrix::operator*=(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] *= a;
    }

    return *this;
}

matrix matrix::operator()(double a) const {
    matrix result(n);
    const int value = static_cast<int>(a);
    for (int i = 0; i < n * n; ++i) {
        result.data[i] = data[i] + value;
    }

    return result;
}

bool matrix::operator==(const matrix& m) const {
    if (n != m.n) {
        return false;
    }

    for (int i = 0; i < n * n; ++i) {
        if (data[i] != m.data[i]) {
            return false;
        }
    }

    return true;
}

bool matrix::operator>(const matrix& m) const {
    if (n != m.n) {
        return false;
    }

    for (int i = 0; i < n * n; ++i) {
        if (data[i] <= m.data[i]) {
            return false;
        }
    }

    return true;
}

bool matrix::operator<(const matrix& m) const {
    if (n != m.n) {
        return false;
    }

    for (int i = 0; i < n * n; ++i) {
        if (data[i] >= m.data[i]) {
            return false;
        }
    }

    return true;
}
