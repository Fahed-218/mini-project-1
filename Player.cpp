#include "Player.h"
#include "Room.h"

#include <string>

namespace {

std::string itemName(char id) {
    switch (id) {
        case 'k': return "key";
        case 'c': return "coin";
        case 'g': return "gem";
        default: return std::string(1, id);
    }
}

}

Player::Player(int startRow, int startCol, Room* currentRoom)
    : row(startRow), col(startCol), room(currentRoom) {}

int Player::getRow() const {
    return row;
}

int Player::getCol() const {
    return col;
}

const Inventory& Player::getInventory() const {
    return inventory;
}

bool Player::move(char key) {
    int nextRow = row;
    int nextCol = col;

    if (key == 'w') {
        nextRow = row - 1;
    } else if (key == 's') {
        nextRow = row + 1;
    } else if (key == 'a') {
        nextCol = col - 1;
    } else if (key == 'd') {
        nextCol = col + 1;
    } else {
        return false;
    }

    if (room->isWall(nextRow, nextCol)) {
        return false;
    }

    row = nextRow;
    col = nextCol;

    char id = room->takeItem(row, col);
    if (id != 0) {
        inventory.add(Item(itemName(id), id));
    }
    return true;
}

void Player::placeAt(int x, int y) {
    col = x;
    row = y;
}

void Player::setRoom(Room* newRoom) {
    room = newRoom;
}

bool Player::hasItem(char id) const {
    return inventory.has(id);
}
