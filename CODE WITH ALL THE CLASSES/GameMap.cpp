#include "GameMap.h"
#include <iostream>
using namespace std;


static string joinWords(const vector<string>& words) {
    string result;
    for (size_t i = 0; i < words.size(); i++) {
        result += words[i];
        if (i + 1 < words.size()) {
            result += "|";
        }
    }
    return result;
}

static vector<string> splitWords(const string& line) {
    vector<string> result;
    string current;

    for (char c : line) {
        if (c == '|') {
            if (!current.empty()) {
                result.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }

    if (!current.empty()) {
        result.push_back(current);
    }

    return result;
}

GameMap::GameMap() : currentRoom(nullptr) {
    buildMap();
}

GameMap::~GameMap() {
    for (Room* r : rooms) delete r;
}

void GameMap::buildMap() {
    Room* village = new Room("Ashvale Village",   "A small safe village. The last safe place in Eldoria.");
    Room* forest  = new Room("Dark Forest",       "A dark and scary forest full of goblins and wolves.");
    Room* mine    = new Room("Abandoned Mine",    "A dark underground cave full of skeletons and trolls.");
    Room* swamp   = new Room("Cursed Swamp",      "A poisonous swamp. Moving through it drains your health.");
    Room* castle  = new Room("Malachar's Castle", "The darkest place in Eldoria. Home of the dark lord.");

    village->addItem("Health Potion");
    village->addItem("Iron Sword");

    forest->addEnemy("Goblin");
    forest->addEnemy("Wolf");
    forest->addItem("Leather Armor");

    mine->addEnemy("Skeleton");
    mine->addEnemy("Troll");
    mine->addItem("Magic Staff");

    swamp->addEnemy("Swamp Monster");
    swamp->addItem("Mana Potion");

    castle->addEnemy("Dark Knight");
    castle->addEnemy("Malachar");

    village->setNorth(forest);
    forest->setSouth(village);
    forest->setNorth(mine);
    mine->setSouth(forest);
    mine->setEast(swamp);
    swamp->setWest(mine);
    swamp->setNorth(castle);
    castle->setSouth(swamp);

    rooms.push_back(village);
    rooms.push_back(forest);
    rooms.push_back(mine);
    rooms.push_back(swamp);
    rooms.push_back(castle);

    currentRoom = village;
    currentRoom->setVisited(true);
}

Room* GameMap::getCurrentRoom() const {
    return currentRoom;
}

string GameMap::getCurrentRoomName() const {
    if (currentRoom == nullptr) {
        return "";
    }
    return currentRoom->getName();
}

bool GameMap::setCurrentRoomByName(const string& roomName) {
    for (Room* room : rooms) {
        if (room->getName() == roomName) {
            currentRoom = room;
            currentRoom->setVisited(true);
            return true;
        }
    }
    return false;
}

bool GameMap::moveNorth() {
    if (currentRoom->getNorth() != nullptr) {
        currentRoom = currentRoom->getNorth();
        currentRoom->setVisited(true);
        return true;
    }
    cout << "  No exit to the North.\n";
    return false;
}

bool GameMap::moveSouth() {
    if (currentRoom->getSouth() != nullptr) {
        currentRoom = currentRoom->getSouth();
        currentRoom->setVisited(true);
        return true;
    }
    cout << "  No exit to the South.\n";
    return false;
}

bool GameMap::moveEast() {
    if (currentRoom->getEast() != nullptr) {
        currentRoom = currentRoom->getEast();
        currentRoom->setVisited(true);
        return true;
    }
    cout << "  No exit to the East.\n";
    return false;
}

bool GameMap::moveWest() {
    if (currentRoom->getWest() != nullptr) {
        currentRoom = currentRoom->getWest();
        currentRoom->setVisited(true);
        return true;
    }
    cout << "  No exit to the West.\n";
    return false;
}

void GameMap::showCurrentRoom() const {
    currentRoom->display();
}

void GameMap::getWorldState(vector<string>& roomNames,
                            vector<string>& roomItemLines,
                            vector<string>& roomEnemyLines) const {
    roomNames.clear();
    roomItemLines.clear();
    roomEnemyLines.clear();

    for (Room* room : rooms) {
        roomNames.push_back(room->getName());
        roomItemLines.push_back(joinWords(room->getItems()));
        roomEnemyLines.push_back(joinWords(room->getEnemies()));
    }
}

void GameMap::loadWorldState(const vector<string>& roomNames,
                             const vector<string>& roomItemLines,
                             const vector<string>& roomEnemyLines) {
    for (size_t i = 0; i < roomNames.size(); i++) {
        for (Room* room : rooms) {
            if (room->getName() == roomNames[i]) {
                if (i < roomItemLines.size()) {
                    room->setItems(splitWords(roomItemLines[i]));
                }
                if (i < roomEnemyLines.size()) {
                    room->setEnemies(splitWords(roomEnemyLines[i]));
                }
            }
        }
    }
}
