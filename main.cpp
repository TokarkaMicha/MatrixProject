#include "matrix.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool passed, const std::string& description) {
    std::cout << (passed ? "[OK]   " : "[FAIL] ") << description << '\n';
    if (!passed) {
        ++failures;
    }
}

matrix make_matrix(int n, std::vector<int> values) {
    if (values.size() != static_cast<std::size_t>(n * n)) {
        throw std::invalid_argument("Incorrect number of values for matrix");
    }
    return matrix(n, values.data());
}

bool matches(const matrix& actual, int n, const std::vector<int>& expected) {
    if (expected.size() != static_cast<std::size_t>(n * n)) {
        return false;
    }
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            if (actual.pokaz(x, y) != expected[static_cast<std::size_t>(y * n + x)]) {
                return false;
            }
        }
    }
    return true;
}

void test_constructors_and_methods() {
    std::cout << "\n=== Konstruktory i metody ===\n";

    matrix empty;
    empty.alokuj(2);
    empty.wstaw(0, 0, 1);
    empty.wstaw(1, 0, 2);
    empty.wstaw(0, 1, 3);
    empty.wstaw(1, 1, 4);
    check(empty.pokaz(1, 1) == 4, "konstruktor domyslny i alokuj/wstaw/pokaz");

    matrix sized(2);
    sized.wstaw(0, 0, 1);
    sized.wstaw(1, 0, 2);
    sized.wstaw(0, 1, 3);
    sized.wstaw(1, 1, 4);
    check(sized.pokaz(0, 1) == 3, "konstruktor z wymiarem");

    int initial[] = {1, 2, 3, 4};
    matrix from_array(2, initial);
    matrix copied(from_array);
    check(copied == from_array, "konstruktory z tablicy i kopiujacy");

    from_array.dowroc();
    check(matches(from_array, 2, {1, 3, 2, 4}), "dowroc (transpozycja)");

    matrix random_matrix(3);
    random_matrix.losuj();
    bool all_digits = true;
    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 3; ++x) {
            const int value = random_matrix.pokaz(x, y);
            all_digits = all_digits && value >= 0 && value <= 9;
        }
    }
    check(all_digits, "losuj() generuje cyfry od 0 do 9");

    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 3; ++x) {
            random_matrix.wstaw(x, y, 10);
        }
    }
    random_matrix.losuj(4);
    int randomized_count = 0;
    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 3; ++x) {
            const int value = random_matrix.pokaz(x, y);
            if (value != 10) {
                ++randomized_count;
                all_digits = all_digits && value >= 0 && value <= 9;
            }
        }
    }
    check(randomized_count == 4 && all_digits,
          "losuj(x) zmienia dokladnie x wybranych pol");

    int diagonal[] = {1, 2, 3};
    random_matrix.diagonalna(diagonal);
    check(matches(random_matrix, 3, {1, 0, 0, 0, 2, 0, 0, 0, 3}),
          "diagonalna");

    int upper_diagonal[] = {4, 5};
    random_matrix.diagonalna_k(1, upper_diagonal);
    check(matches(random_matrix, 3, {0, 4, 0, 0, 0, 5, 0, 0, 0}),
          "diagonalna_k dla k > 0");

    int lower_diagonal[] = {6, 7};
    random_matrix.diagonalna_k(-1, lower_diagonal);
    check(matches(random_matrix, 3, {0, 0, 0, 6, 0, 0, 0, 7, 0}),
          "diagonalna_k dla k < 0");

    int column[] = {8, 9, 10};
    random_matrix.kolumna(1, column);
    check(matches(random_matrix, 3, {0, 8, 0, 6, 9, 0, 0, 10, 0}),
          "kolumna");

    int row[] = {11, 12, 13};
    random_matrix.wiersz(0, row);
    check(matches(random_matrix, 3, {11, 12, 13, 6, 9, 0, 0, 10, 0}),
          "wiersz");

    random_matrix.przekatna();
    check(matches(random_matrix, 3, {1, 0, 0, 0, 1, 0, 0, 0, 1}),
          "przekatna");
    random_matrix.pod_przekatna();
    check(matches(random_matrix, 3, {0, 0, 0, 1, 0, 0, 1, 1, 0}),
          "pod_przekatna");
    random_matrix.nad_przekatna();
    check(matches(random_matrix, 3, {0, 1, 1, 0, 0, 1, 0, 0, 0}),
          "nad_przekatna");
    random_matrix.szachownica();
    check(matches(random_matrix, 3, {0, 1, 0, 1, 0, 1, 0, 1, 0}),
          "szachownica");
}

