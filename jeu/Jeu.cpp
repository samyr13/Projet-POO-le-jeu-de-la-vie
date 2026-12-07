#include "jeu/Jeu.h"
#include "jeu/Cellule.h"
#include "etats/Etat.h"
#include "jeu/Grille.h"
#include "regles/Regle.h"

namespace jdv {

Jeu::Jeu(const Grille& depart, const Regle& regle) : grille(depart), regle(regle), generation(0) {}

bool Jeu::avancer() {
    Grille nouvelleGrille = grille;
    for (int i = 0; i < grille.getLignes(); ++i) {
        for (int j = 0; j < grille.getColonnes(); ++j) {
            int voisinesVivantes = grille.compterVoisinesVivantes(i, j);
            const Etat& nouvelEtat = grille.cellule(i, j).getEtat().suivant(voisinesVivantes, regle);
            nouvelleGrille.cellule(i, j).changerEtat(nouvelEtat);
        }
    }
    if (nouvelleGrille == grille) {
        return false; 
    }
    grille = nouvelleGrille;
    ++generation;
    return true; 
}

const Grille& Jeu::getGrille() const {
    return grille;
}

Grille& Jeu::getGrille() {
    return grille;
}

int Jeu::getGeneration() const {
    return generation;
}

}