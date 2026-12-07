#include "etats/Morte.h"
#include "regles/Regle.h"
#include "etats/Vivante.h"


namespace jdv {

const Morte& Morte::instance() {
    static Morte instance;
    return instance;
}

bool Morte::estVivant() const {
    return false;
}

const Etat& Morte::suivant(int voisines, const Regle& regle) const {
    if (regle.naissance(voisines)) {
        return Vivante::instance();
    } else {
        return Morte::instance();
    }
}

}