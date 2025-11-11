//
// Created by kwaterskip on 11/3/2025.
//

#include "wumpus.h"
#include "player.h"
#include "map.h"
#include "room.h"

#include <vector>
#include <cstdlib>
#include <iostream>

using namespace std;

/**
 * Moves the wumpus to a valid room
 */
void wumpus::move() {
    vector<room*> validNeighbors;
    for (room* neighbor: currentRoom->getNeighbors()) {
        if (neighbor != nullptr) {
            validNeighbors.push_back(neighbor);
        }
    }

    if (!validNeighbors.empty()) {
        int index = rand() % validNeighbors.size();
        currentRoom = validNeighbors[index];
    }
}

/**
 * Wumpus attempts to move toward the player's room
 * @param player - Used to get player's room
 */
void wumpus::attract(player *player) {
    room *playerRoom = player->currentRoom();
    int playerRow = playerRoom->row;
    int playerCol = playerRoom->col;

    vector<room*> validRooms;
    if (playerRow < currentRoom->row) {
        validRooms.push_back(currentRoom->north);
    } else if (playerRow > currentRoom->row) {
        validRooms.push_back(currentRoom->south);
    }

    if (playerCol < currentRoom->col) {
        validRooms.push_back(currentRoom->west);
    } else if (playerCol > currentRoom->col) {
        validRooms.push_back(currentRoom->east);
    }

    int index = rand() % validRooms.size();
    currentRoom = validRooms[index];
}

/**
 * Checks if the wumpus is in the same room as the player
 * @param player - Used to get player room
 * @return - dead if the wumpus and player are in the same room, safe otherwise
 */
string wumpus::checkWumpus(player *player) {
    if (player->currentRoom() == currentRoom) {
        cout << "The Wumpus killed you!" << endl;
        return "dead";
    }
    return "safe";
}

/**
 * Checks surrounding rooms in order to give hints to the player
 * @param map - Uses map to check surrounding rooms
 * @param row - Used to get room left and right of current room
 * @param col - Used to get room above and below current room
 * @param wumpus - Used to get current wumpus room
 */
void wumpus::checkNearby(map* map, int row, int col, wumpus* wumpus) {
    if (!map) return;

    room* current = map->getRoom(row, col);

    bool nearby  = false;

    for (room* neighbor: current->getNeighbors()) {
        if (neighbor == wumpus->currentRoom) nearby = true;
    }

    if (nearby) cout << "I smell something bad.\n";
}