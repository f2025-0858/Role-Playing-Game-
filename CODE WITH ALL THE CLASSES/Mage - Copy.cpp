#include "Mage.h"
#include <iostream>
using namespace std;

Mage::Mage(const string& name)
    : Character(name, "A powerful spell caster", 80, 100, 22, 5, 10) {}

int Mage::performAttack() {
    if (mp >= 10) {
        mp -= 10;
        int damage = attack + 8;
        cout << getName() << " casts Fireball! Damage: " << damage << "\n";
        return damage;
    } else {
        cout << getName() << " has no mana! Uses basic attack.\n";
        return attack - 5;
    }
}

void Mage::performDefend() {
    defense += 5;
    cout << getName() << " conjures a magic barrier!\n";
}

string Mage::getClassName() { return "Mage"; }