#include "Weapon.h"
#include <iostream>
using namespace std;

Weapon::Weapon(const string& name, const string& description,
               int attackBonus, int price)
    : Item(name, description, ItemType::WEAPON, attackBonus, price),
      attackBonus(attackBonus) {}

int Weapon::getAttackBonus() const { return attackBonus; }

void Weapon::use() {
    cout << getName() << " equipped! Attack +" << attackBonus << "\n";
}

void Weapon::display() const {
    Item::display();
    cout << "Attack Bonus: +" << attackBonus << "\n";
}