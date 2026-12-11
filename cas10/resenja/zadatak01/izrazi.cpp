#include "izrazi.hpp"
#include <cmath>

/////////////////////////////////////////////////////

void TablicaSimbola::dodajPromenljivu(const std::string& id, double vrednost) {
    if (m_promenljive.find(id) != m_promenljive.end()) {
        std::cerr << "promenljiva nije definisana!\n";
        exit(EXIT_FAILURE);
    }
    m_promenljive[id] = vrednost;
}

bool TablicaSimbola::postojiPromenljiva(const std::string& id) const {
    return m_promenljive.find(id) != m_promenljive.end();
}

double TablicaSimbola::vratiVrednost(const std::string& id) const {
    auto it = m_promenljive.find(id);
    if (it == m_promenljive.end()) {
        std::cerr << "Promenljiva nije definisana!\n";
        exit(EXIT_FAILURE);
    }
    return it->second;
}

/////////////////////////////////////////////////////

void Konstanta::ispisi(std::ostream& izlaz) const {
    izlaz << m_vrednost;
}

double Konstanta::izracunaj(const TablicaSimbola& tablica) const {
    return m_vrednost;
}

Izraz* Konstanta::klon() const {
    return new Konstanta(*this); 
}

void Promenljiva::ispisi(std::ostream& izlaz) const {
    izlaz << m_id;
}

double Promenljiva::izracunaj(const TablicaSimbola& tablica) const {
    return tablica.vratiVrednost(m_id);
}

Izraz* Promenljiva::klon() const {
    return new Promenljiva(*this); 
}

/////////////////////////////////////////////////////

void Sinus::ispisi(std::ostream& izlaz) const {
    izlaz << "sin(" << *m_operand << ")";
}

double Sinus::izracunaj(const TablicaSimbola& tablica) const {
    return sin(m_operand->izracunaj(tablica));
}

Izraz* Sinus::klon() const {
    return new Sinus(*this); 
}

void Kosinus::ispisi(std::ostream& izlaz) const {
    izlaz << "cos(" << *m_operand << ")";
}

double Kosinus::izracunaj(const TablicaSimbola& tablica) const {
    return cos(m_operand->izracunaj(tablica));
}

Izraz* Kosinus::klon() const {
    return new Kosinus(*this); 
}

/////////////////////////////////////////////////////

void Sabiranje::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") + (" << *m_desni << ")"; 
}

double Sabiranje::izracunaj(const TablicaSimbola& tablica) const {
    return m_levi->izracunaj(tablica) + m_desni->izracunaj(tablica);
}

Izraz* Sabiranje::klon() const {
    return new Sabiranje(*this); 
}

void Mnozenje::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") * (" << *m_desni << ")"; 
}

double Mnozenje::izracunaj(const TablicaSimbola& tablica) const {
    return m_levi->izracunaj(tablica) * m_desni->izracunaj(tablica);
}

Izraz* Mnozenje::klon() const {
    return new Mnozenje(*this); 
}

/////////////////////////////////////////////////////

std::ostream& operator<<(std::ostream& izlaz, const Izraz& izraz) {
    izraz.ispisi(izlaz);
    return izlaz;
}

/////////////////////////////////////////////////////
