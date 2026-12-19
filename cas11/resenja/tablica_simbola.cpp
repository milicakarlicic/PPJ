#include "tablica_simbola.hpp"

bool TablicaSimbola::postojiPromenljiva(const std::string& id) const {
    auto it = m_promenljive.find(id);
    if (it == m_promenljive.end()) {
        return false;
    }
    return true;
}

void TablicaSimbola::dodajPromenljivu(const std::string& id, double vrednost) {
    m_promenljive[id] = vrednost;
}

double TablicaSimbola::vratiVrednost(const std::string& id) const {
    if (!postojiPromenljiva(id)) {
        throw "Promenljiva nije definisana!"; // throw std::invalid_argument("...")
    }
    return m_promenljive.at(id);
}