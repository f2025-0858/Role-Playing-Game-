#ifndef ROOM_H
#define ROOM_H

#include "../core/Entity.h"
#include <vector>
using namespace std;

class Room : public Entity {
private:
    vector<string> items;
    vector<string> enemies;
    Room* north;
    Room* south;
    Room* east;
    Room* west;
    bool visited;

public:
    Room(const string& name, const string& description);
    ~Room();

    void addItem(const string& item);
    void addEnemy(const string& enemy);

    void setNorth(Room* room);
    void setSouth(Room* room);
    void setEast(Room* room);
    void setWest(Room* room);

    Room* getNorth() const;
    Room* getSouth() const;
    Room* getEast()  const;
    Room* getWest()  const;

    bool isVisited()        const;
    void setVisited(bool v);

    vector<string> getItems()   const;
    vector<string> getEnemies() const;
    void setItems(const vector<string>& newItems);
    void setEnemies(const vector<string>& newEnemies);

    void removeItem(const string& item);
    void removeEnemy(const string& enemy);

    void display() const override;
};

#endif