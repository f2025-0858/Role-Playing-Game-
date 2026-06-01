#ifndef ENTITY_H
#define ENTITY_H

#include <string>
using namespace std;

class Entity {
private:
    int  id;
    string name;
    string description;
    static int nextId;

public:
    Entity(const string& name, const string& description);
    virtual ~Entity();

    int    getId()          const;
    string getName()        const;
    string getDescription() const;

    void setName(const string& name);
    void setDescription(const string& description);

    virtual void display() const = 0;
};

#endif