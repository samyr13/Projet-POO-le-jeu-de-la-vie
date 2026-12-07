#include "etats/Vivante.h"
#include "etats/Morte.h"
#include "regles/Regle.h"

namespace jdv {

const Vivante& Vivante::instance() {
    static Vivante instance;
    return instance;
}

bool Vivante::estVivant() const {
    return true;
}

const Etat& Vivante::suivant(int voisines, const Regle& regle) const {
    if (regle.survie(voisines)) {
        return Vivante::instance();
    } else {
        return Morte::instance();
    }
}

}