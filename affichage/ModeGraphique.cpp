#include "affichage/ModeGraphique.h"
#include "jeu/Jeu.h"
#include "etats/Etat.h"
#include <SFML/Graphics.hpp>
#include <iostream>

namespace jdv {

ModeGraphique::ModeGraphique(int maxIterations, int millisecondes) : Mode(maxIterations), delai(sf::milliseconds(millisecondes)) {}

void ModeGraphique::executer(Jeu& jeu) {
    // Sous WSL, SFML affiche "Setting vertical sync not supported" en ouvrant la fenetre.
    // On coupe ses messages d'erreur le temps du create, puis on les remet.
    int iteration = 0;
    std::streambuf* ancienneSortie = sf::err().rdbuf(nullptr);
    fenetre.create(sf::VideoMode(800, 600), "Jeu de la Vie " + std::to_string(iteration) + " generations");
    sf::err().rdbuf(ancienneSortie);
    fenetre.setFramerateLimit(60);

    // On place la fenetre au milieu de l'ecran
    sf::VideoMode ecran = sf::VideoMode::getDesktopMode();
    int x = (static_cast<int>(ecran.width) - 800) / 2;
    int y = (static_cast<int>(ecran.height) - 600) / 2;
    fenetre.setPosition(sf::Vector2i(x, y));

    sf::Clock horloge;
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
            if (iteration==1) {
                std::string titre = "Jeu de la Vie - " + std::to_string(iteration) + " génération";
                fenetre.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));
            } else {
                std::string titre = "Jeu de la Vie - " + std::to_string(iteration) + " générations";
                fenetre.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));
            }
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

        sf::RectangleShape carre(sf::Vector2f(largeurCellule - 1.0f, hauteurCellule - 1.0f));

        // Vivante en noir, obstacle vivant en rouge, obstacle mort en gris.
        // Une cellule morte n'est pas dessinee : elle reste blanche.
        for (int i = 0; i < lignes; ++i) {
            for (int j = 0; j < colonnes; ++j) {
                const Cellule& cellule = grille.cellule(i, j);
                bool aDessiner = true;
                if (cellule.getEtat().estObstacle()) {
                    if (cellule.estVivant()) {
                        carre.setFillColor(sf::Color::Red);
                    } else {
                        carre.setFillColor(sf::Color(150, 150, 150));
                    }
                } else if (cellule.estVivant()) {
                    carre.setFillColor(sf::Color::Black);
                } else {
                    aDessiner = false;
                }

                if (aDessiner) {
                    carre.setPosition(j * largeurCellule, i * hauteurCellule);
                    fenetre.draw(carre);
                }
            }
        }

        fenetre.display();
    }
}

}
