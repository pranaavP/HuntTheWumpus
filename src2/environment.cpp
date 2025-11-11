//
// Created by kwaterskip on 11/2/2025.
//

#include <iostream>

#include "environment.h"
#include "room.h"
#include "player.h"
#include "map.h"
#include "wumpus.h"

using namespace std;

/**
 * Behavior for when the player encounters a bat room.
 * @param player - Used to get player's current room
 * @param wumpus - Used to check status after bat behavior
 * @param map - Used to update player room and check if player is in the same room as wumpus
 */
void Bats::encounter(player *player, wumpus *wumpus, map *map, int *row, int *col) {
    room* current = player-> currentRoom();
    current->batRoom = false;
    cout << "You encounter a hoard of bats! "
            "They pick you up and carry you to another room" << endl;
    player->randRoom(map, row, col);
    player->checkStatus(wumpus, map, row, col);
}

/**
 * Behavior for when the player encounters a rock slide room.
 * @param player - Used to get player's current room
 * @param wumpus - Used to check status after rock behavior. The wumpus will also begin moving towards player
 * @param map - Used to update player room and check if player is in the same room as wumpus
 */
void RockSlide::encounter(player* player, wumpus *wumpus, map *map, int *row, int *col) {
    room* current = player-> currentRoom();
    current->rockRoom = false;
    cout << "As you walk into the room a rock slide occurs! "
            "The Wumpus hears and approaches" << endl;

    wumpus->attract(player);
    player->checkStatus(wumpus, map, row, col);
}

/**
 * Checks surrounding rooms in order to give hints to the player
 * @param map - Uses map to check surrounding rooms
 * @param row - Used to get room left and right of current room
 * @param col - Used to get room above and below current room
 */
void environment::checkNearby(map* map, const int row, const int col) {
    if (!map) return;

    room* current = map->getRoom(row, col);

    bool flap = false;
    bool falling  = false;

    for (room* neighbor: current->getNeighbors()) {
        if (neighbor -> batRoom) flap = true;
        if (neighbor -> rockRoom) falling = true;
    }

    if (flap) cout << "I hear flapping.\n";
    if (falling)  cout << "I hear pebbles falling.\n";
}

/**
 * Checks if the current room is a bat or rockslide room.
 * @param player - Used to get player's current room
 * @param wumpus - Used to call encounter method if player is in a bat or rockslide room.
 * @param map - Used to call encounter method if player is in a bat or rockslide room.
 */
void environment::checkRoom(player *player, wumpus *wumpus, map *map, int *row, int *col) {
    environment *env = nullptr;
    room *room = player->currentRoom();
    if (room->rockRoom) {
        env = new RockSlide();
    } else if (room->batRoom) {
        env = new Bats();
    }

    if (env != nullptr) {
        env->encounter(player, wumpus, map, row, col);
    }
}