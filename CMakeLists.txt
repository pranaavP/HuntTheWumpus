cmake_minimum_required(VERSION 4.0)
project(hunt)

set(CMAKE_CXX_STANDARD 20)

add_executable(hunt src/main.cpp
        src/Map.cpp
        src/Map.h
        src/Room.cpp
        src/Room.h
        src/Hazard.cpp
        src/Hazard.h
        src/Player.h
        src/Weapon.h
        src/Treasure.h
        src/Player.cpp
        src/Wumpus.h
        src/Environment.h
        src/Environment.cpp
        src/Wumpus.cpp
        src/Weapon.cpp
        src/treasure.cpp
)
