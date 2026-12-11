#include "tablica_simbola.hpp"

TablicaSimbola::~TablicaSimbola() {
    for (auto& par : m_promenljive) {
        delete par.second;
    }
}

bool TablicaSimbola::postojiPromenljiva(const std::string& id) const {
        return m_promenljive.find(id) != m_promenljive.end();
    }

void TablicaSimbola::dodajPromenljivu(const std::string& id, const Matrica& m) {
    if (postojiPromenljiva(id)) {
        delete m_promenljive[id];
    }
    m_promenljive[id] = new Matrica(m);
}

Matrica* TablicaSimbola::vratiPromenljivu(const std::string& id) const {
    if (!postojiPromenljiva(id)) {
        std::cerr << "Promenljiva ne postoji: " << id << std::endl;
        exit(EXIT_FAILURE);
    }
    auto it = m_promenljive.find(id);
    return it->second;
}