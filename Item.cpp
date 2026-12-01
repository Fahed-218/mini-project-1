#include "Item.h"

Item::Item() : name(), id(0) {}

Item::Item(const std::string& name, char id) : name(name), id(id) {}

const std::string& Item::getName() const {
    return name;
}

char Item::getId() const {
    return id;
}
