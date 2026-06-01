#ifndef MAGE_H
#define MAGE_H

#include "Character.h"

class Mage : public Character {
public:
    Mage(const string& name);
    int performAttack() override;
    void performDefend() override;
    string getClassName() override;
};

#endif