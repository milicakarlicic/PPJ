#include "polinomi.hpp"
#include <cmath>

Polinom::Polinom()
    : m_koef() {}

Polinom::Polinom(const std::vector<double>& koef)
    : m_koef(koef) {}

Polinom::Polinom(int stepen)
    : m_koef(stepen + 1, 0) {
        // 4
        // 0 + 0x + 0x^2 + 0x^3 + 1x^4
        m_koef[stepen] = 1;
    }

void Polinom::ispisi(std::ostream& izlaz) const {
    if (m_koef.size() == 0) {
        izlaz << "0";
    }

    std::string znak;
    for (int i = 0; i < m_koef.size(); i++) {
        if (m_koef[i] == 0) {
            continue;
        }
        
        if (i == 0 && m_koef[i] > 0) {
            izlaz << m_koef[i];
            continue;
        }

        if (m_koef[i] > 0) {
            znak = " + ";
        } else {
            znak = " - ";
        }

        izlaz << znak << fabs(m_koef[i]);
        if (i > 0) {
            izlaz << "x^" << i;
        }
    }
}

std::ostream& operator<<(std::ostream& izlaz, const Polinom& p) {
    p.ispisi(izlaz);
    return izlaz;
}

void Polinom::dodajKoef(double broj) {
    m_koef.push_back(broj);
}

int Polinom::getStepen() const {
    return m_koef.size() - 1;
}

Polinom* Polinom::operator+(const Polinom& p) const {
    int stepen = std::max(getStepen(), p.getStepen());
    std::vector<double> rezultat(stepen + 1);

    int i;
    for (i = 0; i < m_koef.size() && i < p.m_koef.size(); i++) {
        rezultat[i] = m_koef[i] + p.m_koef[i];
    }

    for (; i < m_koef.size(); i++) {
        rezultat[i] = m_koef[i];
    }

    for (; i < p.m_koef.size(); i++) {
        rezultat[i] = p.m_koef[i];
    }

    return new Polinom(rezultat);
}

Polinom* Polinom::operator-(const Polinom& p) const {
int stepen = std::max(getStepen(), p.getStepen());
    std::vector<double> rezultat(stepen + 1);

    int i;
    for (i = 0; i < m_koef.size() && i < p.m_koef.size(); i++) {
        rezultat[i] = m_koef[i] - p.m_koef[i];
    }

    for (; i < m_koef.size(); i++) {
        rezultat[i] = m_koef[i];
    }

    for (; i < p.m_koef.size(); i++) {
        rezultat[i] = -p.m_koef[i];
    }

    return new Polinom(rezultat);
}

Polinom* Polinom::operator*(const Polinom& p) const {
    std::vector<double> rezultat(getStepen()  + p.getStepen() + 1);

    for (int i = 0; i < m_koef.size(); i++) {
        for (int j = 0; j < p.m_koef.size(); j++) {
            rezultat[i + j] += m_koef[i] * p.m_koef[j];
        }
    }

    return new Polinom(rezultat);
}

Polinom* Polinom::operator-() const {
    std::vector<double> rezultat(getStepen() + 1);

    for (int i = 0; i < m_koef.size(); i++) {
        rezultat[i] = -m_koef[i];
    }

    return new Polinom(rezultat);
}

double Polinom::operator[](double x) {
    // 1 - 2x + 4x^2
    // 1
    double vrednost = 0;
    double x_i = 1;

    for (int i = 0; i < m_koef.size(); i++) {
        vrednost += m_koef[i] * x_i;
        x_i *= x;
    }

    return vrednost;
}

Polinom* Polinom::izvod() const {
    // 1 -2x + 3x^2
    // -2 + 6x
    std::vector<double> rezultat(getStepen());

    for (int i = 1; i < m_koef.size(); i++) {
        rezultat[i - 1] = m_koef[i] * i; 
    }

    return new Polinom(rezultat);
}

Polinom* Polinom::integral(double c) const {
    // 1 -4x + 5x^2
    // c + x - 4/2x^2 + 5/3x^3
    std::vector<double> rezultat(getStepen() + 2);

    rezultat[0] = c;
    for (int i = 0; i < m_koef.size(); i++) {
        rezultat[i + 1] = m_koef[i] / (i + 1); 
    }

    return new Polinom(rezultat);
}

bool Polinom::operator==(const Polinom& p) const {
    if (getStepen() != p.getStepen()) {
        return false;
    }

    for (int i = 0; i < m_koef.size(); i++) {
        if (m_koef[i] != p.m_koef[i]) {
            return false;
        }
    }

    return true;
}

bool Polinom::operator!=(const Polinom& p) const {
    return !(*this == p);
}