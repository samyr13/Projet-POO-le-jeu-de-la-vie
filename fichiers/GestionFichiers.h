#pragma once
#include "jeu/Grille.h"
#include "regles/Regle.h"

namespace jdv {

class GestionFichiers {
public:
Grille charger(const std::string& chemin) const;
void sauvegarder(const Grille& grille, const std::string& chemin) const;
};

}