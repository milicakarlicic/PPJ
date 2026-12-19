#ifndef TABLICA_SIMBOLA_HPP
#define TABLICA_SIMBOLA_HPP

#include <string>
#include <map>

class TablicaSimbola {
public:
    void dodajPromenljivu(const std::string& id, double vrednost);
    double vratiVrednost(const std::string& id) const;
    bool postojiPromenljiva(const std::string& id) const;
private:
    std::map<std::string, double> m_promenljive;
};

#endif