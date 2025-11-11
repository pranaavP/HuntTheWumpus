//
// Created by kwaterskip on 11/2/2025.
//

#ifndef HUNT_ENVIRONMENT_H
#define HUNT_ENVIRONMENT_H

class player;
class wumpus;
class map;

class environment {
public:
    virtual ~environment() = default;
    virtual void encounter(player* player, wumpus *wumpus, map *map, int *row, int *col) = 0;
    static void checkNearby(map* map, int row, int col);
    static void checkRoom(player* player, wumpus *wumpus, map *map, int *row, int *col);
};

class Bats : public environment {
public:
    void encounter(player* player, wumpus *wumpus, map *map, int *row, int *col) override;
};

class RockSlide : public environment {
public:
    void encounter(player* player, wumpus *wumpus, map *map, int *row, int *col) override;
};

#endif //HUNT_ENVIRONMENT_H