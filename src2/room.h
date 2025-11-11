// Created by Ameera Syed on 10/30/2025.

#ifndef HUNT_ROOM_H
#define HUNT_ROOM_H

#include <vector>

class room {
public:
    int row, col;
    room* north;
    room* south;
    room* west;
    room* east;
    bool playerRoom;
    bool wumpusRoom;
    bool ammoRoom;
    bool daggerRoom;
    bool bowRoom;
    bool pitRoom;
    bool trapRoom;
    bool batRoom;
    bool rockRoom;
    bool totemRoom;

    room(int row, int col);
    void setNeighbors(room* n, room* s, room* w, room* e);
    std::vector<room*> getNeighbors() const;

    int getRow() const { return row;}
    int getCol() const { return col;}
};


#endif //HUNT_ROOM_H