void test_operators() {
    std::cout << "\n=== Operatory ===\n";
    matrix a = make_matrix(2, {1, 2, 3, 4});
    matrix b = make_matrix(2, {5, 6, 7, 8});

    matrix sum = a + b;
    matrix product = a * b;
    check(matches(sum, 2, {6, 8, 10, 12}), "operator+(matrix)");
    check(matches(product, 2, {19, 22, 43, 50}), "operator*(matrix)");

    check(matches(a + 2, 2, {3, 4, 5, 6}), "operator+(int)");
    check(matches(2 + a, 2, {3, 4, 5, 6}), "operator+(int, matrix)");
    check(matches(a * 2, 2, {2, 4, 6, 8}), "operator*(int)");
    check(matches(2 * a, 2, {2, 4, 6, 8}), "operator*(int, matrix)");
    check(matches(a - 2, 2, {-1, 0, 1, 2}), "operator-(int)");
    check(matches(2 - a, 2, {1, 0, -1, -2}), "operator-(int, matrix)");

    matrix incremented = make_matrix(2, {1, 2, 3, 4});
    matrix previous_increment = incremented++;
    check(matches(previous_increment, 2, {1, 2, 3, 4}) &&
          matches(incremented, 2, {2, 3, 4, 5}), "operator++(int)");
    matrix decremented = incremented--;
    check(matches(decremented, 2, {2, 3, 4, 5}) &&
          matches(incremented, 2, {1, 2, 3, 4}), "operator--(int)");

    matrix compound = make_matrix(2, {1, 2, 3, 4});
    compound += b;
    check(matches(compound, 2, {6, 8, 10, 12}), "operator+=(matrix)");
    compound -= b;
    check(matches(compound, 2, {1, 2, 3, 4}), "operator-=(matrix)");
    compound *= b;
    check(matches(compound, 2, {19, 22, 43, 50}), "operator*=(matrix)");

    compound += 1;
    check(matches(compound, 2, {20, 23, 44, 51}), "operator+=(int)");
    compound -= 1;
    check(matches(compound, 2, {19, 22, 43, 50}), "operator-=(int)");
    compound *= 2;
    check(matches(compound, 2, {38, 44, 86, 100}), "operator*=(int)");
    check(matches(a(2.9), 2, {3, 4, 5, 6}), "operator()(double)");

    matrix larger = make_matrix(2, {2, 3, 4, 5});
    check(a == a && !(a == b), "operator==");
    check(larger > a && a < larger, "operatory > i <");

    std::ostringstream printed;
    printed << a;
    check(!printed.str().empty(), "operator<<");
}

bool load_matrix_30(const std::string& filename, std::vector<int>& values) {
    std::ifstream input(filename);
    if (!input) {
        std::cerr << "Nie mozna otworzyc pliku: " << filename << '\n';
        return false;
    }

    values.resize(30 * 30);
    for (int& value : values) {
        if (!(input >> value)) {
            std::cerr << "Plik musi zawierac dokladnie 900 liczb calkowitych.\n";
            return false;
        }
    }

    int extra_value;
    if (input >> extra_value) {
        std::cerr << "Plik zawiera wiecej niz 900 liczb.\n";
        return false;
    }
    if (!input.eof()) {
        std::cerr << "Niepoprawne dane w pliku.\n";
        return false;
    }
    return true;
}

bool test_matrix_file(const std::string& filename) {
    std::cout << "\n=== Macierz 30x30 z pliku: " << filename << " ===\n";
    std::vector<int> values;
    if (!load_matrix_30(filename, values)) {
        return false;
    }

    matrix source(30, values.data());
    matrix transposed(source);
    transposed.dowroc();
    check(transposed.pokaz(0, 1) == source.pokaz(1, 0) &&
          transposed.pokaz(29, 3) == source.pokaz(3, 29),
          "transpozycja macierzy wczytanej z pliku");

    matrix product = source * transposed;
    long long expected = 0;
    for (int k = 0; k < 30; ++k) {
        const long long value = values[static_cast<std::size_t>(k)];
        expected += value * value;
    }
    check(product.pokaz(0, 0) == expected,
          "mnozenie macierzy 30x30 przez jej transpozycje");
    std::cout << "Element (0,0) transpozycji: " << transposed.pokaz(0, 0)
              << ", element (0,0) iloczynu: " << product.pokaz(0, 0) << '\n';
    return true;
}

void test_multiplication_dimension_error() {
    std::cout << "\n=== Obsluga bledu wymiarow ===\n";
    matrix two(2);
    matrix three(3);
    try {
        matrix invalid_product = two * three;
        (void) invalid_product;
        check(false, "mnozenie macierzy o roznych wymiarach powinno zglosic wyjatek");
    } catch (const std::invalid_argument& error) {
        std::cout << "Przechwycono oczekiwany wyjatek: " << error.what() << '\n';
        check(true, "try-catch dla mnozenia macierzy o roznych wymiarach");
    }
}

}

int main(int argc, char* argv[]) {
    test_constructors_and_methods();
    test_operators();
    test_multiplication_dimension_error();

    const std::string filename = argc > 1 ? argv[1] : "macierz30.txt";
    if (!test_matrix_file(filename)) {
        return 1;
    }

    std::cout << "\nWynik: " << failures << " nieudanych testow.\n";
    return failures == 0 ? 0 : 1;
}
