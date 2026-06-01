#include "Armor.h"
#include <iostream>
using namespace std;

Armor::Armor(const string& name, const string& description,
             int defenseBonus, int price)
    : Item(name, description, ItemType::ARMOR, defenseBonus, price),
      defenseBonus(defenseBonus) {}

int Armor::getDefenseBonus() const {
    return defenseBonus;
}

void Armor::use() {
    cout << getName() << " equipped! Defense +" << defenseBonus << "\n";
}

void Armor::display() const {
    Item::display();
    cout << "Defense Bonus: +" << defenseBonus << "\n";
}
