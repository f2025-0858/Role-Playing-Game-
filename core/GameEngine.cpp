#include "GameEngine.h"
#include <iostream>
#include <limits>
#include <cstdlib>
using namespace std;

GameEngine::GameEngine()
    : currentState(GameState::MAIN_MENU),
      isRunning(true),
      playerName("Hero"),
      player(nullptr),
      gameMap(nullptr),
      lastAnnouncedRoom("") {}

GameEngine::~GameEngine() {
    delete player;
    delete gameMap;
}

void GameEngine::start() {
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

            case GameState::COMBAT:
                handleCombat();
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

    cout << "  Narrator audio: " << (narrator.isAudioEnabled() ? "ON" : "OFF") << "\n";
    cout << "  The text narrator always appears. Audio uses Windows text-to-speech when available.\n\n";

    if (saveManager.saveFileExists()) {
        cout << "  1. Continue Last Game\n";
        cout << "  2. Start New Game\n";
        cout << "  3. Toggle Narrator Audio\n";
        cout << "  4. Quit\n";
        printSeparator();
        cout << "  Choice: ";

        int choice = getChoice(1, 4);

        if (choice == 1) {
            loadLastGame();
        } else if (choice == 2) {
            startNewGame();
        } else if (choice == 3) {
            narrator.toggleAudio();
            narrator.speak(narrator.isAudioEnabled() ? "Audio narration enabled." : "Audio narration disabled.");
            pauseScreen();
        } else {
            currentState = GameState::QUIT;
        }
    } else {
        cout << "  1. Start New Game\n";
        cout << "  2. Toggle Narrator Audio\n";
        cout << "  3. Quit\n";
        printSeparator();
        cout << "  Choice: ";

        int choice = getChoice(1, 3);

        if (choice == 1) {
            startNewGame();
        } else if (choice == 2) {
            narrator.toggleAudio();
            narrator.speak(narrator.isAudioEnabled() ? "Audio narration enabled." : "Audio narration disabled.");
            pauseScreen();
        } else {
            currentState = GameState::QUIT;
        }
    }
}

void GameEngine::showCharacterSelect() {
    clearScreen();
    printBanner();
    printSeparator();

    cout << "  Enter your hero's name: ";
    cin >> playerName;

    clearScreen();
    printBanner();
    narrator.speak("Choose your hero. Warrior, Mage, or Archer. Each path has a different fate.");
    printSeparator();

    cout << "  Choose your class:\n\n";
    cout << "  1. Warrior  - High HP and Defense. Best for beginners.\n";
    cout << "  2. Mage     - High magic damage, but low defense.\n";
    cout << "  3. Archer   - High speed and quick attacks.\n";
    printSeparator();
    cout << "  Choice: ";

    int choice = getChoice(1, 3);

    delete player;
    delete gameMap;
    player = nullptr;
    gameMap = nullptr;

    if (choice == 1) {
        player = new Warrior(playerName);
    } else if (choice == 2) {
        player = new Mage(playerName);
    } else {
        player = new Archer(playerName);
    }

    gameMap = new GameMap();
    lastAnnouncedRoom = "";

    clearScreen();
    printBanner();
    printSeparator();
    cout << "  Welcome, " << playerName << " the " << player->getClassName() << "!\n";
    cout << "  Your adventure in Eldoria begins...\n";
    printSeparator();

    narrator.speak("The kingdom of Eldoria has fallen under Malachar's curse. You are the last hope.");
    saveCurrentGame();
    pauseScreen();

    currentState = GameState::PLAYING;
}

