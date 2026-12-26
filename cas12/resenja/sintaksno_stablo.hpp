#ifndef SINTAKSNO_STABLO_HPP
#define SINTAKSNO_STABLO_HPP

#include <iostream>
#include <vector>
#include "tablica_simbola.hpp"

class ASTCvor {
public:
    virtual ~ASTCvor() {}
    virtual void ispisi(std::ostream& izlaz) const = 0;
    virtual int interpretiraj(TablicaSimbola& tablica) const = 0;
};

std::ostream& operator<<(std::ostream& izlaz, const ASTCvor& cvor);

///////////////////////////////////////////////

class NizNaredbiCvor : public ASTCvor {
public:
    ~NizNaredbiCvor() {
        for (auto naredba : m_naredbe) {
            delete naredba;
        }
    }

    void ispisi(std::ostream& izlaz) const override;
    void dodajNaredbu(ASTCvor* naredba);
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    std::vector<ASTCvor*> m_naredbe;
};

///////////////////////////////////////////////

class ProgramCvor : public ASTCvor {
public:
    ProgramCvor(ASTCvor* blok) 
        : m_blok(blok) {}
    ~ProgramCvor() {
        delete m_blok;
    }
    
    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    ASTCvor* m_blok;
};

/////////////////////////////////////////

class DodelaCvor : public ASTCvor {
public:
    DodelaCvor(const std::string& id, ASTCvor* izraz)
        : m_id(id), m_izraz(izraz) {}
    ~DodelaCvor() {
        delete m_izraz;
    }

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    std::string m_id;
    ASTCvor* m_izraz;
};

/////////////////////////////////////////

class IspisCvor : public ASTCvor {
public:
    IspisCvor(ASTCvor* izraz)
        : m_izraz(izraz) {}
    ~IspisCvor() {
        delete m_izraz;
    }

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    ASTCvor* m_izraz;
};

/////////////////////////////////////////

class PetljaCvor : public ASTCvor {
public:
    PetljaCvor(ASTCvor* uslov, ASTCvor* blok)   
        : m_uslov(uslov), m_blok(blok) {}
    ~PetljaCvor() {
        delete m_uslov;
        delete m_blok;
    }

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    ASTCvor* m_uslov;
    ASTCvor* m_blok;
};

/////////////////////////////////////////

class IfCvor : public ASTCvor {
public:
    IfCvor(ASTCvor* uslov, ASTCvor* blok)   
        : m_uslov(uslov), m_blok(blok) {}
    ~IfCvor() {
        delete m_uslov;
        delete m_blok;
    }

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    ASTCvor* m_uslov;
    ASTCvor* m_blok;
};

/////////////////////////////////////////

class IfElseCvor : public ASTCvor {
    public:
    IfElseCvor(ASTCvor* uslov, ASTCvor* ifBlok, ASTCvor* elseBlok)   
        : m_uslov(uslov), m_ifBlok(ifBlok), m_elseBlok(elseBlok) {}
    ~IfElseCvor() {
        delete m_uslov;
        delete m_ifBlok;
        delete m_elseBlok;
    }

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    ASTCvor* m_uslov;
    ASTCvor* m_ifBlok;
    ASTCvor* m_elseBlok;
};

/////////////////////////////////////////

class BlokCvor : public ASTCvor {
public:
    BlokCvor(ASTCvor* blok, bool niz) 
        : m_blok(blok), m_niz(niz) {}
    ~BlokCvor() {
        delete m_blok;
    }
    
    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    ASTCvor* m_blok;
    bool m_niz;
};

/////////////////////////////////////////

class BinOpCvor : public ASTCvor {
public:
    BinOpCvor(ASTCvor* levi, ASTCvor* desni) 
        : m_levi(levi), m_desni(desni) {}
    ~BinOpCvor() {
        delete m_levi;
        delete m_desni;
    }
protected:
    ASTCvor* m_levi;
    ASTCvor* m_desni;
};

class SabiranjeCvor : public BinOpCvor {
public:
    SabiranjeCvor(ASTCvor* levi, ASTCvor* desni)
        : BinOpCvor(levi, desni) {}

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
};

class OduzimanjeCvor : public BinOpCvor {
public:
    OduzimanjeCvor(ASTCvor* levi, ASTCvor* desni)
        : BinOpCvor(levi, desni) {}

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
};

class ManjeCvor : public BinOpCvor {
public:
    ManjeCvor(ASTCvor* levi, ASTCvor* desni)
        : BinOpCvor(levi, desni) {}

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
};

class VeceCvor : public BinOpCvor {
public:
    VeceCvor(ASTCvor* levi, ASTCvor* desni)
        : BinOpCvor(levi, desni) {}

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
};

/////////////////////////////////////////

class PromenljivaCvor : public ASTCvor {
public:
    PromenljivaCvor(const std::string& id)
        : m_id(id) {}

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    std::string m_id;
};

class KonstantaCvor : public ASTCvor {
public:
    KonstantaCvor(int vrednost)
        : m_vrednost(vrednost) {}

    void ispisi(std::ostream& izlaz) const override;
    int interpretiraj(TablicaSimbola& tablica) const override;
private:
    int m_vrednost;
};

#endif