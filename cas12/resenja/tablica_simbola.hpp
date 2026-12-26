#ifndef TABLICA_SIMBOLA_HPP
#define TABLICA_SIMBOLA_HPP

#include <string>
#include <map>

class TablicaSimbola {
public:
    void dodajPromenljivu(const std::string& id, int vrednost);
    int vratiVrednost(const std::string& id) const;
private:
    std::map<std::string, int> m_promenljive;
};

#endif