#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <string>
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
    bool      isRunning;
    string    playerName;

    void showMainMenu();
    void showCharacterSelect();
    void runGameLoop();
    void showGameOver();
    void showWinScreen();
    void clearScreen();
    void printBanner();
    void printSeparator();

public:
    GameEngine();
    ~GameEngine();
    void start();
};

#endif