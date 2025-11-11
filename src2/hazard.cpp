#include "hazard.h"
#include "room.h"
#include "map.h"

#include <iostream>
using namespace std;

/**
 * Used to check if the current room is a pit, trap, or neither room
 * @param room - current room
 * @return safe if the room is not a hazard room, dead otherwise.
 */
string hazard::checkRoom(room* room) {
    if (!room) return "";

    if (room->pitRoom) {
        room->pitRoom = false;
        cout << "You fell in a pit, and you are dead.\n";
        return "dead";
    }

    if (room->trapRoom) {
        room->trapRoom = false;
        cout << "You have been trapped, and Wumpus is having dinner soon. You are dead.\n";
        return "dead";
    }

    return "safe";
}

/**
 * Checks surrounding rooms in order to give hints to the player
 * @param map - Uses map to check surrounding rooms
 * @param row - Used to get room left and right of current room
 * @param col - Used to get room above and below current room
 */
void hazard::checkNearbyHazards(map* map, int row, int col) {
    if (!map) return;

    room* current = map->getRoom(row, col);

    bool breeze = false;
    bool shiny  = false;

    for (room* neighbor: current->getNeighbors()) {
        if (neighbor -> pitRoom) breeze = true;
        if (neighbor -> trapRoom) shiny = true;
    }

    if (breeze) cout << "I feel a breeze.\n";
    if (shiny)  cout << "I see a sparkly.\n";
}