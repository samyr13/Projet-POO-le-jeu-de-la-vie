#pragma once

class Etat {
    public:
        ~Etat() = default;
        bool estVivant() const = 0;
        const Etat& suivant(int voisines, const Regle& regle) const = 0;
}