//
// Created by kwaterskip on 11/2/2025.
//

#ifndef HUNT_PLAYER_H
#define HUNT_PLAYER_H

#include "room.h"
class wumpus;
class map;
class treasure;
class weapon;

#include <vector>
#include <string>

using namespace std;

class player {
    vector<treasure*> inventory;
    vector<weapon*> weapons;
    room* roomPtr;
public:
    player(room* room) : roomPtr(room) {}
    void addItem(treasure* newItem);
    void addWeapon(weapon* newWeapon);
    treasure* loseTreasure();
    treasure* loseTreasure(const treasure *item);
    weapon* loseWeapon();
    void searchInventory();
    string checkStatus(wumpus *wumpus, map *map, int *row, int *col);
    void gameOver() const;
    room* currentRoom() const  { return roomPtr; }
    void randRoom(map *map, int *row, int *col);
    ~player() = default;
    void move(room *newRoom);
    int getRow() const { return roomPtr-> getRow();}
    int getCol() const { return roomPtr-> getCol();}
};
#endif //HUNT_PLAYER_H