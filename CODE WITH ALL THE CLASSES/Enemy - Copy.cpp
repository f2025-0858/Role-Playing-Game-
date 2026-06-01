#include "Enemy.h"
#include <iostream>
using namespace std;

Enemy::Enemy(const string& name, const string& description,
             int hp, int mp, int attack, int defense, int speed,
             int expReward, int goldReward)
    : Character(name, description, hp, mp, attack, defense, speed),
      expReward(expReward), goldReward(goldReward) {}

int Enemy::performAttack() {
    cout << getName() << " attacks! Damage: " << attack << "\n";
    return attack;
}

void Enemy::performDefend() {
    cout << getName() << " tries to defend!\n";
}

string Enemy::getClassName() { return "Enemy"; }

int Enemy::getExpReward()  const { return expReward; }
int Enemy::getGoldReward() const { return goldReward; }