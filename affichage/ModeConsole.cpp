#include "affichage/ModeConsole.h"
#include "fichiers/GestionFichiers.h"
#include "fichiers/ErreurFichier.h"
#include "jeu/Jeu.h"
#include "etats/Etat.h"
#include <filesystem>
#include <iostream>
#include <string>

namespace jdv {

ModeConsole::ModeConsole(std::string dossier, int maxIterations) : Mode(maxIterations), dossier(dossier) {}

void ModeConsole::executer(Jeu& jeu) {
    std::error_code erreur;
    std::filesystem::create_directories(dossier, erreur);
    if (erreur) {
        throw ErreurFichier("Impossible de creer le dossier : " + dossier);
    }

    GestionFichiers::sauvegarder(jeu.getGrille(), dossier + "/generation_0.txt");
    afficherGrille(jeu.getGrille(), 0);

    for (int i = 1; i <= maxIterations; ++i) {
        if (!jeu.avancer()) {
            std::cout << "La grille est stable a partir de la generation " << jeu.getGeneration() << "." << std::endl;
            break;
        }
        GestionFichiers::sauvegarder(jeu.getGrille(), dossier + "/generation_" + std::to_string(i) + ".txt");
        afficherGrille(jeu.getGrille(), i);
    }

    std::cout << "Les generations sont enregistrees dans le dossier " << dossier << std::endl;
}

void ModeConsole::afficherGrille(const Grille& grille, int generation) const {
    std::cout << "Generation " << generation << " :" << std::endl;
    for (int i = 0; i < grille.getLignes(); ++i) {
        for (int j = 0; j < grille.getColonnes(); ++j) {
            const Cellule& cellule = grille.cellule(i, j);
            if (cellule.getEtat().estObstacle()) {
                if (cellule.estVivant()) {
                    std::cout << "@ ";
                } else {
                    std::cout << "x ";
                }
            } else if (cellule.estVivant()) {
                std::cout << "# ";
            } else {
                std::cout << ". ";
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

}
