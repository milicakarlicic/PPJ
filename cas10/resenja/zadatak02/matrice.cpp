#include "matrice.hpp"

extern void yyerror(const std::string&);

std::ostream& operator<<(std::ostream& izlaz, const Matrica& m) {
    izlaz << "[";
    for (int i = 0; i < m.m_brojVrsta; i++) {
        for (int j = 0; j < m.m_brojKolona; j++) {
            if (i != 0 || j != 0) {
                izlaz << " ";
            }
            izlaz << m.m_elementi[i][j];
        }   
        if (i != m.m_brojVrsta - 1) {
            izlaz << "\n";
        }
    }
    izlaz << "]";
    return izlaz;
}

Matrica* Matrica::operator+(const Matrica& m) const {
    if (m_brojVrsta != m.m_brojVrsta || m_brojKolona != m.m_brojKolona) {
        yyerror("Nije moguce sabrati matrice!");
    }

    std::vector<std::vector<double>> rezultat(m_brojVrsta);

    for (int i = 0; i < m_brojVrsta; i++) {
        for (int j = 0; j < m_brojKolona; j++) {
            rezultat[i].push_back(m_elementi[i][j] + m.m_elementi[i][j]);
        }
    }

    return new Matrica(rezultat);
} 

Matrica* Matrica::operator-(const Matrica& m) const {
if (m_brojVrsta != m.m_brojVrsta || m_brojKolona != m.m_brojKolona) {
        yyerror("Nije moguce oduzeti matrice!");
    }

    std::vector<std::vector<double>> rezultat(m_brojVrsta);

    for (int i = 0; i < m_brojVrsta; i++) {
        for (int j = 0; j < m_brojKolona; j++) {
            rezultat[i].push_back(m_elementi[i][j] - m.m_elementi[i][j]);
        }
    }

    return new Matrica(rezultat);
}   

Matrica* Matrica::operator-() const {
    std::vector<std::vector<double>> rezultat(m_brojVrsta);

    for (int i = 0; i < m_brojVrsta; i++) {
        for (int j = 0; j < m_brojKolona; j++) {
            rezultat[i].push_back(-m_elementi[i][j]);
        }
    }

    return new Matrica(rezultat);
}   

void Matrica::dodajVrstu(const std::vector<double>& vrsta) {
    if (vrsta.size() != m_brojKolona) {
        yyerror("Nije moguce dodati vrstu, neodgovarajuca dimenzija!");
    }
    m_elementi.push_back(vrsta);
    m_brojVrsta++;
}   

void Matrica::dodajKolonu(const std::vector<double>& kolona) {
if (kolona.size() != m_brojVrsta) {
        yyerror("Nije moguce dodati kolonu, neodgovarajuca dimenzija!");
    }
    for (int i = 0; i < m_brojVrsta; i++) {
        m_elementi[i].push_back(kolona[i]);
    }
    m_brojKolona++;
}

Matrica* Matrica::operator~() const {
    std::vector<std::vector<double>> rezultat(m_brojKolona);
    
    for (int i = 0; i < m_brojVrsta; i++) {
        for (int j = 0; j < m_brojKolona; j++) {
            rezultat[j].push_back(m_elementi[i][j]);
        }
    }

    return new Matrica(rezultat);
}
