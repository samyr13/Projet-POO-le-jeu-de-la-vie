#pragma once
#include "jeu/Jeu.h"
#include "affichage/Mode.h"
#include <SFML/Graphics.hpp>

namespace jdv{ 

class ModeGraphique : public Mode {
private:
sf::Time delai;
sf::RenderWindow fenetre;
public:
ModeGraphique(int maxIterations, int millisecondes);
void executer(Jeu& jeu) override;
};
}