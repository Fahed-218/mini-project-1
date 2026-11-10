#ifndef ROOM_H
#define ROOM_H

class Room {
public:
    Room(int rows, int cols);
    ~Room();

    Room(const Room&) = delete;
    Room& operator=(const Room&) = delete;

    bool isWall(int row, int col) const;
    void findOpenSpace(int& row, int& col) const;
    void draw(int playerRow, int playerCol) const;

private:
    bool isEdge(int row, int col) const;

    int numRows;
    int numCols;
    char** grid;
};

#endif
