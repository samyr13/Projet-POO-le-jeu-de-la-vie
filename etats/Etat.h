#pragma once

namespace jdv{ class Regle;

class Etat {
    public:
        virtual ~Etat() = default;
        virtual bool estVivant() const = 0;
        // Pas virtuelle pure : par defaut un etat n'est pas un obstacle,
        // seuls ObstacleVivant et ObstacleMort la redefinissent
        virtual bool estObstacle() const { return false; }
        virtual const Etat& suivant(int voisines, const Regle& regle) const = 0;
};
}