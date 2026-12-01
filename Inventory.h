#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"

class Inventory {
public:
    Inventory();
    ~Inventory();

    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    void add(const Item& item);
    bool remove(char id);
    bool has(char id) const;

    int size() const;
    const Item& at(int index) const;

private:
    int indexOf(char id) const;
    void grow();

    Item* items;
    int capacity;
    int count;
};

#endif
