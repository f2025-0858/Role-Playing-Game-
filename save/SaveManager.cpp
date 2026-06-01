#include "SaveManager.h"
#include <fstream>
#include <cstdio>
using namespace std;

SaveManager::SaveManager() : saveFileName("savegame.txt") {}

SaveManager::SaveManager(const string& fileName) : saveFileName(fileName) {}

bool SaveManager::saveGame(const SaveData& data) {
    ofstream file(saveFileName);

    if (!file.is_open()) {
        return false;
    }

    file << data.playerName      << "\n";
    file << data.className       << "\n";
    file << data.currentRoomName << "\n";
    file << data.hp              << "\n";
    file << data.maxHp           << "\n";
    file << data.mp              << "\n";
    file << data.maxMp           << "\n";
    file << data.attack          << "\n";
    file << data.defense         << "\n";
    file << data.speed           << "\n";
    file << data.level           << "\n";
    file << data.experience      << "\n";
    file << data.gold            << "\n";

    file << data.roomNames.size() << "\n";
    for (size_t i = 0; i < data.roomNames.size(); i++) {
        file << data.roomNames[i] << "\n";
        file << data.roomItemLines[i] << "\n";
        file << data.roomEnemyLines[i] << "\n";
    }

    file.close();
    return true;
}

bool SaveManager::loadGame(SaveData& data) {
    ifstream file(saveFileName);

    if (!file.is_open()) {
        return false;
    }

    getline(file, data.playerName);
    getline(file, data.className);
    getline(file, data.currentRoomName);

    file >> data.hp;
    file >> data.maxHp;
    file >> data.mp;
    file >> data.maxMp;
    file >> data.attack;
    file >> data.defense;
    file >> data.speed;
    file >> data.level;
    file >> data.experience;
    file >> data.gold;

    size_t roomCount;
    file >> roomCount;
    file.ignore();

    data.roomNames.clear();
    data.roomItemLines.clear();
    data.roomEnemyLines.clear();

    for (size_t i = 0; i < roomCount; i++) {
        string roomName;
        string itemLine;
        string enemyLine;

        getline(file, roomName);
        getline(file, itemLine);
        getline(file, enemyLine);

        data.roomNames.push_back(roomName);
        data.roomItemLines.push_back(itemLine);
        data.roomEnemyLines.push_back(enemyLine);
    }

    file.close();
    return true;
}

bool SaveManager::saveFileExists() const {
    ifstream file(saveFileName);
    return file.good();
}

void SaveManager::deleteSave() {
    remove(saveFileName.c_str());
}
