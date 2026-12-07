#include "matrix.h"

#include <algorithm>
#include <limits>
#include <memory>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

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

std::mt19937& random_engine() {
    static std::mt19937 engine(std::random_device{}());
    return engine;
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

void matrix::losuj(void) {
    const int size = n * n;
    std::uniform_int_distribution<int> digit(0, 9);
    for (int i = 0; i < size; ++i) {
        data[i] = digit(random_engine());
    }
}

void matrix::losuj(int x) {
    const int size = n * n;
    if (x < 0 || x > size) {
        throw std::out_of_range("Randomized element count out of range");
    }

    std::vector<int> positions(size);
    std::iota(positions.begin(), positions.end(), 0);
    std::shuffle(positions.begin(), positions.end(), random_engine());

    std::uniform_int_distribution<int> digit(0, 9);
    for (int i = 0; i < x; ++i) {
        data[positions[i]] = digit(random_engine());
    }
}

void matrix::diagonalna(int* t) {
    if (n > 0 && t == nullptr) {
        throw std::invalid_argument("Diagonal data cannot be null");
    }

    const int size = n * n;
    if (size > 0) {
        std::fill_n(data.get(), size, 0);
    }
    for (int i = 0; i < n; ++i) {
        data[i * n + i] = t[i];
    }
}

void matrix::diagonalna_k(int k, int* t) {
    if (n == 0 || k <= -n || k >= n) {
        throw std::out_of_range("Diagonal offset out of range");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Diagonal data cannot be null");
    }

    const int size = n * n;
    std::fill_n(data.get(), size, 0);

    const int start_y = k < 0 ? -k : 0;
    const int start_x = k > 0 ? k : 0;
    const int diagonal_size = n - (k < 0 ? -k : k);
    for (int i = 0; i < diagonal_size; ++i) {
        data[(start_y + i) * n + start_x + i] = t[i];
    }
}

void matrix::kolumna(int x, int* t) {
    if (x < 0 || x >= n) {
        throw std::out_of_range("Matrix column index out of range");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Column data cannot be null");
    }

    for (int y = 0; y < n; ++y) {
        data[y * n + x] = t[y];
    }
}

void matrix::wiersz(int y, int* t) {
    if (y < 0 || y >= n) {
        throw std::out_of_range("Matrix row index out of range");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Row data cannot be null");
    }

    std::copy_n(t, n, data.get() + y * n);
}

void matrix::przekatna(void) {
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            data[y * n + x] = x == y ? 1 : 0;
        }
    }
}

void matrix::pod_przekatna(void) {
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            data[y * n + x] = y > x ? 1 : 0;
        }
    }
}

void matrix::nad_przekatna(void) {
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            data[y * n + x] = x > y ? 1 : 0;
        }
    }
}

void matrix::szachownica(void) {
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            data[y * n + x] = (x + y) % 2;
        }
    }
}

matrix::~matrix(void) = default;
