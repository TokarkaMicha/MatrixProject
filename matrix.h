#ifndef MATRIX_H
#define MATRIX_H

#include <iosfwd>
#include <memory>

class matrix {
private:
    /** @brief Wymiar macierzy kwadratowej. */
    int n;
    /** @brief Pojemność zaalokowanego bufora w liczbie elementów. */
    int allocated_size;
    /** @brief Dane macierzy przechowywane w układzie wierszowym. */
    std::unique_ptr<int[]> data;

public:
    /** @brief Tworzy pustą macierz o wymiarze zero. */
    matrix(void);
    /**
     * @brief Tworzy macierz kwadratową o podanym wymiarze.
     * @param n Liczba wierszy i kolumn.
     */
    matrix(int n);
    /**
     * @brief Tworzy macierz i kopiuje do niej podane elementy.
     * @param n Liczba wierszy i kolumn.
     * @param t Tablica zawierająca co najmniej n*n elementów.
     */
    matrix(int n, int* t);
    /**
     * @brief Tworzy kopię podanej macierzy.
     * @param m Macierz, która ma zostać skopiowana.
     */
    matrix(matrix& m);
    /** @brief Niszczy macierz i zwalnia zajmowaną przez nią pamięć. */
    ~matrix(void);

    /**
     * @brief Ustawia wymiar macierzy, w razie potrzeby zwiększając bufor.
     * @param n Nowa liczba wierszy i kolumn.
     * @return Referencja do tej macierzy.
     */
    matrix& alokuj(int n);
    /**
     * @brief Ustawia wartość elementu macierzy.
     * @param x Indeks kolumny elementu.
     * @param y Indeks wiersza elementu.
     * @param wartosc Wartość przypisywana elementowi.
     */
    void wstaw(int x, int y, int wartosc);
    /**
     * @brief Odczytuje wartość elementu macierzy.
     * @param x Indeks kolumny elementu.
     * @param y Indeks wiersza elementu.
     * @return Wartość wskazanego elementu.
     */
    int pokaz(int x, int y) const;
    /** @brief Transponuje macierz. */
    void dowroc(void);
    /** @brief Wypełnia wszystkie elementy losowymi cyframi od 0 do 9. */
    void losuj(void);
    /**
     * @brief Losuje wartości dla podanej liczby elementów macierzy.
     * @param x Liczba elementów do wylosowania; pozostałe elementy pozostają bez zmian.
     */
    void losuj(int x);
    /**
     * @brief Wypełnia macierz zerami i ustawia jej główną przekątną.
     * @param t Tablica wartości przekątnej o długości co najmniej n.
     */
    void diagonalna(int* t);
    /**
     * @brief Wypełnia macierz zerami i ustawia przekątną o podanym przesunięciu.
     * @param k Przesunięcie przekątnej względem głównej; dodatnie oznacza górną,
     *          ujemne dolną przekątną.
     * @param t Tablica wartości przekątnej.
     */
    void diagonalna_k(int k, int* t);
    /**
     * @brief Ustawia wartości wskazanej kolumny.
     * @param x Indeks kolumny.
     * @param t Tablica wartości kolumny o długości co najmniej n.
     */
    void kolumna(int x, int* t);
    /**
     * @brief Ustawia wartości wskazanego wiersza.
     * @param y Indeks wiersza.
     * @param t Tablica wartości wiersza o długości co najmniej n.
     */
    void wiersz(int y, int* t);
    /** @brief Ustawia macierz jednostkową. */
    void przekatna(void);
    /** @brief Wypełnia jedynkami elementy poniżej głównej przekątnej, a pozostałe zerami. */
    void pod_przekatna(void);
    /** @brief Wypełnia jedynkami elementy powyżej głównej przekątnej, a pozostałe zerami. */
    void nad_przekatna(void);
    /** @brief Wypełnia macierz wzorem szachownicy z wartościami 0 i 1. */
    void szachownica(void);

