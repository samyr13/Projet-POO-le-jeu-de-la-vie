#pragma once
#include "regles/Regle.h"

 namespace jdv {

class RegleConway : public Regle {
    public:
        bool naissance(int voisines) const override;
        bool survie(int voisines) const override;
};

}