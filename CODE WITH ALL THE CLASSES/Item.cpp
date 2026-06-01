#include "Item.h"
#include <iostream>
using namespace std;

Item::Item(const string& name, const string& description,
           ItemType type, int value, int price)
    : Entity(name, description),
      type(type), value(value), price(price) {}

Item::~Item() {}

ItemType Item::getType()  const { return type; }
int      Item::getValue() const { return value; }
int      Item::getPrice() const { return price; }

void Item::display() const {
    cout << "\n--- " << getName() << " ---\n";
    cout << getDescription() << "\n";
    cout << "Value: " << value << "\n";
    cout << "Price: " << price << " gold\n";
}