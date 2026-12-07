#pragma once

namespace jdv {

class Etat;

class Cellule {
private:
    const Etat* etat;
public:
    // Constructeur
    Cellule(const Etat& etatInitial);

    // Getters
    const Etat& getEtat() const;

    // Setters
    void changerEtat(const Etat& nouvelEtat);

    // Autres methodes
    bool estVivant() const;
};

}
