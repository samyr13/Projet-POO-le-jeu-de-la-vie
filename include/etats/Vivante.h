#pragma once
#include "etats/Etat.h"

namespace jdv {

class Vivante : public Etat {
    private:
        Vivante() = default;
    public:
        static const Vivante& instance();
        bool estVivant() const override;
        const Etat& suivant(int voisines, const Regle& regle) const override;
        Vivante(const Vivante&) = delete;
        Vivante& operator=(const Vivante&) = delete;
    };
}