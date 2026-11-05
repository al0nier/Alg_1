#pragma once
#include "config_loader.h"
#include "enemy.h"
#include <list>

class EnemySystem {
private:
    std::list<Enemy> enemies;
    double spawnTimer = 0.0;
public:
    void Update(float deltaTime, Vector3 targetPosition, const GameSettings& settings);
    void Draw() const;
    int GetCount() const;
};
