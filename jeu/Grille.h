#pragma once
#include <vector>
#include "jeu/Cellule.h"

namespace jdv
{

    class Grille
    {
    private:
        int lignes;
        int colonnes;
        std::vector<std::vector<Cellule>> cellules;
        bool torique;

    public:
        // Constructeur
        Grille(int lignes, int colonnes);

        // Getters
        int getLignes() const;
        int getColonnes() const;

        // Setters
        void setTorique(bool torique);
        void placerMotif(const std::vector<std::pair<int, int>> &motif,
                         int ligneDepart, int colonneDepart,
                         const Etat &etat);

        // Autres methodes
        Cellule &cellule(int l, int c);
        const Cellule &cellule(int l, int c) const;
        int compterVoisinesVivantes(int l, int c) const;
        bool operator==(const Grille &autre) const;
    };

}