#include "Room.h"
#include "Door.h"

#include <cstdlib>
#include <iostream>

namespace {

const char WALL = '#';
const char FLOOR = ' ';
const char PLAYER = '@';
const int WALL_CHANCE_PERCENT = 20;

bool randomlyWall() {
    return std::rand() % 100 < WALL_CHANCE_PERCENT;
}

bool isItemLetter(char symbol) {
    return symbol >= 'a' && symbol <= 'z';
}

}

Room::Room(int rows, int cols) : numRows(rows), numCols(cols), door(nullptr) {
    grid = new char*[numRows];

    for (int row = 0; row < numRows; ++row) {
        grid[row] = new char[numCols];

        for (int col = 0; col < numCols; ++col) {
            bool nextToEdge = row <= 1 || col <= 1 || row >= numRows - 2 || col >= numCols - 2;
            if (isEdge(row, col) || (!nextToEdge && randomlyWall())) {
                grid[row][col] = WALL;
            } else {
                grid[row][col] = FLOOR;
            }
        }
    }

    grid[1][1] = FLOOR;
}

Room::~Room() {
    for (int row = 0; row < numRows; ++row) {
        delete[] grid[row];
    }
    delete[] grid;
}

bool Room::isEdge(int row, int col) const {
    return row == 0 || col == 0 || row == numRows - 1 || col == numCols - 1;
}

bool Room::isInside(int row, int col) const {
    return row >= 0 && col >= 0 && row < numRows && col < numCols;
}

bool Room::isWall(int row, int col) const {
    if (!isInside(row, col)) {
        return true;
    }
    if (door != nullptr && door->getX(this) == col && door->getY(this) == row) {
        return true;
    }
    return grid[row][col] == WALL;
}

bool Room::isOpen(int row, int col) const {
    if (!isInside(row, col)) {
        return false;
    }
    return grid[row][col] == FLOOR;
}

int Room::openSpaceCount() const {
    int count = 0;
    for (int row = 0; row < numRows; ++row) {
        for (int col = 0; col < numCols; ++col) {
            if (grid[row][col] == FLOOR) {
                ++count;
            }
        }
    }
    return count;
}

void Room::findOpenSpace(int& row, int& col) const {
    do {
        row = std::rand() % numRows;
        col = std::rand() % numCols;
    } while (!isOpen(row, col));
}

bool Room::placeItem(int row, int col, char id) {
    if (!isOpen(row, col)) {
        return false;
    }
    grid[row][col] = id;
    return true;
}

char Room::takeItem(int row, int col) {
    if (!isInside(row, col)) {
        return 0;
    }

    char symbol = grid[row][col];
    if (!isItemLetter(symbol)) {
        return 0;
    }

    grid[row][col] = FLOOR;
    return symbol;
}

void Room::draw(int playerRow, int playerCol) const {
    for (int row = 0; row < numRows; ++row) {
        for (int col = 0; col < numCols; ++col) {
            if (row == playerRow && col == playerCol) {
                std::cout << PLAYER;
            } else if (door != nullptr && door->getX(this) == col && door->getY(this) == row) {
                std::cout << '+';
            } else {
                std::cout << grid[row][col];
            }
        }
        std::cout << '\n';
    }
}

void Room::setDoor(Door* newDoor) {
    door = newDoor;
}

Door* Room::getDoor() const {
    return door;
}
