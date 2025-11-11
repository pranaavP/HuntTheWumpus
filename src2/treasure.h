//
// Created by kwaterskip on 11/2/2025.
//

#ifndef HUNT_TREASURE_H
#define HUNT_TREASURE_H

#include <string>
#include "player.h"

class treasure {
public:
    static void checkRoom(player *player, map *map);
    virtual std::string checkType() = 0;
    virtual ~treasure() = default;
};

class totem : public treasure {
public:
    std::string checkType() override;
    totem() = default;
};


#endif //HUNT_TREASURE_H