//
// Created by syeda on 10/30/2025.
//

#include "room.h"

/**
 * Initializes all rooms
 * @param r - row
 * @param c - column
 */
room::room(int r, int c) {
    row = r;
    col = c;

    north = nullptr;
    south = nullptr;
    west = nullptr;
    east = nullptr;
    ammoRoom = false;
    daggerRoom = false;
    bowRoom = false;
    pitRoom = false;
    trapRoom = false;
    batRoom = false;
    rockRoom = false;
    totemRoom = false;
}

/**
 * Sets surrounding rooms
 * @param n - north room
 * @param s - south room
 * @param w - west room
 * @param e - east room
 */
void room::setNeighbors(room* n, room* s, room* w, room* e) {
    north = n;
    south = s;
    west = w;
    east = e;
}

/**
 * Returns a list of the neighbors of a room, north, south, west, and east
 * @return - vector of neighbors
 */
std::vector<room*> room::getNeighbors() const {
    std::vector<room*> neighbors;
    if (north) neighbors.push_back(north);
    if (south) neighbors.push_back(south);
    if (west) neighbors.push_back(west);
    if (east) neighbors.push_back(east);
    return neighbors;
}