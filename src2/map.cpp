// Created by Ameera Syed on 10/30/2025.

#include <iostream>
#include <ostream>
#include "map.h"
#include "hazard.h"
#include "player.h"
#include "wumpus.h"

class room;
using namespace std;

/**
 * Constructor - Creates map with desired size
 * @param h - height
 * @param w - width
 */
map::map(int h, int w) : width(w), height(h) {
    for (int i = 0; i < height; i++) {
        vector<room*> row;
        for (int j = 0; j < width; j++) {
            row.push_back(new room(i, j));
        }
        grid.push_back(row);
    }
    linkRooms();
}

/**
 * Deletes each rooms in map, essentially deleting map
 */
map::~map() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            delete grid[i][j];
        }
    }
}

/**
 * Gets the current room
 * @param row - row of grid for room
 * @param col - col of grid for room
 * @return - room coordinate
 */
room* map::getRoom(int row, int col) {
    if (row < 0 || col < 0 || row >= height || col >= width) {
        return nullptr;
    }
    return grid[row][col];
}

/**
 * Sets surrounding rooms
 */
void map::linkRooms() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            room* current = grid[i][j];
            room* northRoom = (i > 0) ? grid[i - 1][j] : nullptr;
            room* southRoom = (i < height-1) ? grid[i + 1][j] : nullptr;
            room* westRoom = (j > 0) ? grid[i][j - 1] : nullptr;
            room* eastRoom = (j < width-1) ? grid[i][j + 1] : nullptr;
            current->setNeighbors(northRoom, southRoom, westRoom, eastRoom);
        }
    }
}

/**
 * Used to initialize rooms and set items in rooms
 */
void map::placeHazards() {
    bool room::*rooms[] = {
        &room::pitRoom, &room::pitRoom,
        &room::batRoom, &room::batRoom, &room::rockRoom, &room::rockRoom,
        &room::bowRoom, &room::bowRoom,
        &room::ammoRoom, &room::ammoRoom,
        &room::daggerRoom, &room::daggerRoom,
        &room::trapRoom, &room::trapRoom,
    &room::totemRoom, &room::totemRoom};
    int x;
    int y;
    for (const auto & roomType : rooms) {
        chooseRoom(x,y);
        grid[x][y]->*roomType = true;
    }
}

/**
 * Helper method to generate random rooms, prevents rooms from having dual items
 * @param x - column
 * @param y - row
 */
void map::chooseRoom(int &x, int &y) const {
    do {
        x = rand() % height;
        y = rand() % width;
    } while (isOccupied(x,y));
}

/**
 * Checks if the current room already is assigned a room type or item
 * @param x - column
 * @param y - row
 * @return true if the room isn't empty, false otherwise
 */
bool map::isOccupied(int x, int y) const {
    return grid[x][y] -> pitRoom || grid[x][y] -> batRoom || grid[x][y] -> rockRoom ||
        grid[x][y] -> bowRoom || grid[x][y] -> ammoRoom || grid[x][y] -> daggerRoom || grid[x][y] -> trapRoom
    || grid[x][y] -> totemRoom;
}

/**
 * Displays the current map and locations of each type of room - Used for tracking
 * @param player - Used to get player current room
 * @param wumpus - Used to get wumpus room
 */
void map::displayMap(player *player, wumpus *wumpus) const {
    cout << "Map\n";
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            room* currentRoom = grid[i][j];
            if (currentRoom == player->currentRoom()) {
                 cout << "+ ";
             } else if (currentRoom == wumpus->getRoom()) {
                cout << "# ";
            } else if (currentRoom -> pitRoom) {
                cout << "! ";
            } else if (currentRoom -> trapRoom) {
                cout << "@ ";
            }
            else if (currentRoom -> batRoom) {
                cout << "? ";
            } else if (currentRoom -> bowRoom) {
                cout << "> ";
            } else if (currentRoom -> ammoRoom || currentRoom ->totemRoom) {
                cout << "$ ";
            } else if (currentRoom -> daggerRoom) {
                cout << "* ";
            } else if (currentRoom -> rockRoom) {
                cout << ": ";
            }
            else {
                cout << ". ";
            }
        }
        cout << "\n";
    }
}
