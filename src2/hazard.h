#ifndef HAZARD_H
#define HAZARD_H

class room;
class map;

#include <string>

class hazard {
public:
    static std::string checkRoom(room* room);
    static void checkNearbyHazards(map* map, int row, int col);
};

#endif
