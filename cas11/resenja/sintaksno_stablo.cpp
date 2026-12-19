#include "sintaksno_stablo.hpp"

extern void yyerror(const std::string&);

///////////////////////////////////////

std::ostream& operator<<(std::ostream& izlaz, const ASTCvor& cvor) {
    cvor.ispisi(izlaz);
    return izlaz;
}

///////////////////////////////////////

void UnarniMinusCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "-(" << *m_operand << ")";
}

double UnarniMinusCvor::interpretiraj(TablicaSimbola& tablica) const {
    return - m_operand->interpretiraj(tablica);
}

ASTCvor* UnarniMinusCvor::klon() const {
    return new UnarniMinusCvor(*this);
}

///////////////////////////////////////

void SabiranjeCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") + (" << *m_desni << ")";
}

double SabiranjeCvor::interpretiraj(TablicaSimbola& tablica) const {
    return m_levi->interpretiraj(tablica) + m_desni->interpretiraj(tablica);
}

ASTCvor* SabiranjeCvor::klon() const {
    return new SabiranjeCvor(*this);
}

void MnozenjeCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") * (" << *m_desni << ")";
}

double MnozenjeCvor::interpretiraj(TablicaSimbola& tablica) const {
    return m_levi->interpretiraj(tablica) * m_desni->interpretiraj(tablica);
}

ASTCvor* MnozenjeCvor::klon() const {
    return new MnozenjeCvor(*this);
}

void JednakostCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") == (" << *m_desni << ")";
}

double JednakostCvor::interpretiraj(TablicaSimbola& tablica) const {
    if (m_levi->interpretiraj(tablica) == m_desni->interpretiraj(tablica)) {
        std::cout << "true\n";
    } else {
        std::cout << "false\n";
    }
    return 0;
}

ASTCvor* JednakostCvor::klon() const {
    return new JednakostCvor(*this);
}

///////////////////////////////////////

void DefinicijaCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "def " << m_id << " = " << *m_izraz;
}

double DefinicijaCvor::interpretiraj(TablicaSimbola& tablica) const {
    if (tablica.postojiPromenljiva(m_id)) {
        yyerror("Promenljiva vec definisana!");
    }
    tablica.dodajPromenljivu(m_id, m_izraz->interpretiraj(tablica));
    
    return 0;
}

ASTCvor* DefinicijaCvor::klon() const {
    return new DefinicijaCvor(*this);
}

///////////////////////////////////////

void IspisCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "print(" << *m_izraz << ")";
} 

double IspisCvor::interpretiraj(TablicaSimbola& tablica) const {
    std::cout << m_izraz->interpretiraj(tablica) << std::endl;

    return 0;
}

ASTCvor* IspisCvor::klon() const {
    return new IspisCvor(*this);
}

///////////////////////////////////////

void DodelaCvor::ispisi(std::ostream& izlaz) const {
    izlaz << m_id << " = " << *m_izraz;
}

double DodelaCvor::interpretiraj(TablicaSimbola& tablica) const {
    if (!tablica.postojiPromenljiva(m_id)) {
        yyerror("Promenljiva nije definisana!");
    }
    tablica.dodajPromenljivu(m_id, m_izraz->interpretiraj(tablica));
    
    return 0;
}

ASTCvor* DodelaCvor::klon() const {
    return new DodelaCvor(*this);
}

///////////////////////////////////////

void KonstantaCvor::ispisi(std::ostream& izlaz) const {
    izlaz << m_vrednost;
}

double KonstantaCvor::interpretiraj(TablicaSimbola& tablica) const {
    return m_vrednost;
}

ASTCvor* KonstantaCvor::klon() const {
    return new KonstantaCvor(*this);
}

void PromenljivaCvor::ispisi(std::ostream& izlaz) const {
    izlaz << m_id;
}

double PromenljivaCvor::interpretiraj(TablicaSimbola& tablica) const {
    try {
        return tablica.vratiVrednost(m_id);
    } catch (const char* poruka) {
        yyerror(poruka);
    } 
    
    return 0;
}

ASTCvor* PromenljivaCvor::klon() const {
    return new PromenljivaCvor(*this);
}

///////////////////////////////////////

void NizNaredbiCvor::dodajNaredbu(ASTCvor* naredba) {
    m_naredbe.push_back(naredba);
}

void NizNaredbiCvor::ispisi(std::ostream& izlaz) const {
    for (ASTCvor* naredba : m_naredbe) {
        izlaz << *naredba << ";\n";
    }
}

double NizNaredbiCvor::interpretiraj(TablicaSimbola& tablica) const {
    for (ASTCvor* naredba : m_naredbe) {
        naredba->interpretiraj(tablica);
    }
    return 0;
}

ASTCvor* NizNaredbiCvor::klon() const {
    return new NizNaredbiCvor(*this);
}