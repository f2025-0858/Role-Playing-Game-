#include "Archer.h"
#include <iostream>
using namespace std;

Archer::Archer(const string& name)
    : Character(name, "A fast and sneaky fighter", 95, 50, 15, 7, 18) {}

int Archer::performAttack() {
    int damage = attack + 3;
    cout << getName() << " fires two arrows! Damage: " << damage << "\n";
    return damage;
}

void Archer::performDefend() {
    speed += 5;
    cout << getName() << " dodges swiftly!\n";
}

string Archer::getClassName() { return "Archer"; }