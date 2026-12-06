#pragma once
#include "etats/Etat.h"

namespace jdv {

// Cellule obstacle vivante : elle reste vivante pour toujours
class ObstacleVivant : public Etat {
    private:
        ObstacleVivant() = default;
    public:
        static const ObstacleVivant& instance();
        bool estVivant() const override;
        bool estObstacle() const override;
        const Etat& suivant(int voisines, const Regle& regle) const override;
        ObstacleVivant(const ObstacleVivant&) = delete;
        ObstacleVivant& operator=(const ObstacleVivant&) = delete;
    };
}
