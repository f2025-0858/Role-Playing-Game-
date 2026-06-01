#include "Character.h"
#include <iostream>
using namespace std;

Character::Character(const string& name, const string& description,
                     int hp, int mp, int attack, int defense, int speed)
    : Entity(name, description),
      hp(hp), maxHp(hp), mp(mp), maxMp(mp),
      attack(attack), defense(defense),
      speed(speed), level(1), experience(0), gold(0) {}

Character::~Character() {}

int Character::getHp()         const { return hp; }
int Character::getMaxHp()      const { return maxHp; }
int Character::getMp()         const { return mp; }
int Character::getMaxMp()      const { return maxMp; }
int Character::getAttack()     const { return attack; }
int Character::getDefense()    const { return defense; }
int Character::getSpeed()      const { return speed; }
int Character::getLevel()      const { return level; }
int Character::getExperience() const { return experience; }
int Character::getGold()       const { return gold; }

void Character::setHp(int h)   {
    hp = h;
    if (hp < 0) hp = 0;
    if (hp > maxHp) hp = maxHp;
}

void Character::setMp(int m)   {
    mp = m;
    if (mp < 0) mp = 0;
    if (mp > maxMp) mp = maxMp;
}

void Character::setGold(int g) { gold = g; }

void Character::setFullStats(int h, int mh, int m, int mm,
                             int atk, int def, int spd,
                             int lvl, int exp, int g) {
    maxHp = mh;
    maxMp = mm;
    attack = atk;
    defense = def;
    speed = spd;
    level = lvl;
    experience = exp;
    gold = g;
    setHp(h);
    setMp(m);
}

void Character::addAttack(int amount) {
    attack += amount;
}

void Character::addDefense(int amount) {
    defense += amount;
}

bool Character::isAlive() const { return hp > 0; }

void Character::gainExperience(int exp) {
    experience += exp;
    cout << getName() << " gained " << exp << " experience!\n";
    if (experience >= level * 100) {
        levelUp();
    }
}

void Character::levelUp() {
    level++;
    maxHp   += 10;
    hp       = maxHp;
    maxMp   += 5;
    mp       = maxMp;
    attack  += 3;
    defense += 2;
    speed   += 1;
    cout << "\n*** " << getName() << " leveled up to Level " << level << "! ***\n";
}

void Character::heal(int amount) {
    hp += amount;
    if (hp > maxHp) hp = maxHp;
    cout << getName() << " healed " << amount << " hp!\n";
}

void Character::restoreMp(int amount) {
    mp += amount;
    if (mp > maxMp) mp = maxMp;
    cout << getName() << " restored " << amount << " mp!\n";
}

void Character::takeDamage(int damage) {
    int actualDamage = damage - defense;
    if (actualDamage < 1) actualDamage = 1;
    hp -= actualDamage;
    if (hp < 0) hp = 0;
    cout << getName() << " took " << actualDamage << " damage!\n";
}

void Character::display() const {
    cout << "\n--- " << getName() << " ---\n";
    cout << "HP:      " << hp << "/" << maxHp << "\n";
    cout << "MP:      " << mp << "/" << maxMp << "\n";
    cout << "Attack:  " << attack << "\n";
    cout << "Defense: " << defense << "\n";
    cout << "Speed:   " << speed << "\n";
    cout << "Level:   " << level << "\n";
    cout << "Gold:    " << gold << "\n";
}