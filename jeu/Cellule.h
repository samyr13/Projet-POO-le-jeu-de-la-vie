#pragma once

namespace jdv {

class Etat;

class Cellule {
private:
    const Etat* etat;
public:
    Cellule(const Etat& etatInitial);
    bool estVivant() const;
    const Etat& getEtat() const;
    void changerEtat(const Etat& nouvelEtat);
};

}
