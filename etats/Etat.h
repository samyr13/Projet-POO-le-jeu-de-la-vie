#pragma once

namespace jdv{ class Regle;

class Etat {
    public:
        virtual ~Etat() = default;
        virtual bool estVivant() const = 0;
        virtual const Etat& suivant(int voisines, const Regle& regle) const = 0;
};
}