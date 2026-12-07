#pragma once
#include "etats/Etat.h"

namespace jdv {

class Morte : public Etat {
    private:
        Morte() = default;
    public:
        static const Morte& instance();
        bool estVivant() const override;
        const Etat& suivant(int voisines, const Regle& regle) const override;
        Morte(const Morte&) = delete;
        Morte& operator=(const Morte&) = delete;
    };
}