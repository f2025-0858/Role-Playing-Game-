#ifndef ARMOR_H
#define ARMOR_H

#include "Item.h"

class Armor : public Item {
private:
    int defenseBonus;

public:
    Armor(const string& name, const string& description,
          int defenseBonus, int price);

    int getDefenseBonus() const;
    void use() override;
    void display() const override;
};

#endif