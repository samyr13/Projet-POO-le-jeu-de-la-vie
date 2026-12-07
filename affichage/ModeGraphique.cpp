#include "affichage/ModeGraphique.h"
#include "jeu/Jeu.h"
#include "jeu/Motifs.h"
#include "etats/Etat.h"
#include "etats/Vivante.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <map>

namespace jdv
{

    ModeGraphique::ModeGraphique(int maxIterations, int millisecondes) : Mode(maxIterations), delai(sf::milliseconds(millisecondes)) {}

    void ModeGraphique::executer(Jeu &jeu)
    {
        // Dimensions : la grille en haut, un bandeau d'aide en bas
        const int LARGEUR = 800;
        const int HAUTEUR_GRILLE = 600;
        const int HAUTEUR_BANDEAU = 30;

        // Sous WSL, SFML affiche "Setting vertical sync not supported" en ouvrant la fenetre.
        // On coupe ses messages d'erreur le temps du create, puis on les remet.
        int iteration = 0;
        std::streambuf *ancienneSortie = sf::err().rdbuf(nullptr);
        fenetre.create(sf::VideoMode(LARGEUR, HAUTEUR_GRILLE + HAUTEUR_BANDEAU),
                       "Jeu de la Vie " + std::to_string(iteration) + " generations");
        sf::err().rdbuf(ancienneSortie);
        fenetre.setFramerateLimit(60);

        // On place la fenetre au milieu de l'ecran
        sf::VideoMode ecran = sf::VideoMode::getDesktopMode();
        int x = (static_cast<int>(ecran.width) - LARGEUR) / 2;
        int y = (static_cast<int>(ecran.height) - (HAUTEUR_GRILLE + HAUTEUR_BANDEAU)) / 2;
        fenetre.setPosition(sf::Vector2i(x, y));

        sf::Clock horloge;
        bool fini = false;

        // Touche du clavier -> motif a placer sous la souris
        const std::map<sf::Keyboard::Key, Motif> motifsParTouche = {
            {sf::Keyboard::B, BLOC},
            {sf::Keyboard::C, CESI},
            {sf::Keyboard::G, PLANEUR},
            {sf::Keyboard::F, FLECHE},
            {sf::Keyboard::V, VAISSEAU},
        };
        std::cout << "Touches : B = bloc | C = cesi | G = planeur | F = fleche | V = vaisseau"
                  << " (le motif apparait sous la souris)" << std::endl;

        // Bandeau d'aide en bas de la fenetre
        sf::RectangleShape bandeau(sf::Vector2f(LARGEUR, HAUTEUR_BANDEAU));
        bandeau.setPosition(0.f, HAUTEUR_GRILLE);
        bandeau.setFillColor(sf::Color(220, 220, 220));

        sf::Font police;
        bool policeOk = police.loadFromFile("polices/DejaVuSans.ttf");
        if (!policeOk)
        {
            std::cerr << "Police introuvable : l'aide ne sera pas affichee dans la fenetre" << std::endl;
        }
        sf::Text aide;
        if (policeOk)
        {
            aide.setFont(police);
            aide.setString("B : bloc   |   C : cesi   |   G : planeur   |   F : fleche   |   V : vaisseau");
            aide.setCharacterSize(14);
            aide.setFillColor(sf::Color::Black);
            // centre le texte dans le bandeau
            sf::FloatRect bornes = aide.getLocalBounds();
            aide.setOrigin(bornes.left + bornes.width / 2.f, bornes.top + bornes.height / 2.f);
            aide.setPosition(LARGEUR / 2.f, HAUTEUR_GRILLE + HAUTEUR_BANDEAU / 2.f);
        }

        while (fenetre.isOpen())
        {
            sf::Event evenement;
            while (fenetre.pollEvent(evenement))
            {
                if (evenement.type == sf::Event::Closed)
                {
                    fenetre.close();
                }
                else if (evenement.type == sf::Event::KeyPressed)
                {
                    auto it = motifsParTouche.find(evenement.key.code);
                    if (it != motifsParTouche.end())
                    {
                        Grille &grilleModifiable = jeu.getGrille();
                        // position de la souris convertie en coordonnees de dessin
                        // (reste juste meme si la fenetre est agrandie)
                        sf::Vector2f souris = fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre));

                        // On ne place rien si la souris est hors de la grille (ou sur le bandeau)
                        if (souris.x >= 0 && souris.x < LARGEUR && souris.y >= 0 && souris.y < HAUTEUR_GRILLE)
                        {
                            int ligne = static_cast<int>(souris.y * grilleModifiable.getLignes() / HAUTEUR_GRILLE);
                            int colonne = static_cast<int>(souris.x * grilleModifiable.getColonnes() / LARGEUR);
                            grilleModifiable.placerMotif(it->second, ligne, colonne, Vivante::instance());

                            // Si le jeu s'etait arrete (grille stable), on le relance
                            if (iteration < maxIterations)
                            {
                                fini = false;
                            }
                        }
                    }
                }
            }

            if (!fini && horloge.getElapsedTime() >= delai)
            {
                bool aChange = jeu.avancer();
                ++iteration;
                if (iteration <= 1)
                {
                    std::string titre = "Jeu de la Vie - " + std::to_string(iteration) + " génération";
                    fenetre.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));
                }
                else
                {
                    std::string titre = "Jeu de la Vie - " + std::to_string(iteration) + " générations";
                    fenetre.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));
                }
                if (!aChange || iteration >= maxIterations)
                {
                    fini = true;
                }
                horloge.restart();
            }

            fenetre.clear(sf::Color::White);

            const Grille &grille = jeu.getGrille();
            int lignes = grille.getLignes();
            int colonnes = grille.getColonnes();

            float largeurCellule = static_cast<float>(LARGEUR) / colonnes;
            float hauteurCellule = static_cast<float>(HAUTEUR_GRILLE) / lignes;

            sf::RectangleShape carre(sf::Vector2f(largeurCellule - 1.0f, hauteurCellule - 1.0f));

            // Vivante en noir, obstacle vivant en rouge, obstacle mort en gris.
            // Une cellule morte n'est pas dessinee : elle reste blanche.
            for (int i = 0; i < lignes; ++i)
            {
                for (int j = 0; j < colonnes; ++j)
                {
                    const Cellule &cellule = grille.cellule(i, j);
                    bool aDessiner = true;
                    if (cellule.getEtat().estObstacle())
                    {
                        if (cellule.estVivant())
                        {
                            carre.setFillColor(sf::Color::Red);
                        }
                        else
                        {
                            carre.setFillColor(sf::Color(150, 150, 150));
                        }
                    }
                    else if (cellule.estVivant())
                    {
                        carre.setFillColor(sf::Color::Black);
                    }
                    else
                    {
                        aDessiner = false;
                    }

                    if (aDessiner)
                    {
                        carre.setPosition(j * largeurCellule, i * hauteurCellule);
                        fenetre.draw(carre);
                    }
                }
            }

            // Bandeau d'aide (dessine apres la grille)
            fenetre.draw(bandeau);
            if (policeOk)
            {
                fenetre.draw(aide);
            }

            fenetre.display();
        }
    }

}