#pragma once
#include "etats/Etat.h"

namespace jdv {

// Cellule obstacle morte : elle reste morte pour toujours
class ObstacleMort : public Etat {
    private:
        ObstacleMort() = default;
    public:
        static const ObstacleMort& instance();
        bool estVivant() const override;
        bool estObstacle() const override;
        const Etat& suivant(int voisines, const Regle& regle) const override;
        ObstacleMort(const ObstacleMort&) = delete;
        ObstacleMort& operator=(const ObstacleMort&) = delete;
    };
}
