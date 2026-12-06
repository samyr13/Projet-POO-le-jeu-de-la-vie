#include "fichiers/GestionFichiers.h"
#include "fichiers/ErreurFichier.h"
#include "jeu/Jeu.h"
#include "regles/RegleConway.h"
#include "affichage/Mode.h"
#include "affichage/ModeConsole.h"
#include "affichage/ModeGraphique.h"
#include "tests/Tests.h"
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

using namespace jdv;

int main(int argc, char* argv[]) {
    if (argc >= 2 && std::string(argv[1]) == "--test") {
        if (Tests::lancerTests()) {
            return 0;
        } else {
            return 1;
        }
    }

    std::string chemin;
    if (argc >= 2) {
        chemin = argv[1];
    } else {
        std::cout << "Chemin du fichier de depart (ex : exemples/planeur.txt) : ";
        std::getline(std::cin, chemin);
    }

    try {
        Grille depart = GestionFichiers::charger(chemin);

        std::string reponse;
        std::cout << "Grille torique ? (o/n) : ";
        std::cin >> reponse;
        if (reponse == "o") {
            depart.setTorique(true);
        }

        RegleConway regle;
        Jeu jeu(depart, regle);

        int choix = 0;
        std::cout << "Choisissez le mode d'affichage (1 pour console, 2 pour graphique) : ";
        std::cin >> choix;
        if (choix != 1 && choix != 2) {
            std::cerr << "Choix invalide : tapez 1 ou 2." << std::endl;
            return 1;
        }

        int maxIterations = 0;
        std::cout << "Nombre maximum d'iterations : ";
        std::cin >> maxIterations;
        if (maxIterations <= 0) {
            std::cerr << "Le nombre d'iterations doit etre un entier superieur a 0." << std::endl;
            return 1;
        }

        std::unique_ptr<Mode> mode;
        if (choix == 1) {
            std::string dossier = std::filesystem::path(chemin).stem().string() + "_out";
            mode = std::make_unique<ModeConsole>(dossier, maxIterations);
        } else {
            int delai = 0;
            std::cout << "Delai entre deux generations (en millisecondes) : ";
            std::cin >> delai;
            if (delai <= 0) {
                std::cerr << "Le delai doit etre un entier superieur a 0." << std::endl;
                return 1;
            }
            mode = std::make_unique<ModeGraphique>(maxIterations, delai);
        }

        mode->executer(jeu);
    } catch (const ErreurFichier& e) {
        std::cerr << "Erreur de fichier : " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
