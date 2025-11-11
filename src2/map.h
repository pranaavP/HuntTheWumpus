//
// Created by syeda on 10/30/2025.
//

#ifndef HUNT_MAP_H
#define HUNT_MAP_H
#include <vector>

#include "room.h"

using namespace std;

class player;
class wumpus;

class map {
    int height;

    int width;

    vector<vector<room*>> grid;

    public:

    map (int w = 5, int h = 5);

    ~map();

    room* getRoom(int r, int c);

    void linkRooms();

    void placeHazards();

    void chooseRoom(int &x, int &y) const;

    bool isOccupied(int x, int y) const;

    void displayMap(player *player, wumpus *wumpus) const;
};


#endif //HUNT_MAP_H