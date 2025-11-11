//
// Created by kwaterskip on 11/2/2025.
//

#ifndef HUNT_WUMPUS_H
#define HUNT_WUMPUS_H

#include <string>

class room;
class player;
class map;

using namespace std;

class wumpus {
public:
    wumpus(room *room) : currentRoom(room) {};
    void move();
    void attract(player *player);
    room* getRoom() const {return currentRoom; }
    ~wumpus() = default;
    string checkWumpus(player *player);
    static void checkNearby(map* map, int row, int col, wumpus* wumpus);
private:
    room *currentRoom;
};

#endif //HUNT_WUMPUS_H