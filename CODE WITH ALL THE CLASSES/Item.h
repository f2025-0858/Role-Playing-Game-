#ifndef ITEM_H
#define ITEM_H

#include "../core/Entity.h"

enum class ItemType {
    WEAPON,
    ARMOR,
    POTION
};

class Item : public Entity {
protected:
    ItemType type;
    int value;
    int price;

public:
    Item(const string& name, const string& description,
         ItemType type, int value, int price);

    virtual ~Item();

    ItemType getType()  const;
    int      getValue() const;
    int      getPrice() const;

    void display() const override;

    virtual void use() = 0;
};

#endif