    /**
     * @brief Dodaje element po elemencie dwie macierze o jednakowych wymiarach.
     * @param m Macierz, której elementy są dodawane.
     * @return Nowa macierz będąca sumą.
     */
    matrix operator+(const matrix& m) const;
    /**
     * @brief Mnoży tę macierz przez podaną macierz.
     * @param m Macierz będąca prawym czynnikiem mnożenia.
     * @return Nowa macierz będąca iloczynem.
     */
    matrix operator*(const matrix& m) const;
    /**
     * @brief Dodaje liczbę do każdego elementu macierzy.
     * @param x Liczba dodawana do elementów.
     * @return Nowa macierz po dodawaniu.
     */
    matrix operator+(int x) const;
    /**
     * @brief Mnoży każdy element macierzy przez liczbę.
     * @param x Mnożnik.
     * @return Nowa macierz po mnożeniu.
     */
    matrix operator*(int x) const;
    /**
     * @brief Odejmuje liczbę od każdego elementu macierzy.
     * @param x Liczba odejmowana od elementów.
     * @return Nowa macierz po odejmowaniu.
     */
    matrix operator-(int x) const;

    /**
     * @brief Dodaje elementy macierzy do liczby.
     * @param x Liczba, do której dodawane są elementy.
     * @param m Macierz, której elementy są dodawane.
     * @return Nowa macierz z wynikami dodawania.
     */
    friend matrix operator+(int x, const matrix& m);
    /**
     * @brief Mnoży elementy macierzy przez liczbę.
     * @param x Mnożnik.
     * @param m Macierz, której elementy są mnożone.
     * @return Nowa macierz z wynikami mnożenia.
     */
    friend matrix operator*(int x, const matrix& m);
    /**
     * @brief Odejmuje elementy macierzy od liczby.
     * @param x Liczba, od której odejmowane są elementy.
     * @param m Macierz, której elementy są odejmowane.
     * @return Nowa macierz z wynikami odejmowania.
     */
    friend matrix operator-(int x, const matrix& m);

    /**
     * @brief Zwiększa każdy element o jeden.
     * @return Macierz sprzed zwiększenia.
     */
    matrix operator++(int);
    /**
     * @brief Zmniejsza każdy element o jeden.
     * @return Macierz sprzed zmniejszenia.
     */
    matrix operator--(int);
    /**
     * @brief Dodaje element po elemencie podaną macierz do tej macierzy.
     * @param m Macierz, której elementy są dodawane.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator+=(const matrix& m);
    /**
     * @brief Odejmuje element po elemencie podaną macierz od tej macierzy.
     * @param m Macierz, której elementy są odejmowane.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator-=(const matrix& m);
    /**
     * @brief Mnoży tę macierz przez podaną macierz.
     * @param m Macierz będąca prawym czynnikiem mnożenia.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator*=(const matrix& m);
    /**
     * @brief Dodaje liczbę do każdego elementu macierzy.
     * @param a Liczba dodawana do elementów.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator+=(int a);
    /**
     * @brief Odejmuje liczbę od każdego elementu macierzy.
     * @param a Liczba odejmowana od elementów.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator-=(int a);
    /**
     * @brief Mnoży każdy element macierzy przez liczbę.
     * @param a Mnożnik.
     * @return Referencja do zmodyfikowanej macierzy.
     */
    matrix& operator*=(int a);
    /**
     * @brief Tworzy kopię macierzy, dodając część całkowitą liczby do każdego elementu.
     * @param x Liczba, której część całkowita jest dodawana do elementów.
     * @return Nowa macierz po dodawaniu.
     */
    matrix operator()(double x) const;

    /**
     * @brief Zapisuje macierz do strumienia, rozdzielając kolumny tabulatorami.
     * @param os Strumień wyjściowy.
     * @param m Zapisywana macierz.
     * @return Referencja do strumienia wyjściowego.
     */
    friend std::ostream& operator<<(std::ostream& os, const matrix& m);

    /**
     * @brief Sprawdza, czy macierze mają jednakowe wymiary i elementy.
     * @param m Macierz porównywana.
     * @return true, jeśli macierze są równe; w przeciwnym razie false.
     */
    bool operator==(const matrix& m) const;
    /**
     * @brief Sprawdza, czy każdy element tej macierzy jest większy od odpowiedniego elementu m.
     * @param m Macierz porównywana.
     * @return true, jeśli wymiary są równe i każdy element jest większy; w przeciwnym razie false.
     */
    bool operator>(const matrix& m) const;
    /**
     * @brief Sprawdza, czy każdy element tej macierzy jest mniejszy od odpowiedniego elementu m.
     * @param m Macierz porównywana.
     * @return true, jeśli wymiary są równe i każdy element jest mniejszy; w przeciwnym razie false.
     */
    bool operator<(const matrix& m) const;
};

#endif