void GameEngine::runGameLoop() {
    if (player == nullptr || gameMap == nullptr) {
        currentState = GameState::MAIN_MENU;
        return;
    }

    clearScreen();
    printBanner();

    Room* currentRoom = gameMap->getCurrentRoom();
    string currentRoomName = gameMap->getCurrentRoomName();

    if (currentRoomName != lastAnnouncedRoom) {
        narrator.announceLevel(currentRoomName);

        if (currentRoomName == "Cursed Swamp") {
            player->setHp(player->getHp() - 5);
            cout << "  Poisonous swamp air drains 5 HP.\n";
            if (!player->isAlive()) {
                currentState = GameState::GAME_OVER;
                return;
            }
        }

        lastAnnouncedRoom = currentRoomName;
    }

    currentRoom->display();

    printSeparator();
    showPlayerStats();
    printSeparator();

    vector<string> actions;
    if (currentRoom->getNorth() != nullptr) actions.push_back("Move North");
    if (currentRoom->getSouth() != nullptr) actions.push_back("Move South");
    if (currentRoom->getEast()  != nullptr) actions.push_back("Move East");
    if (currentRoom->getWest()  != nullptr) actions.push_back("Move West");
    if (!currentRoom->getEnemies().empty()) actions.push_back("Fight Enemy");
    if (!currentRoom->getItems().empty())   actions.push_back("Pick Up Item");
    actions.push_back("Show My Stats");
    actions.push_back("Save Game");
    actions.push_back("Quit to Main Menu");

    narrator.askForChoice(currentRoomName, actions);

    cout << "\n  What do you want to do?\n\n";
    for (size_t i = 0; i < actions.size(); i++) {
        cout << "  " << (i + 1) << ". " << actions[i] << "\n";
    }

    printSeparator();
    cout << "  Choice: ";

    int choice = getChoice(1, static_cast<int>(actions.size()));
    string action = actions[choice - 1];

    if (action == "Move North") {
        gameMap->moveNorth();
        saveCurrentGame();
    } else if (action == "Move South") {
        gameMap->moveSouth();
        saveCurrentGame();
    } else if (action == "Move East") {
        gameMap->moveEast();
        saveCurrentGame();
    } else if (action == "Move West") {
        gameMap->moveWest();
        saveCurrentGame();
    } else if (action == "Fight Enemy") {
        currentState = GameState::COMBAT;
    } else if (action == "Pick Up Item") {
        pickUpItem();
        saveCurrentGame();
    } else if (action == "Show My Stats") {
        clearScreen();
        printBanner();
        player->display();
        printSeparator();
        pauseScreen();
    } else if (action == "Save Game") {
        saveCurrentGame();
        cout << "  Game saved.\n";
        pauseScreen();
    } else if (action == "Quit to Main Menu") {
        saveCurrentGame();
        delete player;
        delete gameMap;
        player = nullptr;
        gameMap = nullptr;
        lastAnnouncedRoom = "";
        currentState = GameState::MAIN_MENU;
    }
}

void GameEngine::handleCombat() {
    clearScreen();
    printBanner();

    Room* currentRoom = gameMap->getCurrentRoom();
    vector<string> enemies = currentRoom->getEnemies();

    if (enemies.empty()) {
        narrator.speak("There is no enemy here. For now, the shadows are quiet.");
        pauseScreen();
        currentState = GameState::PLAYING;
        return;
    }

    string enemyName = enemies[0];
    Enemy* enemy = nullptr;

    if (enemyName == "Goblin") {
        enemy = new Enemy("Goblin", "A small green creature", 40, 0, 8, 2, 6, 30, 10);
    } else if (enemyName == "Wolf") {
        enemy = new Enemy("Wolf", "A wild and aggressive wolf", 50, 0, 10, 3, 9, 40, 15);
    } else if (enemyName == "Skeleton") {
        enemy = new Enemy("Skeleton", "An undead skeleton warrior", 60, 0, 12, 4, 5, 50, 20);
    } else if (enemyName == "Troll") {
        enemy = new Enemy("Troll", "A huge and powerful troll", 90, 0, 16, 8, 3, 70, 30);
    } else if (enemyName == "Swamp Monster") {
        enemy = new Enemy("Swamp Monster", "A disgusting swamp creature", 70, 0, 14, 6, 4, 60, 25);
    } else if (enemyName == "Dark Knight") {
        enemy = new Enemy("Dark Knight", "A powerful knight of darkness", 100, 0, 18, 10, 7, 90, 40);
    } else if (enemyName == "Malachar") {
        enemy = new Enemy("Malachar", "The dark lord of Eldoria", 200, 0, 25, 15, 8, 200, 100);
    } else {
        enemy = new Enemy(enemyName, "A dangerous enemy", 50, 0, 10, 5, 5, 40, 15);
    }

    narrator.speak("Combat begins. Choose attack or defend. Your decision may decide Eldoria's fate.");

    CombatSystem combat(player, enemy);
    bool playerWon = combat.startCombat();

    if (playerWon) {
        currentRoom->removeEnemy(enemyName);
        saveCurrentGame();

        if (enemyName == "Malachar") {
            currentState = GameState::WIN;
        } else {
            currentState = GameState::PLAYING;
        }
    } else {
        currentState = GameState::GAME_OVER;
    }

    delete enemy;
    pauseScreen();
}

void GameEngine::pickUpItem() {
    Room* currentRoom = gameMap->getCurrentRoom();
    vector<string> items = currentRoom->getItems();

    if (items.empty()) {
        cout << "  There are no items here.\n";
        pauseScreen();
        return;
    }

    cout << "\n  Items available:\n";
    for (size_t i = 0; i < items.size(); i++) {
        cout << "  " << (i + 1) << ". " << items[i] << "\n";
    }

    printSeparator();
    cout << "  Choose item: ";
    int choice = getChoice(1, static_cast<int>(items.size()));
    string itemName = items[choice - 1];

    applyItemEffect(itemName);
    currentRoom->removeItem(itemName);
    pauseScreen();
}

