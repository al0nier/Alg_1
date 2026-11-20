#pragma once
#include "config_loader.h"

class GameWorld;

class EnemySystem {
private:
    float spawnTimer = 0.0f;
public:
    void Update(float deltaTime, GameWorld& world, const GameSettings& settings);
    void Reset();
};