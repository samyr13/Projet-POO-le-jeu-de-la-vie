#pragma once

namespace jdv { 

class Regle {
    public:
        virtual ~Regle() = default;
        virtual bool naissance(int voisines) const = 0;
        virtual bool survie(int voisines) const = 0;
};

}