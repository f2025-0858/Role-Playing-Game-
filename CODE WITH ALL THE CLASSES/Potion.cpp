#include "Potion.h"
#include <iostream>
using namespace std;

Potion::Potion(const string& name, const string& description,
               PotionType potionType, int restoreAmount, int price)
    : Item(name, description, ItemType::POTION, restoreAmount, price),
      potionType(potionType), restoreAmount(restoreAmount) {}

PotionType Potion::getPotionType()    const { return potionType; }
int        Potion::getRestoreAmount() const { return restoreAmount; }

void Potion::use() {
    if (potionType == PotionType::HEALTH) {
        cout << getName() << " used! Restored " << restoreAmount << " HP\n";
    } else {
        cout << getName() << " used! Restored " << restoreAmount << " MP\n";
    }
}

void Potion::display() const {
    Item::display();
    if (potionType == PotionType::HEALTH) {
        cout << "Restores: " << restoreAmount << " HP\n";
    } else {
        cout << "Restores: " << restoreAmount << " MP\n";
    }
}