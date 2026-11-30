#include "matrix.h"

#include <algorithm>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace {

int checked_matrix_size(int n) {
    if (n < 0 || (n > 0 && n > std::numeric_limits<int>::max() / n)) {
        throw std::length_error("Invalid matrix size");
    }

    return n * n;
}

std::unique_ptr<int[]> allocate_matrix_data(int size) {
    return size == 0 ? std::unique_ptr<int[]>{} : std::make_unique<int[]>(size);
}

}

matrix::matrix(void)
    : n(0), allocated_size(0), data(nullptr) {}

matrix::matrix(int n)
    : n(n), allocated_size(checked_matrix_size(n)),
      data(allocate_matrix_data(allocated_size)) {}

matrix::matrix(int n, int* t)
    : n(n), allocated_size(checked_matrix_size(n)),
      data(allocate_matrix_data(allocated_size)) {
    if (allocated_size > 0 && t == nullptr) {
        throw std::invalid_argument("Matrix data cannot be null");
    }

    if (allocated_size > 0) {
        std::copy_n(t, allocated_size, data.get());
    }
}

matrix::matrix(matrix& m)
    : n(m.n), allocated_size(m.allocated_size),
      data(allocate_matrix_data(allocated_size)) {
    if (allocated_size > 0) {
        std::copy_n(m.data.get(), allocated_size, data.get());
    }
}

matrix& matrix::alokuj(int n) {
    const int requested_size = checked_matrix_size(n);

    if (requested_size > allocated_size) {
        std::unique_ptr<int[]> new_data = allocate_matrix_data(requested_size);
        data = std::move(new_data);
        allocated_size = requested_size;
    }

    this->n = n;
    return *this;
}

void matrix::wstaw(int x, int y, int wartosc) {
    if (x < 0 || x >= n || y < 0 || y >= n) {
        throw std::out_of_range("Matrix index out of range");
    }

    data[y * n + x] = wartosc;
}

int matrix::pokaz(int x, int y) const {
    if (x < 0 || x >= n || y < 0 || y >= n) {
        throw std::out_of_range("Matrix index out of range");
    }

    return data[y * n + x];
}

void matrix::dowroc(void) {
    for (int y = 0; y < n; ++y) {
        for (int x = y + 1; x < n; ++x) {
            std::swap(data[y * n + x], data[x * n + y]);
        }
    }
}

matrix::~matrix(void) = default;
