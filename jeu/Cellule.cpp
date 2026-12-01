#include "jeu/Cellule.h"
#include "etats/Etat.h"

namespace jdv {

Cellule::Cellule(const Etat& etatInitial) : etat(&etatInitial) {}

bool Cellule::estVivant() const {
    return etat->estVivant();
}

const Etat& Cellule::getEtat() const {
    return *etat;
}

void Cellule::changerEtat(const Etat& nouvelEtat) {
    etat = &nouvelEtat;
}

}
