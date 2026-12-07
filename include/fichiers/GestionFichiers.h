#pragma once
#include "jeu/Grille.h"
#include <string>

namespace jdv {

class GestionFichiers {
public:
static Grille charger(const std::string& chemin) ;
static void sauvegarder(const Grille& grille, const std::string& chemin) ;
};

}