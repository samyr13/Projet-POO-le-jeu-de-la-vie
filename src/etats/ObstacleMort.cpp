#include "etats/ObstacleMort.h"

namespace jdv {

const ObstacleMort& ObstacleMort::instance() {
    static ObstacleMort instance;
    return instance;
}

bool ObstacleMort::estVivant() const {
    return false;
}

bool ObstacleMort::estObstacle() const {
    return true;
}

// Un obstacle ne change jamais : on ne regarde ni les voisines ni la regle,
// donc on ne donne pas de nom aux parametres (sinon le compilateur previent qu'ils ne servent pas)
const Etat& ObstacleMort::suivant(int, const Regle&) const {
    return ObstacleMort::instance();
}

}
