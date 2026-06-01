#ifndef COMBATSYSTEM_H
#define COMBATSYSTEM_H

#include "../characters/Character.h"
#include "../characters/Enemy.h"

class CombatSystem {
private:
    Character* player;
    Enemy*     enemy;

    void playerTurn();
    void enemyTurn();
    void showStatus();

public:
    CombatSystem(Character* player, Enemy* enemy);
    bool startCombat();
};

#endif