#include "jeu/Grille.h"
#include "jeu/Cellule.h"
#include "etats/Morte.h"

namespace jdv {

Grille::Grille(int lignes, int colonnes) 
    : lignes(lignes), 
      colonnes(colonnes), 
      cellules(lignes, std::vector<Cellule>(colonnes, Cellule(Morte::instance()))),
      torique(false) {}

int Grille::getLignes() const {
    return lignes;
}

int Grille::getColonnes() const {
    return colonnes;
}

void Grille::setTorique(bool torique) {
    this->torique = torique;
}

Cellule& Grille::cellule(int l, int c) {
    return cellules[l][c];
}
const Cellule& Grille::cellule(int l, int c) const {
    return cellules[l][c]; 
}

void Grille::placerMotif(const std::vector<std::pair<int, int>>& motif,
                         int ligneDepart, int colonneDepart,
                         const Etat& etat) {
    for (const auto& pos : motif) {
        int l = ligneDepart + pos.first;     // pos.first  = décalage en ligne
        int c = colonneDepart + pos.second;  // pos.second = décalage en colonne

        if (torique) {
            // ramène dans la grille, même si l ou c est négatif
            l = ((l % lignes) + lignes) % lignes;
            c = ((c % colonnes) + colonnes) % colonnes;
        }

        if (l >= 0 && l < lignes && c >= 0 && c < colonnes) {
            cellules[l][c].changerEtat(etat);
        }
    }
}
int Grille::compterVoisinesVivantes(int l, int c) const {
    int compte = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue; 
            int voisinLigne = l + i;
            int voisinColonne = c + j;
            if (torique) {
                voisinLigne = (voisinLigne + lignes) % lignes;
                voisinColonne = (voisinColonne + colonnes) % colonnes;
            }
            if (voisinLigne >= 0 && voisinLigne < lignes && voisinColonne >= 0 && voisinColonne < colonnes) {
                if (cellules[voisinLigne][voisinColonne].estVivant()) {
                    ++compte;
                }
            }
        }
    }
    return compte;
}

bool Grille::operator==(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            if (&cellules[i][j].getEtat() != &autre.cellules[i][j].getEtat()) {
                return false;
            }
        }
    }
    return true;
}

}