void GameEngine::applyItemEffect(const string& itemName) {
    if (itemName == "Health Potion") {
        player->heal(30);
        narrator.speak("The potion warms your blood. You are restored.");
    } else if (itemName == "Mana Potion") {
        player->restoreMp(30);
        narrator.speak("Mana returns like blue fire in your veins.");
    } else if (itemName == "Iron Sword") {
        player->addAttack(5);
        cout << "  Iron Sword equipped! Attack +5\n";
    } else if (itemName == "Leather Armor") {
        player->addDefense(4);
        cout << "  Leather Armor equipped! Defense +4\n";
    } else if (itemName == "Magic Staff") {
        player->addAttack(8);
        player->restoreMp(20);
        cout << "  Magic Staff equipped! Attack +8 and MP restored.\n";
    } else {
        cout << "  You picked up " << itemName << ".\n";
    }
}

void GameEngine::showPlayerStats() {
    cout << "  " << player->getName()
         << " the " << player->getClassName()
         << "  |  HP: " << player->getHp() << "/" << player->getMaxHp()
         << "  |  MP: " << player->getMp() << "/" << player->getMaxMp()
         << "  |  Level: " << player->getLevel()
         << "  |  Gold: " << player->getGold() << "\n";
}

void GameEngine::showGameOver() {
    clearScreen();
    printBanner();
    printSeparator();
    cout << "  GAME OVER\n";
    cout << "  Eldoria remains in darkness...\n";
    narrator.speak("You have fallen. Load your saved game and rise again.");
    printSeparator();
    pauseScreen();

    delete player;
    delete gameMap;
    player = nullptr;
    gameMap = nullptr;
    lastAnnouncedRoom = "";
    currentState = GameState::MAIN_MENU;
}

void GameEngine::showWinScreen() {
    clearScreen();
    printBanner();
    printSeparator();
    cout << "  YOU DEFEATED MALACHAR!\n";
    cout << "  The curse over Eldoria is broken.\n";
    cout << "  Monsters disappear. The kingdom is saved.\n";
    narrator.speak("Malachar is defeated. Eldoria remembers your name.");
    printSeparator();
    saveManager.deleteSave();
    pauseScreen();

    delete player;
    delete gameMap;
    player = nullptr;
    gameMap = nullptr;
    lastAnnouncedRoom = "";
    currentState = GameState::MAIN_MENU;
}

void GameEngine::startNewGame() {
    saveManager.deleteSave();
    currentState = GameState::CHARACTER_SELECT;
}

void GameEngine::saveCurrentGame() {
    if (player == nullptr || gameMap == nullptr) {
        return;
    }

    SaveData data = makeSaveData();
    saveManager.saveGame(data);
}

void GameEngine::loadLastGame() {
    SaveData data;

    if (!saveManager.loadGame(data)) {
        cout << "  No saved game found.\n";
        pauseScreen();
        currentState = GameState::MAIN_MENU;
        return;
    }

    delete player;
    delete gameMap;

    playerName = data.playerName;
    player = createPlayerByClass(data.className, data.playerName);
    player->setFullStats(data.hp, data.maxHp, data.mp, data.maxMp,
                         data.attack, data.defense, data.speed,
                         data.level, data.experience, data.gold);

    gameMap = new GameMap();
    gameMap->loadWorldState(data.roomNames, data.roomItemLines, data.roomEnemyLines);
    gameMap->setCurrentRoomByName(data.currentRoomName);
    lastAnnouncedRoom = "";

    narrator.speak("Saved game loaded. Your journey continues.");
    currentState = GameState::PLAYING;
}

Character* GameEngine::createPlayerByClass(const string& className, const string& name) {
    if (className == "Warrior") {
        return new Warrior(name);
    } else if (className == "Mage") {
        return new Mage(name);
    } else {
        return new Archer(name);
    }
}

SaveData GameEngine::makeSaveData() const {
    SaveData data;
    data.playerName = player->getName();
    data.className = player->getClassName();
    data.currentRoomName = gameMap->getCurrentRoomName();
    data.hp = player->getHp();
    data.maxHp = player->getMaxHp();
    data.mp = player->getMp();
    data.maxMp = player->getMaxMp();
    data.attack = player->getAttack();
    data.defense = player->getDefense();
    data.speed = player->getSpeed();
    data.level = player->getLevel();
    data.experience = player->getExperience();
    data.gold = player->getGold();
    gameMap->getWorldState(data.roomNames, data.roomItemLines, data.roomEnemyLines);
    return data;
}

void GameEngine::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    if (getenv("TERM") != nullptr) {
        system("clear");
    }
#endif
}

void GameEngine::printBanner() {
    cout << "\n";
    cout << "  =======================================\n";
    cout << "        ELDORIA: TEXT-BASED RPG ENGINE   \n";
    cout << "  =======================================\n\n";
}

void GameEngine::printSeparator() {
    cout << "  ---------------------------------------\n";
}

void GameEngine::pauseScreen() {
    cout << "  Press Enter to continue...";
    cin.get();
}

int GameEngine::getChoice(int minChoice, int maxChoice) {
    int choice;

    while (true) {
        cin >> choice;

        if (cin.eof()) {
            return maxChoice;
        }

        if (!cin.fail() && choice >= minChoice && choice <= maxChoice) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid choice. Enter a number from " << minChoice << " to " << maxChoice << ": ";
    }
}
