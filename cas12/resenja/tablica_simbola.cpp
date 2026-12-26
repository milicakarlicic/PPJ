#include "tablica_simbola.hpp"


void TablicaSimbola::dodajPromenljivu(const std::string& id, int vrednost) {
    m_promenljive[id] = vrednost;
}

int TablicaSimbola::vratiVrednost(const std::string& id) const {
    auto it = m_promenljive.find(id);
    if (it == m_promenljive.end()) {
        throw "Promenljiva nije definisana!";
    }
    return it->second;
}