#include "Room.h"
#include <iostream>
#include <algorithm>
using namespace std;

Room::Room(const string& name, const string& description)
    : Entity(name, description),
      north(nullptr), south(nullptr),
      east(nullptr), west(nullptr),
      visited(false) {}

Room::~Room() {}

void Room::addItem(const string& item)   { items.push_back(item); }
void Room::addEnemy(const string& enemy) { enemies.push_back(enemy); }

void Room::setNorth(Room* room) { north = room; }
void Room::setSouth(Room* room) { south = room; }
void Room::setEast(Room* room)  { east  = room; }
void Room::setWest(Room* room)  { west  = room; }

Room* Room::getNorth() const { return north; }
Room* Room::getSouth() const { return south; }
Room* Room::getEast()  const { return east;  }
Room* Room::getWest()  const { return west;  }

bool Room::isVisited()        const { return visited; }
void Room::setVisited(bool v)       { visited = v; }

vector<string> Room::getItems()   const { return items; }
vector<string> Room::getEnemies() const { return enemies; }

void Room::setItems(const vector<string>& newItems) { items = newItems; }
void Room::setEnemies(const vector<string>& newEnemies) { enemies = newEnemies; }

void Room::removeItem(const string& item) {
    items.erase(remove(items.begin(), items.end(), item), items.end());
}

void Room::removeEnemy(const string& enemy) {
    enemies.erase(remove(enemies.begin(), enemies.end(), enemy), enemies.end());
}

void Room::display() const {
    cout << "\n=== " << getName() << " ===\n";
    cout << getDescription() << "\n\n";

    if (!items.empty()) {
        cout << "  Items here:  ";
        for (const string& i : items) cout << "[" << i << "] ";
        cout << "\n";
    }

    if (!enemies.empty()) {
        cout << "  Enemies here: ";
        for (const string& e : enemies) cout << "[" << e << "] ";
        cout << "\n";
    } else {
        cout << "  No enemies here.\n";
    }

    cout << "\n  Exits: ";
    if (north) cout << "[North] ";
    if (south) cout << "[South] ";
    if (east)  cout << "[East]  ";
    if (west)  cout << "[West]  ";
    cout << "\n";
}