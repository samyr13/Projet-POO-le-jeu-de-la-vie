#pragma once

#include "jeu/Grille.h"
#include "regles/Regle.h"

namespace jdv {

class Jeu {
private:
    Grille grille;
    const Regle& regle;
    int generation;

public:
    Jeu(const Grille& depart, const Regle& regle); 
    bool avancer();
    const Grille& getGrille() const;
    int getGeneration() const;
};

}
