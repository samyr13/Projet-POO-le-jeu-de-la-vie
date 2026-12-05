#include "affichage/ModeGraphique.h"
#include "jeu/Jeu.h"
#include <SFML/Graphics.hpp>

namespace jdv {

ModeGraphique::ModeGraphique(int maxIterations) : Mode(maxIterations) {}

void ModeGraphique::executer(Jeu& jeu) {
    fenetre.create(sf::VideoMode(800, 600), "Jeu de la Vie");
    fenetre.setFramerateLimit(60);
    delai = sf::seconds(0.5f);

    sf::Clock horloge;
    int iteration = 0;
    bool fini = false;

    while (fenetre.isOpen()) {
        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            if (evenement.type == sf::Event::Closed) {
                fenetre.close();
            } else if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Up && delai > sf::milliseconds(50)) {
                    delai -= sf::milliseconds(50);
                } else if (evenement.key.code == sf::Keyboard::Down && delai < sf::seconds(2)) {
                    delai += sf::milliseconds(50);
                }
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
