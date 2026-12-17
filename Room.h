#ifndef ROOM_H
#define ROOM_H

class Door;

class Room {
public:
    Room(int rows, int cols);
    ~Room();

    Room(const Room&) = delete;
    Room& operator=(const Room&) = delete;

    bool isWall(int row, int col) const;
    bool isOpen(int row, int col) const;
    int openSpaceCount() const;
    void findOpenSpace(int& row, int& col) const;

    bool placeItem(int row, int col, char id);
    char takeItem(int row, int col);

    void draw(int playerRow, int playerCol) const;

    void setDoor(Door* newDoor);
    Door* getDoor() const;

private:
    bool isEdge(int row, int col) const;
    bool isInside(int row, int col) const;

    int numRows;
    int numCols;
    char** grid;
    Door* door;
};

#endif
