#pragma once
#include "jeu/Jeu.h"


namespace jdv{ 

class Mode {
protected:
int maxIterations;
public:
explicit Mode(int maxIterations) : maxIterations(maxIterations) {}
virtual ~Mode() = default;
virtual void executer(Jeu& jeu) = 0;

};
}