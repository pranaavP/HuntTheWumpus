#include "weapon.h"
#include "room.h"
#include <iostream>
using namespace std;

// Start player with 5 arrows
int Bow::arrows = 0;

void Dagger::use(room *target) {
    if (!target) return;

    if (!used && target->trapRoom) {
        cout << "You use the dagger to disarm the trap!\n";
        target->trapRoom = false;
        used = true;
    }
    else if (!used && target->wumpusRoom) {
        cout << "You stab the Wumpus with your dagger!\n";
        target->wumpusRoom = false;
        used = true;
    }
    else if (used) {
        cout << "The dagger has already been used and is now dull.\n";
    }
}

void Bow::use(room *target) {
    if (arrows <= 0) {
        cout << "No arrows left!\n";
        return;
    }

    --arrows;
    cout << "You fire an arrow! Remaining arrows: " << arrows << "\n";

    if (target && target->wumpusRoom) {
        cout << "Your arrow strikes true — the Wumpus is slain!\n";
        target->wumpusRoom = false;
    } else {
        cout << "The arrow whistles through the air and misses.\n";
    }
}
