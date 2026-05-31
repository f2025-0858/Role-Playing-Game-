#ifndef CHARACTERS_H
#define CHARACTERS_H
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;
//  1. ENTITY  (Root base class)
class Entity {
protected:
    string name;
    int    id;
    string description;

public:
    Entity(string n, int i, string d)
        : name(n), id(i), description(d) {}

    string getName()        const { return name; }
    int    getId()          const { return id; }
    string getDescription() const { return description; }

    virtual ~Entity() {}
};
//  2. CHARACTER  (Abstract base — inherits Entity)
class Character : public Entity {
protected:
    int hp, maxHp, mp, level, attackPower, defense;

public:
    Character(string name, int id, string desc,
              int hp, int mp, int lvl, int atk, int def)
        : Entity(name, id, desc),
          hp(hp), maxHp(hp), mp(mp),
          level(lvl), attackPower(atk), defense(def) {}

    int  getHp()   const { return hp; }
    int  getMp()   const { return mp; }
    bool isAlive() const { return hp > 0; }

    void takeDamage(int dmg) {
        int actual = dmg - defense;
        if (actual < 1) actual = 1;
        hp -= actual;
        if (hp < 0) hp = 0;
        cout << name << " takes " << actual << " damage! (HP: "
             << hp << "/" << maxHp << ")\n";
    }

    void heal(int amount) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
        cout << name << " heals " << amount
             << " HP! (HP: " << hp << "/" << maxHp << ")\n";
    }

    void showStats() const {
        cout << "\n--- " << name << " ---\n"
             << "  Level : " << level       << "\n"
             << "  HP    : " << hp << "/" << maxHp << "\n"
             << "  MP    : " << mp          << "\n"
             << "  ATK   : " << attackPower << "\n"
             << "  DEF   : " << defense     << "\n";
    }

    virtual void attack(Character* target)         = 0;
    virtual void defend()                          = 0;
    virtual void specialAbility(Character* target) = 0;

    virtual ~Character() {}
};
//  3. WARRIOR
class Warrior : public Character {
public:
    Warrior(string name = "Warrior")
        : Character(name, 1, "A strong fighter with heavy armor",
                    120, 30, 1, 20, 10) {}

    void attack(Character* target) override {
        cout << name << " swings sword at " << target->getName() << "!\n";
        target->takeDamage(attackPower);
    }

    void defend() override {
        defense += 5;
        cout << name << " raises shield! Defense: " << defense << "\n";
    }

    void specialAbility(Character* target) override {
        if (mp < 10) { cout << name << " not enough MP!\n"; return; }
        mp -= 10;
        cout << name << " uses SHIELD BASH on " << target->getName() << "!\n";
        target->takeDamage(attackPower + 10);
        cout << target->getName() << " is stunned!\n";
    }
};
//  4. MAGE
class Mage : public Character {
public:
    Mage(string name = "Mage")
        : Character(name, 2, "A powerful spellcaster",
                    80, 100, 1, 30, 3) {}

    void attack(Character* target) override {
        cout << name << " casts a spell at " << target->getName() << "!\n";
        target->takeDamage(attackPower);
    }

    void defend() override {
        defense += 3;
        cout << name << " conjures a magic shield! Defense: " << defense << "\n";
    }

    void specialAbility(Character* target) override {
        if (mp < 20) { cout << name << " not enough MP!\n"; return; }
        mp -= 20;
        cout << name << " launches FIREBALL at " << target->getName() << "!\n";
        target->takeDamage(attackPower + 25);
    }
};
//  5. ARCHER
class Archer : public Character {
public:
    Archer(string name = "Archer")
        : Character(name, 3, "A swift and precise ranged fighter",
                    90, 50, 1, 18, 5) {}

    void attack(Character* target) override {
        int dmg = attackPower;
        if (rand() % 100 < 20) {
            dmg *= 2;
            cout << name << " fires a CRITICAL ARROW at " << target->getName() << "!\n";
        } else {
            cout << name << " fires an arrow at " << target->getName() << "!\n";
        }
        target->takeDamage(dmg);
    }

    void defend() override {
        defense += 4;
        cout << name << " sidesteps! Defense: " << defense << "\n";
    }

    void specialAbility(Character* target) override {
        if (mp < 15) { cout << name << " not enough MP!\n"; return; }
        mp -= 15;
        cout << name << " uses VOLLEY — 3 rapid arrows!\n";
        for (int i = 1; i <= 3; i++) {
            cout << "  Arrow " << i << ": ";
            target->takeDamage(attackPower / 2);
        }
    }
};
//  6. ENEMY  (Abstract base)
class Enemy : public Character {
public:
    Enemy(string name, int id, string desc,
          int hp, int mp, int lvl, int atk, int def)
        : Character(name, id, desc, hp, mp, lvl, atk, def) {}

    void defend() override {
        defense += 2;
        cout << name << " braces for impact!\n";
    }

    void specialAbility(Character* target) override {
        cout << name << " does a WILD ATTACK!\n";
        target->takeDamage(attackPower + 5);
    }

    virtual void attack(Character* target) = 0;
    virtual ~Enemy() {}
};
//  7. GOBLIN
class Goblin : public Enemy {
public:
    Goblin()
        : Enemy("Goblin", 10, "A small sneaky creature",
                40, 0, 1, 8, 2) {}

    void attack(Character* target) override {
        cout << "Goblin scratches " << target->getName() << "!\n";
        target->takeDamage(attackPower);
    }
};
//  8. ORC
class Orc : public Enemy {
public:
    Orc()
        : Enemy("Orc", 11, "A brutal tough fighter",
                80, 10, 2, 15, 5) {}

    void attack(Character* target) override {
        cout << "Orc smashes " << target->getName() << " with a club!\n";
        target->takeDamage(attackPower);
    }
};
//  9. DRAGON  (Boss)
class Dragon : public Enemy {
public:
    Dragon()
        : Enemy("Dragon", 12, "An ancient fire-breathing beast",
                200, 50, 5, 35, 15) {}

    void attack(Character* target) override {
        if (rand() % 2 == 0) {
            cout << "Dragon breathes FIRE on " << target->getName() << "!\n";
            target->takeDamage(attackPower + 15);
        } else {
            cout << "Dragon CLAWS " << target->getName() << "!\n";
            target->takeDamage(attackPower);
        }
    }
};

#endif // CHARACTERS_H