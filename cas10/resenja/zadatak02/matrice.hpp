#ifndef MATRICA_HPP
#define MATRICA_HPP

#include <iostream>
#include <vector>

class Matrica {
public:
    Matrica(const std::vector<std::vector<double>>& elementi)
        : m_elementi(elementi) {
            m_brojVrsta = elementi.size();
            m_brojKolona = elementi[0].size();
        }

    Matrica* operator+(const Matrica& m) const;    
    Matrica* operator-(const Matrica& m) const;    
    Matrica* operator-() const;  
    Matrica* operator~() const;
    
    void dodajVrstu(const std::vector<double>& vrsta);  
    void dodajKolonu(const std::vector<double>& kolona);  

    friend std::ostream& operator<<(std::ostream& izlaz, const Matrica& m);
private:
    std::vector<std::vector<double>> m_elementi;
    int m_brojVrsta, m_brojKolona;
};

std::ostream& operator<<(std::ostream& izlaz, const Matrica& m);

#endif