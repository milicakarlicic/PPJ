#include "sintaksno_stablo.hpp"

extern void yyerror(const std::string&);

/////////////////////////////////////////

std::ostream& operator<<(std::ostream& izlaz, const ASTCvor& cvor) {
    cvor.ispisi(izlaz);
    return izlaz;
}

/////////////////////////////////////////

void ProgramCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "begin\n";
    izlaz << *m_blok;
    izlaz << "end.\n";
}

int ProgramCvor::interpretiraj(TablicaSimbola& tablica) const {
    m_blok->interpretiraj(tablica);
    return 0;
}

/////////////////////////////////////////

void NizNaredbiCvor::ispisi(std::ostream& izlaz) const {
    for (ASTCvor* naredba : m_naredbe) {
        izlaz << *naredba << std::endl;
    }
}

void NizNaredbiCvor::dodajNaredbu(ASTCvor* naredba) {
    m_naredbe.push_back(naredba);
}

int NizNaredbiCvor::interpretiraj(TablicaSimbola& tablica) const {
    for (auto naredba : m_naredbe) {
        naredba->interpretiraj(tablica);
    }

    return 0;
}

/////////////////////////////////////////

void DodelaCvor::ispisi(std::ostream& izlaz) const {
    izlaz << m_id << " := " << *m_izraz << ";";
}

int DodelaCvor::interpretiraj(TablicaSimbola& tablica) const {
    tablica.dodajPromenljivu(m_id, m_izraz->interpretiraj(tablica));

    return 0;
}

/////////////////////////////////////////

void IspisCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "print(" << *m_izraz << ");";
}

int IspisCvor::interpretiraj(TablicaSimbola& tablica) const {
    std::cout << m_izraz->interpretiraj(tablica) << std::endl;

    return 0;
}

/////////////////////////////////////////

void PetljaCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "while " << *m_uslov << " do\n";
    izlaz << *m_blok;   
}

int PetljaCvor::interpretiraj(TablicaSimbola& tablica) const {
    while (m_uslov->interpretiraj(tablica)) {
        m_blok->interpretiraj(tablica);
    }

    return 0;
}

/////////////////////////////////////////

void IfCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "if " << *m_uslov << " then\n";
    izlaz << *m_blok; 
}

int IfCvor::interpretiraj(TablicaSimbola& tablica) const {
    if (m_uslov->interpretiraj(tablica)) {
        m_blok->interpretiraj(tablica);
    }

    return 0;
}

/////////////////////////////////////////

void IfElseCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "if " << *m_uslov << " then\n";
    izlaz << *m_ifBlok << "\n";
    izlaz <<  "else\n" << *m_elseBlok;
}

int IfElseCvor::interpretiraj(TablicaSimbola& tablica) const {
    if (m_uslov->interpretiraj(tablica)) {
        m_ifBlok->interpretiraj(tablica);
    } else {
        m_elseBlok->interpretiraj(tablica);
    }

    return 0;
}

/////////////////////////////////////////

void BlokCvor::ispisi(std::ostream& izlaz) const {
    if (m_niz) {
        izlaz << "begin\n";
        izlaz << *m_blok;
        izlaz << "end\n";
    } else {
        izlaz << *m_blok << "\n";
    }
}

int BlokCvor::interpretiraj(TablicaSimbola& tablica) const {
    m_blok->interpretiraj(tablica);

    return 0;
}

/////////////////////////////////////////

void SabiranjeCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") + (";
    izlaz << *m_desni << ")";
}

int SabiranjeCvor::interpretiraj(TablicaSimbola& tablica) const {
    return m_levi->interpretiraj(tablica) + m_desni->interpretiraj(tablica);
}

void OduzimanjeCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") - (";
    izlaz << *m_desni << ")";
}

int OduzimanjeCvor::interpretiraj(TablicaSimbola& tablica) const {
    return m_levi->interpretiraj(tablica) - m_desni->interpretiraj(tablica);
}

void ManjeCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") < (";
    izlaz << *m_desni << ")";
}

int ManjeCvor::interpretiraj(TablicaSimbola& tablica) const {
    return m_levi->interpretiraj(tablica) < m_desni->interpretiraj(tablica);
}

void VeceCvor::ispisi(std::ostream& izlaz) const {
    izlaz << "(" << *m_levi << ") > (";
    izlaz << *m_desni << ")";
}

int VeceCvor::interpretiraj(TablicaSimbola& tablica) const {
    return m_levi->interpretiraj(tablica) > m_desni->interpretiraj(tablica);
}

/////////////////////////////////////////

void PromenljivaCvor::ispisi(std::ostream& izlaz) const {
    izlaz << m_id;
}

int PromenljivaCvor::interpretiraj(TablicaSimbola& tablica) const {
    try {
        int vrednost = tablica.vratiVrednost(m_id);
        return vrednost;
    } catch (const char* poruka) {
        yyerror(poruka);
    }
    return 0;
}

void KonstantaCvor::ispisi(std::ostream& izlaz) const {
    izlaz << m_vrednost;
}

int KonstantaCvor::interpretiraj(TablicaSimbola& tablica) const {
    return m_vrednost;
}