#pragma once
#include "jeu/Grille.h"

namespace jdv {

class Tests {
public:
    static bool testerIterations(const Grille& depart, const Grille& attendue, int n);
    static bool lancerTests();
};

}
