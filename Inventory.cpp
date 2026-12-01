#include "Inventory.h"

namespace {

const int STARTING_CAPACITY = 2;

}

Inventory::Inventory() : items(nullptr), capacity(STARTING_CAPACITY), count(0) {
    items = new Item[capacity];
}

Inventory::~Inventory() {
    delete[] items;
}

void Inventory::add(const Item& item) {
    if (count == capacity) {
        grow();
    }
    items[count] = item;
    ++count;
}

bool Inventory::remove(char id) {
    int index = indexOf(id);
    if (index == -1) {
        return false;
    }

    for (int i = index; i < count - 1; ++i) {
        items[i] = items[i + 1];
    }
    --count;
    return true;
}

bool Inventory::has(char id) const {
    return indexOf(id) != -1;
}

int Inventory::size() const {
    return count;
}

const Item& Inventory::at(int index) const {
    return items[index];
}

int Inventory::indexOf(char id) const {
    for (int i = 0; i < count; ++i) {
        if (items[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

void Inventory::grow() {
    int biggerCapacity = capacity * 2;
    Item* biggerItems = new Item[biggerCapacity];

    for (int i = 0; i < count; ++i) {
        biggerItems[i] = items[i];
    }

    delete[] items;
    items = biggerItems;
    capacity = biggerCapacity;
}
