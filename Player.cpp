#include "Player.h"
#include "Room.h"

Player::Player(int startRow, int startCol) : row(startRow), col(startCol) {}

int Player::getRow() const {
    return row;
}

int Player::getCol() const {
    return col;
}

void Player::move(char key, const Room& room) {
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
        return;
    }

    if (!room.isWall(nextRow, nextCol)) {
        row = nextRow;
        col = nextCol;
    }
}
