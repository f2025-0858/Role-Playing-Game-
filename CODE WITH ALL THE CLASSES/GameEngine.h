#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <string>
#include <vector>
#include "../characters/Warrior.h"
#include "../characters/Mage.h"
#include "../characters/Archer.h"
#include "../characters/Enemy.h"
#include "../combat/CombatSystem.h"
#include "../world/GameMap.h"
#include "../save/SaveManager.h"
#include "../voice/VoiceNarrator.h"
using namespace std;

enum class GameState {
    MAIN_MENU,
    CHARACTER_SELECT,
    PLAYING,
    COMBAT,
    GAME_OVER,
    WIN,
    QUIT
};

class GameEngine {
private:
    GameState currentState;
    bool isRunning;
    string playerName;
    Character* player;
    GameMap* gameMap;
    SaveManager saveManager;
    VoiceNarrator narrator;
    string lastAnnouncedRoom;

    void showMainMenu();
    void showCharacterSelect();
    void runGameLoop();
    void showGameOver();
    void showWinScreen();

    void clearScreen();
    void printBanner();
    void printSeparator();
    void pauseScreen();
    int getChoice(int minChoice, int maxChoice);

    void handleCombat();
    void pickUpItem();
    void applyItemEffect(const string& itemName);
    void showPlayerStats();

    void startNewGame();
    void saveCurrentGame();
    void loadLastGame();
    Character* createPlayerByClass(const string& className, const string& name);
    SaveData makeSaveData() const;

public:
    GameEngine();
    ~GameEngine();

    void start();
};

#endif
