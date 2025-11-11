#include <iostream>
#include <cctype>
#include <ctime>
#include "environment.h"
#include "map.h"
#include "hazard.h"
#include "player.h"
#include "wumpus.h"
#include "weapon.h"  // Dagger, Bow

using namespace std;

char command();
void print_help();

int main() {
    srand(time(nullptr));

    // Create 6x6 map
    map gameMap(6, 6);
    gameMap.placeHazards();

    // Place Wumpus
    int wumpusX, wumpusY;
    gameMap.chooseRoom(wumpusX, wumpusY);
    room* wumpusStartRoom = gameMap.getRoom(wumpusX, wumpusY);
    wumpus* theWumpus = new wumpus(wumpusStartRoom);

    // Place player
    int playerRow, playerCol;
    do {
        playerRow = rand() % 6;
        playerCol = rand() % 6;
    } while (gameMap.isOccupied(playerRow, playerCol) || gameMap.getRoom(playerRow, playerCol) == wumpusStartRoom);

    player* thePlayer = new player(gameMap.getRoom(playerRow, playerCol));

    // Player inventory
    Dagger* playerDagger = nullptr;
    Bow* playerBow = nullptr;  // Start WITHOUT a bow
    int startingArrows = 0;

    cout << "You awaken in the cave. No weapons yet.\n";

    // Initial hints
    hazard::checkNearbyHazards(&gameMap, playerRow, playerCol);
    environment::checkNearby(&gameMap, playerRow, playerCol);
    wumpus::checkNearby(&gameMap, playerRow, playerCol, theWumpus);

    string status = "safe";
    char action = command();

    while (cin && action != 'q' && status != "dead") {
        room* currentRoom = gameMap.getRoom(playerRow, playerCol);

        switch (action) {
            // Movement commands
            case 'n':
                if (playerRow > 0) { playerRow--; thePlayer->move(gameMap.getRoom(playerRow, playerCol)); }
                else cout << "You can't move north. Wall ahead!\n";
                break;
            case 's':
                if (playerRow < 5) { playerRow++; thePlayer->move(gameMap.getRoom(playerRow, playerCol)); }
                else cout << "You can't move south. Wall ahead!\n";
                break;
            case 'e':
                if (playerCol < 5) { playerCol++; thePlayer->move(gameMap.getRoom(playerRow, playerCol)); }
                else cout << "You can't move east. Wall ahead!\n";
                break;
            case 'w':
                if (playerCol > 0) { playerCol--; thePlayer->move(gameMap.getRoom(playerRow, playerCol)); }
                else cout << "You can't move west. Wall ahead!\n";
                break;
            case 'h': print_help(); break;
            case 'm': gameMap.displayMap(thePlayer, theWumpus); break;

            // Arrow shooting
            case 'a': {
                if (!Bow::hasArrows()) {
                    cout << "No arrows to shoot!\n";
                    break;
                }

                cout << "Shoot arrow in direction (N/S/E/W): ";
                char dir;
                cin >> dir;
                dir = tolower(dir);

                int arrowRow = playerRow;
                int arrowCol = playerCol;

                switch (dir) {
                    case 'n': arrowRow--; break;
                    case 's': arrowRow++; break;
                    case 'e': arrowCol++; break;
                    case 'w': arrowCol--; break;
                    default:
                        cout << "Invalid direction!\n";
                        break;
                }

                Bow::consumeArrow();
                cout << "Arrow fired! Remaining arrows: " << Bow::getArrowCount() << "\n";

                if (arrowRow >= 0 && arrowRow < 6 && arrowCol >= 0 && arrowCol < 6) {
                    room* targetRoom = gameMap.getRoom(arrowRow, arrowCol);
                    if (targetRoom == theWumpus->getRoom()) {
                        cout << "You hit the Wumpus! You win!\n";
                        status = "dead"; // Game ends
                    } else {
                        cout << "You missed.\n";
                    }
                } else {
                    cout << "The arrow flew out of bounds!\n";
                }
                break;
            }
        }

        currentRoom = gameMap.getRoom(playerRow, playerCol);

        // --- ITEM PICKUPS ---
        if (currentRoom->daggerRoom && !playerDagger) {
            playerDagger = new Dagger();
            cout << "You picked up a dagger!\n";
            currentRoom->daggerRoom = false;
        }

        if (currentRoom->bowRoom && !playerBow) {
            playerBow = new Bow();
            playerBow->addArrows(5);  // Found a bow with 5 arrows
            cout << "You picked up a bow with 5 arrows!\n";
            currentRoom->bowRoom = false;
        }

        if (currentRoom->ammoRoom && playerBow) {
            playerBow->addArrows(1);
            cout << "You picked up an arrow! Total arrows: " << playerBow->getArrowCount() << "\n";
            currentRoom->ammoRoom = false;
        }

        // --- TRAP HANDLING ---
        bool ignoreStatus = false;
        if (currentRoom->trapRoom && playerDagger) {
            playerDagger->use(currentRoom);
            delete playerDagger;
            playerDagger = nullptr;
            cout << "Your dagger was used to disarm the trap!\n";
            ignoreStatus = true;
        }

        // --- DAGGER VS WUMPUS (close combat) ---
        if (gameMap.getRoom(playerRow, playerCol) == theWumpus->getRoom()) {
            if (playerDagger) {
                cout << "You stabbed the Wumpus with your dagger! You win!\n";
                status = "dead"; // end game
            } else {
                cout << "The Wumpus attacks you! GAME OVER.\n";
                status = "dead";
            }
        }

        // --- STATUS CHECK ---
        if (!ignoreStatus && status != "dead") {
            status = thePlayer->checkStatus(theWumpus, &gameMap, &playerRow, &playerCol);
        }

        if (status == "dead") break;

        hazard::checkNearbyHazards(&gameMap, playerRow, playerCol);
        environment::checkNearby(&gameMap, playerRow, playerCol);
        wumpus::checkNearby(&gameMap, playerRow, playerCol, theWumpus);

        action = command();
    }

    delete thePlayer;
    delete theWumpus;
    if (playerDagger) delete playerDagger;
    if (playerBow) delete playerBow;

    return 0;
}

char command() {
    cout << "Action: N)orth, S)outh, E)ast, W)est, shoot A)rrow, M)ap, H)elp, Q)uit: " << endl;
    char action;
    cin >> action;
    return tolower(action);
}

void print_help() {
    cout << "\nHELP MENU \n"
            "The goal of the game is to kill the Wumpus in the cave without encountering it.\n"
            "Pick up weapons and treasure while avoiding hazards.\n"
            "Possible hazards: pits, traps, bats, rockslides.\n"
            "Hints are given when near hazards or Wumpus.\n"
            "Weapons: \n"
            "  Dagger - disarm traps (one-time use)\n"
            "  Bow - shoot arrows (consume one per shot)\n"
            "Arrow shooting: choose N/S/E/W to fire. Hitting the Wumpus ends the game.\n"
            "Map symbols:\n"
            "+ - player\n"
            "# - wumpus\n"
            "! - pit\n"
            "@ - trap\n"
            "? - bat\n"
            ": - rock\n"
            "> - bow\n"
            "$ - ammo or totem\n"
            "* - dagger\n"
            ". - empty\n" << endl;
}
