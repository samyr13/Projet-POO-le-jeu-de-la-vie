#pragma once
#include "Grille.h"
#include "Regle.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>



class jeu::Jeu {
    private:
        grille *grille;
        const regle *regle;
        int generation;
    public:
        Jeu(grille depart, const regle *regle);
        bool avancer();
        const grille *getGrille() const;
        int getGeneration() const;
    };