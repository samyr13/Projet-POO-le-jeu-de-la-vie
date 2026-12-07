#pragma once

#include "jeu/Grille.h"
#include "regles/Regle.h"

namespace jdv
{

    class Jeu
    {
    private:
        Grille grille;
        const Regle &regle;
        int generation;

    public:
        // Constructeur
        Jeu(const Grille &depart, const Regle &regle);

        // Getters
        const Grille &getGrille() const;
        Grille &getGrille();              // version modifiable (pour placer des motifs)
        int getGeneration() const;

        // Autres methodes
        bool avancer();
    };

}