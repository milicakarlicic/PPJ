#ifndef SINTAKSNO_STABLO_HPP
#define SINTAKSNO_STABLO_HPP

#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>
#include "tablica_simbola.hpp"

//////////////////////////////////////

class ASTCvor {
public:
    virtual ~ASTCvor() {}
    
    virtual void ispisi(std::ostream& izlaz) const = 0;
    virtual double interpretiraj(TablicaSimbola& tablica) const = 0;
    virtual ASTCvor* klon() const = 0;
};

std::ostream& operator<<(std::ostream& izlaz, const ASTCvor& cvor);

//////////////////////////////////////

class UnarniOperatorCvor : public ASTCvor {
public:
    UnarniOperatorCvor(ASTCvor* operand)
        : m_operand(operand) {}
    UnarniOperatorCvor(const UnarniOperatorCvor& cvor)
        : m_operand(cvor.m_operand->klon()) {}
    ~UnarniOperatorCvor() {
        delete m_operand;
    }
protected:
    ASTCvor* m_operand;
};

class UnarniMinusCvor : public UnarniOperatorCvor {
public:
    UnarniMinusCvor(ASTCvor* operand)
        : UnarniOperatorCvor(operand) {}

    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
};

//////////////////////////////////////

class BinarniOperatorCvor : public ASTCvor {
public:
    BinarniOperatorCvor(ASTCvor* levi, ASTCvor* desni)
        : m_levi(levi), m_desni(desni) {}
    BinarniOperatorCvor(const BinarniOperatorCvor& cvor)
        : m_levi(cvor.m_levi->klon()), m_desni(cvor.m_desni->klon()) {}
    ~BinarniOperatorCvor() {
        delete m_levi;
        delete m_desni;
    }
protected:
    ASTCvor* m_levi;
    ASTCvor* m_desni;
};

class SabiranjeCvor : public BinarniOperatorCvor {
public:
    SabiranjeCvor(ASTCvor* levi, ASTCvor* desni)
        : BinarniOperatorCvor(levi, desni) {}
        
    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
};

class MnozenjeCvor : public BinarniOperatorCvor {
public:
    MnozenjeCvor(ASTCvor* levi, ASTCvor* desni)
        : BinarniOperatorCvor(levi, desni) {}
        
    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
};

class JednakostCvor : public BinarniOperatorCvor {
public:
    JednakostCvor(ASTCvor* levi, ASTCvor* desni)
        : BinarniOperatorCvor(levi, desni) {}
        
    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
};

///////////////////////////////////////

class DefinicijaCvor : public ASTCvor {
public:
    DefinicijaCvor(const std::string& id, ASTCvor* izraz)
        : m_id(id), m_izraz(izraz) {}
    DefinicijaCvor(const DefinicijaCvor& cvor)
        : m_id(cvor.m_id), m_izraz(cvor.m_izraz->klon()) {}
    ~DefinicijaCvor() {
        delete m_izraz;
    }

    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
private:
    std::string m_id;
    ASTCvor* m_izraz;
};

///////////////////////////////////////////

class IspisCvor : public ASTCvor {
public:
    IspisCvor(ASTCvor* izraz)
        : m_izraz(izraz) {}
    IspisCvor(const IspisCvor& cvor)
        : m_izraz(cvor.m_izraz->klon()) {}
    ~IspisCvor() {
        delete m_izraz;
    }

    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
private:
    ASTCvor* m_izraz;
};

///////////////////////////////////////////

class DodelaCvor : public ASTCvor {
public:
    DodelaCvor(const std::string& id, ASTCvor* izraz)
        : m_id(id), m_izraz(izraz) {}
    DodelaCvor(const DodelaCvor& cvor)
        : m_id(cvor.m_id), m_izraz(cvor.m_izraz->klon()) {}
    ~DodelaCvor() {
        delete m_izraz;
    }

    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
private:
    std::string m_id;
    ASTCvor* m_izraz;
};

///////////////////////////////////////////

class KonstantaCvor : public ASTCvor {
public: 
    KonstantaCvor(double vrednost)
        : m_vrednost(vrednost) {}

    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
private:
    double m_vrednost;
};

///////////////////////////////////////////

class PromenljivaCvor : public ASTCvor {
public: 
    PromenljivaCvor(const std::string& id)
        : m_id(id) {}

    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
private:
    std::string m_id;
};

///////////////////////////////////////////

class NizNaredbiCvor : public ASTCvor {
public:
    NizNaredbiCvor() {}
    NizNaredbiCvor(const NizNaredbiCvor& cvor) {
        for (ASTCvor* naredba : cvor.m_naredbe) {
            m_naredbe.push_back(naredba->klon());
        }
    }
    ~NizNaredbiCvor() {
        for (ASTCvor* naredba : m_naredbe) {
            delete naredba;
        }
    }

    void dodajNaredbu(ASTCvor* naredba);
    void ispisi(std::ostream& izlaz) const override;
    double interpretiraj(TablicaSimbola& tablica) const override;
    ASTCvor* klon() const override;
private:
    std::vector<ASTCvor*> m_naredbe;
};

///////////////////////////////////////////


#endif