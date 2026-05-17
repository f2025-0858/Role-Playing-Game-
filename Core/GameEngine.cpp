#include "GameEngine.h"
#include <iostream>
#include <limits>
using namespace std;

GameEngine::GameEngine()
    : currentState(GameState::MAIN_MENU), isRunning(true), playerName("Hero") {}

GameEngine::~GameEngine() {}

void GameEngine::start() {
    printBanner();
    while (isRunning) {
        switch (currentState) {
            case GameState::MAIN_MENU:   
                showMainMenu();    
                   break;
            case GameState::CHARACTER_SELECT:
             showCharacterSelect();
                break;
            case GameState::PLAYING:      
               runGameLoop();       
                break;
            case GameState::GAME_OVER:  
                 showGameOver();    
                    break;
            case GameState::WIN:     
                    showWinScreen();   
                       break;
            case GameState::QUIT:    
                    isRunning = false; 
                       break;
        }
    }
    cout << "\nThanks for playing! Goodbye.\n";
}

void GameEngine::showMainMenu() {
    clearScreen();
    printBanner();
    cout << "  1. New Game\n";
    cout << "  2. Quit\n";
    printSeparator();
    cout << "  Choice: ";
    int choice;
    cin >> choice;
    if (choice == 1)
     currentState = GameState::CHARACTER_SELECT;
    else            
     currentState = GameState::QUIT;
}

void GameEngine::showCharacterSelect() {
    clearScreen();
    printSeparator();
    cout << "  Enter your hero's name: ";
    cin >> playerName;
    cout << "\n  Welcome, " << playerName << "!\n";
    cout << "  (Character classes coming soon-----)\n";
    printSeparator();
    cout << "  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    currentState = GameState::PLAYING;
}

void GameEngine::runGameLoop() {
    clearScreen();
    printSeparator();
    cout << "  Hero: " << playerName << "\n";
    cout << "  (World/rooms coming soon------)\n";
    cout << "  (Items coming soon--------)\n\n";
    cout << "  1. Continue exploring\n";
    cout << "  2. Return to Main Menu\n";
    printSeparator();
    cout << "  Choice: ";
    int choice;
    cin >> choice;
    if (choice == 2) currentState = GameState::MAIN_MENU;
}

void GameEngine::showGameOver() {
    clearScreen();
    printSeparator();
    cout << "  GAME OVER\n";
    printSeparator();
    cout << "  Press Enter...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    currentState = GameState::MAIN_MENU;
}

void GameEngine::showWinScreen() {
    clearScreen();
    printSeparator();
    cout << "  YOU WIN!\n";
    printSeparator();
    cout << "  Press Enter...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    currentState = GameState::MAIN_MENU;
}

void GameEngine::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void GameEngine::printBanner() {
    cout << "\n";
    cout << "  ================================\n";
    cout << "       TEXT-BASED RPG ENGINE      \n";
    cout << "  ================================\n\n";
}

void GameEngine::printSeparator() {
    cout << "  --------------------------------\n";
}