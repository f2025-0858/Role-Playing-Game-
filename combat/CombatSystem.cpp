#include "CombatSystem.h"
#include <iostream>
#include <limits>
using namespace std;

CombatSystem::CombatSystem(Character* player, Enemy* enemy)
    : player(player), enemy(enemy) {}

void CombatSystem::showStatus() {
    cout << "\n================================\n";
    cout << player->getName() << " HP: " << player->getHp() << "/" << player->getMaxHp() << "\n";
    cout << enemy->getName()  << " HP: " << enemy->getHp()  << "/" << enemy->getMaxHp()  << "\n";
    cout << "================================\n";
}

void CombatSystem::playerTurn() {
    cout << "\nYour turn!\n";
    cout << "1. Attack\n";
    cout << "2. Defend\n";
    cout << "Choice: ";

    int choice;
    while (true) {
        cin >> choice;

        if (cin.eof()) {
            choice = 1;
            break;
        }

        if (!cin.fail() && choice >= 1 && choice <= 2) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 1) {
        int damage = player->performAttack();
        enemy->takeDamage(damage);
    } else {
        player->performDefend();
    }
}

void CombatSystem::enemyTurn() {
    cout << "\n" << enemy->getName() << "'s turn!\n";
    int damage = enemy->performAttack();
    player->takeDamage(damage);
}

bool CombatSystem::startCombat() {
    cout << "\n*** COMBAT START ***\n";
    cout << "You are fighting: " << enemy->getName() << "\n";

    while (player->isAlive() && enemy->isAlive()) {
        showStatus();
        if (player->getSpeed() >= enemy->getSpeed()) {
            playerTurn();
            if (enemy->isAlive()) enemyTurn();
        } else {
            enemyTurn();
            if (player->isAlive()) playerTurn();
        }
    }

    if (player->isAlive()) {
        cout << "\n*** YOU WIN! ***\n";
        cout << "You defeated " << enemy->getName() << "!\n";
        player->gainExperience(enemy->getExpReward());
        player->setGold(player->getGold() + enemy->getGoldReward());
        cout << "Gold earned: " << enemy->getGoldReward() << "\n";
        return true;
    } else {
        cout << "\n*** YOU DIED ***\n";
        return false;
    }
}
