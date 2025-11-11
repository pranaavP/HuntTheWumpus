//
// Created by kwaterskip on 11/2/2025.
//

#include "player.h"
#include "wumpus.h"
#include "map.h"
#include "environment.h"
#include "hazard.h"

#include <cstdlib>
#include <iostream>

#include "treasure.h"


void player::addItem(treasure* newItem) {
    inventory.push_back(newItem);
}

void player::addWeapon(weapon* newWeapon) {
    weapons.push_back(newWeapon);
}

treasure* player::loseTreasure() {
    treasure* item = nullptr;
    if (!inventory.empty()) {
    const int index = rand() % inventory.size();
    item = inventory[index];
    inventory.erase(inventory.begin() + index);
}
    return item;
}

treasure* player::loseTreasure(const treasure *item) {
    treasure *lostTreasure = nullptr;
    if (!inventory.empty()) {
        int index = -1;
        for (int i = 0; i < inventory.size(); i++) {
            if (item == inventory[i]) {
                index = i;
            }
        }
        if (index != -1) {
            lostTreasure = inventory[index];
            inventory.erase(inventory.begin() + index);
        }
    }
    return lostTreasure;
}

weapon* player::loseWeapon() {
    weapon *weapon = nullptr;
    if (!weapons.empty()) {
        const int index = rand() % weapons.size();
        weapon = weapons[index];
        inventory.erase(inventory.begin() + index);
    }
    return weapon;
}


void player::searchInventory() {
    treasure* treasure = nullptr;
    weapon* weapon = nullptr;
    const int choice = rand() % 2;
    if (choice == 0) {
        treasure = loseTreasure();
    }
    if (choice == 1 || treasure == nullptr) {
        weapon = loseWeapon();
    }
    if (choice == 1 && weapon == nullptr) {
        treasure = loseTreasure();
    }

    if (treasure == nullptr && weapon == nullptr) {
        gameOver();
    }
}

/**
 * Checks player status
 * @param wumpus - Used to check if wumpus and player are in the same room
 * @param map - Used to get current rooms and check if player is in a dangerous room
 * @return - safe if the player avoids hazards, environments, or the wumpus that may kill the player, dead otherwise
 */
string player::checkStatus(wumpus *wumpus, map *map, int *row, int *col) {
    string status = "safe";
    status = wumpus->checkWumpus(this);
    if (status == "safe") {
        status = hazard::checkRoom(roomPtr);
        environment::checkRoom(this, wumpus, map, row, col);
        treasure::checkRoom(this, map);
    }
    bool useTotem = false;
    if (status == "dead") {
        for (const auto item: inventory) {
            if (!useTotem && item->checkType() == "totem") {
                useTotem = true;
                delete this->loseTreasure(item);
            }
        }
    }
    if (status == "dead" && useTotem) {
        cout << "The totem you are holding started glowing.\n"
        << "It saved you from certain death!" << endl;
        status = "safe";
    }
    if (status == "dead") {
        gameOver();
    }
    return status;
}

/**
 * Game over indicator
 */
void player::gameOver() const {
    cout << "You died. Game Over" << endl;
}

/**
 * Used to select a random room for the player
 * @param map - Used to choose and get room
 * @param row - The current player row defined in main
 * @param col - The current player col defined in main
 */
void player::randRoom(map *map, int *row, int *col) {
    map->chooseRoom(*row, *col);
    roomPtr = map->getRoom(*row, *col);
}

/**
 * Updates player current room as they move
 * @param newRoom - room to assign player's current room to
 */
void player::move(room *newRoom) {
    roomPtr = newRoom;
}
