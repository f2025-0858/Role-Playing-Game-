#ifndef GAMEMAP_H
#define GAMEMAP_H

#include "Room.h"
#include <vector>
#include <string>
using namespace std;

class GameMap {
private:
    vector<Room*> rooms;
    Room* currentRoom;

    void buildMap();

public:
    GameMap();
    ~GameMap();

    Room* getCurrentRoom() const;
    string getCurrentRoomName() const;
    bool setCurrentRoomByName(const string& roomName);
    void getWorldState(vector<string>& roomNames,
                       vector<string>& roomItemLines,
                       vector<string>& roomEnemyLines) const;
    void loadWorldState(const vector<string>& roomNames,
                        const vector<string>& roomItemLines,
                        const vector<string>& roomEnemyLines);

    bool moveNorth();
    bool moveSouth();
    bool moveEast();
    bool moveWest();

    void showCurrentRoom() const;
};

#endif