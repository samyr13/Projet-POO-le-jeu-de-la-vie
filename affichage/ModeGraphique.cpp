#include "affichage/ModeGraphique.h"
#include "jeu/Jeu.h"
#include <SFML/Graphics.hpp>

namespace jdv {

ModeGraphique::ModeGraphique(int maxIterations, int millisecondes) : Mode(maxIterations), delai(sf::milliseconds(millisecondes)) {}

void ModeGraphique::executer(Jeu& jeu) {
    // Sous WSL, SFML affiche "Setting vertical sync not supported" en ouvrant la fenetre.
    // On coupe ses messages d'erreur le temps du create, puis on les remet.
    std::streambuf* ancienneSortie = sf::err().rdbuf(nullptr);
    fenetre.create(sf::VideoMode(800, 600), "Jeu de la Vie");
    sf::err().rdbuf(ancienneSortie);
    fenetre.setFramerateLimit(60);

    // On place la fenetre au milieu de l'ecran
    sf::VideoMode ecran = sf::VideoMode::getDesktopMode();
    int x = (static_cast<int>(ecran.width) - 800) / 2;
    int y = (static_cast<int>(ecran.height) - 600) / 2;
    fenetre.setPosition(sf::Vector2i(x, y));

    sf::Clock horloge;
    int iteration = 0;
    bool fini = false;

    while (fenetre.isOpen()) {
        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            if (evenement.type == sf::Event::Closed) {
                fenetre.close();
            }
        }

        if (!fini && horloge.getElapsedTime() >= delai) {
            bool aChange = jeu.avancer();
            ++iteration;
            if (!aChange || iteration >= maxIterations) {
                fini = true;
            }
            horloge.restart();
        }

        fenetre.clear(sf::Color::White);

        const Grille& grille = jeu.getGrille();
        int lignes = grille.getLignes();
        int colonnes = grille.getColonnes();

        float largeurCellule = static_cast<float>(fenetre.getSize().x) / colonnes;
        float hauteurCellule = static_cast<float>(fenetre.getSize().y) / lignes;

        sf::RectangleShape cellule(sf::Vector2f(largeurCellule - 1.0f, hauteurCellule - 1.0f));
        cellule.setFillColor(sf::Color::Black);

        for (int i = 0; i < lignes; ++i) {
            for (int j = 0; j < colonnes; ++j) {
                if (grille.cellule(i, j).estVivant()) {
                    cellule.setPosition(j * largeurCellule, i * hauteurCellule);
                    fenetre.draw(cellule);
                }
            }
        }

        fenetre.display();
    }
}

}
