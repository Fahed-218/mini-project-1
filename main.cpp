#include <cstdlib>
#include <ctime>
#include <iostream>

#include "Player.h"
#include "Room.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    int rows = 0;
    int cols = 0;

    std::cout << "Rows (at least 3): ";
    std::cin >> rows;
    std::cout << "Columns (at least 3): ";
    std::cin >> cols;

    if (!std::cin || rows < 3 || cols < 3) {
        std::cerr << "Invalid size.\n";
        return 1;
    }

    Room room(rows, cols);

    int startRow = 0;
    int startCol = 0;
    room.findOpenSpace(startRow, startCol);
    Player player(startRow, startCol);

    char key;
    while (true) {
        room.draw(player.getRow(), player.getCol());
        std::cout << "Move (w/a/s/d) or q to quit: ";

        std::cin >> key;
        if (!std::cin || key == 'q') {
            break;
        }

        player.move(key, room);
    }

    return 0;
}
