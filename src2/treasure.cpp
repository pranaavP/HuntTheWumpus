//
// Created by kwaterskip on 11/8/2025.
//

#include "treasure.h"
#include <iostream>

std::string totem::checkType() {
    return "totem";
}

/**
 * Checks if the current room is a bat or rockslide room.
 * @param player - Used to get player's current room
 * @param map - Used to call encounter method if player is in a bat or rockslide room.
 */
void treasure::checkRoom(player *player, map *map) {
    treasure *item = nullptr;
    room *room = player->currentRoom();
    if (room->totemRoom) {
        item = new totem();
        cout << "You found a strange golden totem." << endl;
    }
    if (item != nullptr) {
        player->addItem(item);
    }

}