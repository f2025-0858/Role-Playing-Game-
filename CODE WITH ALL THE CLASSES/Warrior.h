#ifndef WARRIOR_H
#define WARRIOR_H

#include "Character.h"

class Warrior : public Character {
public:
    Warrior(const string& name);
    int performAttack() override;
    void performDefend() override;
    string getClassName() override;
};

#endif