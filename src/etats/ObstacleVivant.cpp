#include "etats/ObstacleVivant.h"

namespace jdv {

const ObstacleVivant& ObstacleVivant::instance() {
    static ObstacleVivant instance;
    return instance;
}

bool ObstacleVivant::estVivant() const {
    return true;
}

bool ObstacleVivant::estObstacle() const {
    return true;
}

// Un obstacle ne change jamais : on ne regarde ni les voisines ni la regle,
// donc on ne donne pas de nom aux parametres (sinon le compilateur previent qu'ils ne servent pas)
const Etat& ObstacleVivant::suivant(int, const Regle&) const {
    return ObstacleVivant::instance();
}

}
