#ifndef IZRAZI_HPP
#define IZRAZI_HPP

#include <iostream>
#include <string>
#include <map>
#include <cstdlib>

////////////////////////////////////////////////////////

class TablicaSimbola {
public:
    void dodajPromenljivu(const std::string& id, double vrednost);
    bool postojiPromenljiva(const std::string& id) const;
    double vratiVrednost(const std::string& id) const;
private:
    std::map<std::string, double> m_promenljive;
};

////////////////////////////////////////////////////////

class Izraz {
public:
    virtual ~Izraz() {}
    
    virtual void ispisi(std::ostream& izlaz) const = 0;
    virtual double izracunaj(const TablicaSimbola& tablica) const = 0;
    virtual Izraz* klon() const = 0;
};

////////////////////////////////////////////////////////

class Konstanta : public Izraz {
public:
    Konstanta(double vrednost)
        : m_vrednost(vrednost) {}

    virtual void ispisi(std::ostream& izlaz) const override;
    virtual double izracunaj(const TablicaSimbola& tablica) const override;
    virtual Izraz* klon() const override;
private:
    double m_vrednost;
};

class Promenljiva : public Izraz {
public:
    Promenljiva(const std::string& id)
        : m_id(id) {}

    virtual void ispisi(std::ostream& izlaz) const override;
    virtual double izracunaj(const TablicaSimbola& tablica) const override;
    virtual Izraz* klon() const override;
private:
    std::string m_id;
};

////////////////////////////////////////////////////////

class UnarniIzraz : public Izraz {
public:
    UnarniIzraz(Izraz* operand)
        : m_operand(operand) {}
    UnarniIzraz(const UnarniIzraz& izraz)
        : m_operand((izraz.m_operand)->klon()) {}
    virtual ~UnarniIzraz() {
        delete m_operand;
    }

    UnarniIzraz& operator=(const UnarniIzraz& izraz) = delete;
protected:
    Izraz* m_operand;
};

class Sinus : public UnarniIzraz {
public:
    Sinus(Izraz* operand)
        : UnarniIzraz(operand) {}

    virtual void ispisi(std::ostream& izlaz) const override;
    virtual double izracunaj(const TablicaSimbola& tablica) const override;
    virtual Izraz* klon() const override;
};

class Kosinus : public UnarniIzraz {
public:
    Kosinus(Izraz* operand)
        : UnarniIzraz(operand) {}

    virtual void ispisi(std::ostream& izlaz) const override;
    virtual double izracunaj(const TablicaSimbola& tablica) const override;
    virtual Izraz* klon() const override;
};

////////////////////////////////////////////////////////

class BinarniIzraz : public Izraz {
public:
    BinarniIzraz(Izraz* levi, Izraz* desni)
        : m_levi(levi), m_desni(desni) {}
    BinarniIzraz(const BinarniIzraz& izraz)
        : m_levi((izraz.m_levi)->klon()), m_desni((izraz.m_desni)->klon()) {}
    virtual ~BinarniIzraz() {
        delete m_levi;
        delete m_desni;
    }

    BinarniIzraz& operator=(const BinarniIzraz& izraz) = delete;
protected:
    Izraz* m_levi;
    Izraz* m_desni;
};

class Sabiranje : public BinarniIzraz {
public:
    Sabiranje(Izraz* levi, Izraz* desni) 
        : BinarniIzraz(levi, desni) {}

    virtual void ispisi(std::ostream& izlaz) const override;
    virtual double izracunaj(const TablicaSimbola& tablica) const override;
    virtual Izraz* klon() const override;
};

class Mnozenje : public BinarniIzraz {
public:
    Mnozenje(Izraz* levi, Izraz* desni) 
        : BinarniIzraz(levi, desni) {}

    virtual void ispisi(std::ostream& izlaz) const override;
    virtual double izracunaj(const TablicaSimbola& tablica) const override;
    virtual Izraz* klon() const override;
};

////////////////////////////////////////////////////////

std::ostream& operator<<(std::ostream& izlaz, const Izraz& izraz);

////////////////////////////////////////////////////////

#endif