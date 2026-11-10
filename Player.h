#ifndef PLAYER_H
#define PLAYER_H

class Room;

class Player {
public:
    Player(int startRow, int startCol);

    void move(char key, const Room& room);

    int getRow() const;
    int getCol() const;

private:
    int row;
    int col;
};

#endif
