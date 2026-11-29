#pragma once
#include "game_world.h"

class MapFile {
public:
    static bool Save(const GameWorld& world, const char* path = "level.map");
    static bool Load(GameWorld& world, const char* path = "level.map");
};