#include "fichiers/GestionFichiers.h"
#include "fichiers/ErreurFichier.h"
#include "etats/Vivante.h"
#include <fstream>

namespace jdv {

Grille GestionFichiers::charger(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir le fichier : " + chemin);
    }

    // 1re ligne : les dimensions
    int lignes, colonnes;
    if (!(fichier >> lignes >> colonnes)) {
        throw ErreurFichier("Dimensions manquantes ou illisibles dans : " + chemin);
    }
    if (lignes <= 0 || colonnes <= 0) {
        throw ErreurFichier("Dimensions invalides (elles doivent être > 0) dans : " + chemin);
    }

    // Toutes les cellules naissent mortes (constructeur de Grille),
    // on ne passe donc à Vivante que celles qui valent 1.
    Grille grille(lignes, colonnes);
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            int valeur;
            if (!(fichier >> valeur)) {
                throw ErreurFichier("Il manque des cellules dans : " + chemin
                    + " (ligne " + std::to_string(l + 1)
                    + ", colonne " + std::to_string(c + 1) + ")");
            }
            if (valeur == 1) {
                grille.cellule(l, c).changerEtat(Vivante::instance());
            } else if (valeur != 0) {
                throw ErreurFichier("Valeur " + std::to_string(valeur)
                    + " invalide (0 ou 1 attendu) dans : " + chemin);
            }
        }
    }

    // Il ne doit rien rester après la grille
    int enTrop;
    if (fichier >> enTrop) {
        throw ErreurFichier("Plus de cellules que les dimensions annoncées dans : " + chemin);
    }

    return grille;
}

void GestionFichiers::sauvegarder(const Grille& grille, const std::string& chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible de créer le fichier : " + chemin);
    }

    fichier << grille.getLignes() << ' ' << grille.getColonnes() << '\n';
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            if (c > 0) {
                fichier << ' ';
            }
            fichier << (grille.cellule(l, c).estVivant() ? 1 : 0);
        }
        fichier << '\n';
    }
}

}