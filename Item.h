#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
public:
    Item();
    Item(const std::string& name, char id);

    const std::string& getName() const;
    char getId() const;

private:
    std::string name;
    char id;
};

#endif
