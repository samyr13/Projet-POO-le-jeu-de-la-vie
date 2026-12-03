#pragma once
#include <vector>
#include "jeu/Cellule.h"

namespace jdv {

class Grille {
private:
    int lignes;
    int colonnes;
    std::vector<std::vector<Cellule>> cellules;
public:
    Grille(int lignes, int colonnes);
    int getLignes() const;
    int getColonnes() const;
    Cellule& cellule(int l, int c);
    const Cellule& cellule(int l, int c) const; //ajouté pour permettre la lecture de cellules dans une grille constante
    int compterVoisinesVivantes(int l, int c) const;
    bool operator==(const Grille& autre) const;
};

}