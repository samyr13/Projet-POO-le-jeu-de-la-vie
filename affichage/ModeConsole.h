#pragma once
#include "affichage/Mode.h"
#include <string>

namespace jdv {

class ModeConsole : public Mode {
private:
    std::string dossier;
    void afficherGrille(const Grille& grille, int generation) const;
public:
    ModeConsole(std::string dossier, int maxIterations);
    void executer(Jeu& jeu) override;
};

}
