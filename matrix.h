#ifndef MATRIX_H
#define MATRIX_H

#include <iosfwd>
#include <memory>

class matrix {
private:
    int n;
    int allocated_size;
    std::unique_ptr<int[]> data;

public:
    matrix(void);
    matrix(int n);
    matrix(int n, int* t);
    matrix(matrix& m);
    ~matrix(void);

    matrix& alokuj(int n);
    void wstaw(int x, int y, int wartosc);
    int pokaz(int x, int y) const;
    void dowroc(void);
    void losuj(void);
    void losuj(int x);
    void diagonalna(int* t);
    void diagonalna_k(int k, int* t);
    void kolumna(int x, int* t);
    void wiersz(int y, int* t);
    void przekatna(void);
    void pod_przekatna(void);
    void nad_przekatna(void);
    void szachownica(void);

    matrix operator+(const matrix& m) const;
    matrix operator*(const matrix& m) const;
    matrix operator+(int x) const;
    matrix operator*(int x) const;
    matrix operator-(int x) const;

    friend matrix operator+(int x, const matrix& m);
    friend matrix operator*(int x, const matrix& m);
    friend matrix operator-(int x, const matrix& m);

    matrix operator++(int);
    matrix operator--(int);
    matrix& operator+=(const matrix& m);
    matrix& operator-=(const matrix& m);
    matrix& operator*=(const matrix& m);
    matrix& operator+=(int a);
    matrix& operator-=(int a);
    matrix& operator*=(int a);
    matrix operator()(double x) const;

    friend std::ostream& operator<<(std::ostream& os, const matrix& m);

    bool operator==(const matrix& m) const;
    bool operator>(const matrix& m) const;
    bool operator<(const matrix& m) const;
};

#endif
