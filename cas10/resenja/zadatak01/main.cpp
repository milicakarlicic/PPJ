#include <iostream>
#include "izrazi.hpp"

int main() {
    Izraz* i1 = new Kosinus(
        new Sabiranje(
            new Promenljiva("x"),
            new Konstanta(0)
        )
    );

    TablicaSimbola tablica;
    tablica.dodajPromenljivu("x", 0);
    tablica.dodajPromenljivu("y", 5);

    std::cout << *i1 << " = " << i1->izracunaj(tablica) << std::endl;

    Izraz* i2 = i1->klon();
    std::cout << *i2 << " = " << i2->izracunaj(tablica) << std::endl;

    delete i1;
    delete i2;

    return 0;
}