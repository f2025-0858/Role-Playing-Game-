#ifndef ARCHER_H
#define ARCHER_H

#include "Character.h"

class Archer : public Character {
public:
    Archer(const string& name);
    int performAttack() override;
    void performDefend() override;
    string getClassName() override;
};

#endif