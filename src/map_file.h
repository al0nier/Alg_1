#pragma once
#include "game_world.h"

class MapFile {
public:
    static bool Save(const GameWorld& world);
    static bool Load(GameWorld& world);
};