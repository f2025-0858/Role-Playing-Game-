#ifndef WEAPON_H
#define WEAPON_H

#include "Item.h"

class Weapon : public Item {
private:
    int attackBonus;

public:
    Weapon(const string& name, const string& description,
           int attackBonus, int price);

    int getAttackBonus() const;
    void use() override;
    void display() const override;
};

#endif