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
