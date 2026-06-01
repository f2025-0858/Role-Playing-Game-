#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include "../core/Entity.h"
using namespace std;

class Character : public Entity {

protected:
    int hp;
    int maxHp;
    int mp;
    int maxMp;
    int attack;
    int defense;
    int speed;
    int level;
    int experience;
    int gold;

public:
    Character(const string& name, const string& description,
              int hp, int mp, int attack, int defense, int speed);

    virtual ~Character();

    int getHp()         const;
    int getMaxHp()      const;
    int getMp()         const;
    int getMaxMp()      const;
    int getAttack()     const;
    int getDefense()    const;
    int getSpeed()      const;
    int getLevel()      const;
    int getExperience() const;
    int getGold()       const;

    void setHp(int hp);
    void setMp(int mp);
    void setGold(int gold);
    void setFullStats(int hp, int maxHp, int mp, int maxMp,
                      int attack, int defense, int speed,
                      int level, int experience, int gold);
    void addAttack(int amount);
    void addDefense(int amount);

    bool isAlive() const;
    void gainExperience(int exp);
    void levelUp();
    void heal(int amount);
    void restoreMp(int amount);
    void takeDamage(int damage);
    void display() const override;

    virtual int performAttack()   = 0;
    virtual void performDefend()  = 0;
    virtual string getClassName() = 0;
};

#endif