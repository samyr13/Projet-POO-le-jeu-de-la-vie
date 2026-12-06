#include "fichiers/GestionFichiers.h"
#include "fichiers/ErreurFichier.h"
#include "jeu/Grille.h"
#include "jeu/Cellule.h"
#include "etats/Vivante.h"
#include "etats/Morte.h"
#include "etats/ObstacleVivant.h"
#include "etats/ObstacleMort.h"
#include <fstream>
#include <string>

namespace jdv {

Grille GestionFichiers::charger(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir le fichier pour la lecture : " + chemin);
    }

    int lignes, colonnes;
    if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0) {
        throw ErreurFichier("Dimensions invalides dans le fichier : " + chemin);
    }
    
    Grille grille(lignes, colonnes);

    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            int etat;
            // 0 = morte, 1 = vivante, 2 = obstacle mort, 3 = obstacle vivant
            if (!(fichier >> etat) || etat < 0 || etat > 3) {
                throw ErreurFichier("État de cellule invalide dans le fichier : " + chemin);
            }
            if (etat == 1) {
                grille.cellule(i, j).changerEtat(Vivante::instance());
            } else if (etat == 2) {
                grille.cellule(i, j).changerEtat(ObstacleMort::instance());
            } else if (etat == 3) {
                grille.cellule(i, j).changerEtat(ObstacleVivant::instance());
            } else {
                grille.cellule(i, j).changerEtat(Morte::instance());
            }
        }
    }

    int enTrop;
    if (fichier >> enTrop) {
        throw ErreurFichier("Trop de cellules dans le fichier : " + chemin);
    }

    return grille;
}

void GestionFichiers::sauvegarder(const Grille& grille, const std::string& chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir le fichier pour l'écriture : " + chemin);
    }

    fichier << grille.getLignes() << " " << grille.getColonnes() << "\n";

    for (int i = 0; i < grille.getLignes(); ++i) {
        for (int j = 0; j < grille.getColonnes(); ++j) {
            const Cellule& cellule = grille.cellule(i, j);
            if (cellule.getEtat().estObstacle()) {
                if (cellule.estVivant()) {
                    fichier << 3;
                } else {
                    fichier << 2;
                }
            } else if (cellule.estVivant()) {
                fichier << 1;
            } else {
                fichier << 0;
            }
            if (j < grille.getColonnes() - 1) {
                fichier << " ";
            }
        }
        fichier << "\n";
    }
}

} 
