#ifndef TABLICA_SIMBOLA_HPP
#define TABLICA_SIMBOLA_HPP

#include <iostream>
#include <map>
#include "matrice.hpp"

class TablicaSimbola {
public:
    ~TablicaSimbola();

    bool postojiPromenljiva(const std::string& id) const;
    void dodajPromenljivu(const std::string& id, const Matrica& m);
    Matrica* vratiPromenljivu(const std::string& id) const;
private:
    std::map<std::string, Matrica*> m_promenljive;
};

#endif