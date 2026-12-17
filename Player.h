#ifndef PLAYER_H
#define PLAYER_H

#include "Inventory.h"

class Room;

class Player {
public:
    Player(int startRow, int startCol, Room* currentRoom);

    bool move(char key);
    void placeAt(int x, int y);
    void setRoom(Room* newRoom);
    bool hasItem(char id) const;

    int getRow() const;
    int getCol() const;
    const Inventory& getInventory() const;

private:
    int row;
    int col;
    Room* room;
    Inventory inventory;
};

#endif
