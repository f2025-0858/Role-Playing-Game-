#ifndef COMBAT_H
#define COMBAT_H
#include <iostream>
#include "../characters/characters.h"
using namespace std;
//  COMBAT SYSTEM
class CombatSystem {
public:
    void startCombat(Character* player, Enemy* enemy) {
        cout << "\n========================================\n";
        cout << "  COMBAT: " << player->getName()
             << " vs " << enemy->getName() << "\n";
        cout << "========================================\n";
        int turn = 1;
        while (player->isAlive() && enemy->isAlive()) {
            cout << "\n--- Turn " << turn++ << " ---\n";
            // Player turn
            cout << "\nYour turn:\n"
                 << "  1. Attack\n"
                 << "  2. Defend\n"
                 << "  3. Special Ability\n"
                 << "  4. Flee\n"
                 << "Choice: ";

            int choice;
            cin >> choice;

            if      (choice == 1) player->attack(enemy);
            else if (choice == 2) player->defend();
            else if (choice == 3) player->specialAbility(enemy);
            else if (choice == 4) {
                cout << player->getName() << " flees!\n";
                return;
            } else {
                cout << "Invalid! You lose your turn.\n";
            }

            if (!enemy->isAlive()) break;

            // Enemy turn
            cout << "\n" << enemy->getName() << "'s turn!\n";
            enemy->attack(player);
        }
        cout << "\n========================================\n";
        if (player->isAlive())
            cout << "  " << player->getName() << " WINS!\n";
        else
            cout << "  " << player->getName() << " was defeated...\n";
        cout << "========================================\n";
    }
};
#endif // COMBAT_H