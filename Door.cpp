#include "Door.h"
#include "Room.h"
#include "Player.h"

Door::Door(Room* first, int firstX, int firstY, Room* second, int secondX, int secondY)
    : first(first), firstX(firstX), firstY(firstY),
      second(second), secondX(secondX), secondY(secondY), lock(nullptr) {}

int Door::getX(const Room* room) const {
    if (room == first) return firstX;
    if (room == second) return secondX;
    return -1;
}

int Door::getY(const Room* room) const {
    if (room == first) return firstY;
    if (room == second) return secondY;
    return -1;
}

void Door::setLock(KeyLock* newLock) {
    lock = newLock;
}

KeyLock* Door::getLock() const {
    return lock;
}

Room* Door::goThrough(Player& player, Room* room, char direction) {
    if (room != first && room != second) {
        return room;
    }

    int stepX = 0;
    int stepY = 0;
    if (direction == 'w') {
        stepY = -1;
    } else if (direction == 'a') {
        stepX = -1;
    } else if (direction == 's') {
        stepY = 1;
    } else if (direction == 'd') {
        stepX = 1;
    } else {
        return room;
    }

    int targetX = player.getCol() + stepX;
    int targetY = player.getRow() + stepY;
    if (targetX != getX(room) || targetY != getY(room)) {
        return room;
    }

    if (lock != nullptr && !lock->isUnlocked()) {
        if (player.hasItem(lock->getKeyId())) {
            lock->tryKey(lock->getKeyId());
        }
        if (!lock->isUnlocked()) {
            return room;
        }
    }

    Room* other = (room == first) ? second : first;
    player.placeAt(getX(other) + stepX, getY(other) + stepY);
    return other;
}
