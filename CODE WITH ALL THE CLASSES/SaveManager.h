#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H

#include <string>
#include <vector>
using namespace std;

struct SaveData {
    string playerName;
    string className;
    string currentRoomName;

    int hp;
    int maxHp;
    int mp;
    int maxMp;
    int attack;
    int defense;
    int speed;
    int level;
    int experience;
    int gold;

    vector<string> roomNames;
    vector<string> roomItemLines;
    vector<string> roomEnemyLines;
};

class SaveManager {
private:
    string saveFileName;

public:
    SaveManager();
    SaveManager(const string& fileName);

    bool saveGame(const SaveData& data);
    bool loadGame(SaveData& data);
    bool saveFileExists() const;
    void deleteSave();
};

#endif
