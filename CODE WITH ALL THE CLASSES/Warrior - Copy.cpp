#include "Warrior.h"
#include <iostream>
using namespace std;

Warrior::Warrior(const string& name)
    : Character(name, "A strong and tough fighter", 120, 30, 18, 12, 8) {}

int Warrior::performAttack() {
    int damage = attack + 5;
    cout << getName() << " strikes with a heavy sword! Damage: " << damage << "\n";
    return damage;
}

void Warrior::performDefend() {
    defense += 8;
    cout << getName() << " raises shield! Defense increased!\n";
}

string Warrior::getClassName() { return "Warrior"; }