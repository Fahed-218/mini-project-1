#include "Room.h"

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

}

Room::Room(int rows, int cols) : numRows(rows), numCols(cols) {
    grid = new char*[numRows];

    for (int row = 0; row < numRows; ++row) {
        grid[row] = new char[numCols];

        for (int col = 0; col < numCols; ++col) {
            if (isEdge(row, col) || randomlyWall()) {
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

bool Room::isWall(int row, int col) const {
    bool outsideMap = row < 0 || col < 0 || row >= numRows || col >= numCols;
    if (outsideMap) {
        return true;
    }
    return grid[row][col] == WALL;
}

void Room::findOpenSpace(int& row, int& col) const {
    do {
        row = std::rand() % numRows;
        col = std::rand() % numCols;
    } while (isWall(row, col));
}

void Room::draw(int playerRow, int playerCol) const {
    for (int row = 0; row < numRows; ++row) {
        for (int col = 0; col < numCols; ++col) {
            if (row == playerRow && col == playerCol) {
                std::cout << PLAYER;
            } else {
                std::cout << grid[row][col];
            }
        }
        std::cout << '\n';
    }
}
