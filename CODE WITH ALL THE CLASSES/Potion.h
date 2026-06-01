#ifndef POTION_H
#define POTION_H

#include "Item.h"

enum class PotionType {
    HEALTH,
    MANA
};

class Potion : public Item {
private:
    PotionType potionType;
    int restoreAmount;

public:
    Potion(const string& name, const string& description,
           PotionType potionType, int restoreAmount, int price);

    PotionType getPotionType()  const;
    int        getRestoreAmount() const;

    void use() override;
    void display() const override;
};

#endif