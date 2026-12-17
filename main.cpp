#include <cstdlib>
#include <ctime>
#include <iostream>

#include "Door.h"
#include "Inventory.h"
#include "KeyLock.h"
#include "Player.h"
#include "Room.h"

namespace {

const char ITEM_LETTERS[] = {'k', 'c', 'g'};
const int ITEM_COUNT = 3;

void placeItems(Room& room) {
    int freeSpaces = room.openSpaceCount() - 1;
    int itemsToPlace = freeSpaces < ITEM_COUNT ? freeSpaces : ITEM_COUNT;

    for (int i = 0; i < itemsToPlace; ++i) {
        int row = 0;
        int col = 0;
        room.findOpenSpace(row, col);
        room.placeItem(row, col, ITEM_LETTERS[i]);
    }
}

void printInventory(const Inventory& inventory) {
    std::cout << "Carrying: ";

    if (inventory.size() == 0) {
        std::cout << "nothing";
    }

    for (int i = 0; i < inventory.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << inventory.at(i).getName();
    }

    std::cout << '\n';
}

}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Room lobby(5, 9);
    Room gallery(5, 7);
    placeItems(lobby);

    Door door(&lobby, 8, 2, &gallery, 0, 2);
    lobby.setDoor(&door);
    gallery.setDoor(&door);

    KeyLock lock('k');
    door.setLock(&lock);

    Room* currentRoom = &lobby;

    int startRow = 0;
    int startCol = 0;
    lobby.findOpenSpace(startRow, startCol);
    Player player(startRow, startCol, currentRoom);

    char key;
    while (true) {
        currentRoom->draw(player.getRow(), player.getCol());
        printInventory(player.getInventory());
        std::cout << "Move (w/a/s/d) or q to quit: ";

        std::cin >> key;
        if (!std::cin || key == 'q') {
            break;
        }

        if (!player.move(key)) {
            Room* after = currentRoom;
            Door* roomDoor = currentRoom->getDoor();
            if (roomDoor != nullptr) {
                after = roomDoor->goThrough(player, currentRoom, key);
            }
            if (after == currentRoom) {
                std::cout << "You can't go that way.\n";
            }
            currentRoom = after;
            player.setRoom(currentRoom);
        }
    }

    return 0;
}
