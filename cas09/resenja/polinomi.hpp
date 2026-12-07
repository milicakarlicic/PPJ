#ifndef POLINOMI_HPP
#define POLINOMI_HPP

#include <iostream>
#include <vector>

class Polinom {
public:
    Polinom();
    Polinom(const std::vector<double>& koef);
    Polinom(int stepen);

    void ispisi(std::ostream& izlaz) const;
    // friend std::ostream& operator<<(std::ostream& izlaz, const Polinom& p);
    void dodajKoef(double broj);
    int getStepen() const;
    Polinom* izvod() const;
    Polinom* integral(double c) const;

    Polinom* operator+(const Polinom& p) const;
    Polinom* operator-(const Polinom& p) const;
    Polinom* operator*(const Polinom& p) const;
    bool operator==(const Polinom& p) const;
    bool operator!=(const Polinom& p) const;
    Polinom* operator-() const;
    double operator[](double x);

private:
    std::vector<double> m_koef;
};

std::ostream& operator<<(std::ostream& izlaz, const Polinom& p);

#endif