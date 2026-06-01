#include "Entity.h"
#include <iostream>
using namespace std;

int Entity::nextId = 1;

Entity::Entity(const string& name, const string& description)
    : id(nextId++), name(name), description(description) {}

Entity::~Entity() {}

int    Entity::getId()          const { return id; }
string Entity::getName()        const { return name; }
string Entity::getDescription() const { return description; }

void Entity::setName(const string& n)        { name = n; }
void Entity::setDescription(const string& d) { description = d; }