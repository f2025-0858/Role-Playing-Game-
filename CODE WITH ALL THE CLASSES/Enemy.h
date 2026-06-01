#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"

class Enemy : public Character {
private:
    int expReward;
    int goldReward;

public:
    Enemy(const string& name, const string& description,
          int hp, int mp, int attack, int defense, int speed,
          int expReward, int goldReward);

    int performAttack() override;
    void performDefend() override;
    string getClassName() override;

    int getExpReward()  const;
    int getGoldReward() const;
};

#endif