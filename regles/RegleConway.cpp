#include "regles/RegleConway.h"

namespace jdv {
bool RegleConway::naissance(int voisines) const {
    return voisines == 3;
}

bool RegleConway::survie(int voisines) const {
    return voisines == 2 || voisines == 3;
}
} 