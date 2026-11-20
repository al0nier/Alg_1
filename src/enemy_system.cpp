#include "enemy_system.h"
#include "game_world.h"
#include "enemy.h"
#include "log.h"
#include <cmath>

void EnemySystem::Update(float deltaTime, GameWorld& world, const GameSettings& settings) {
    GameObject* target = world.GetTarget();
    if (target == nullptr) return;

    spawnTimer += deltaTime;
    while (spawnTimer >= settings.spawnInterval) {
        if (world.GetEnemyCount() >= settings.maxEnemies) {
            spawnTimer = 0.0f;
            break;
        }
        spawnTimer -= settings.spawnInterval;

        float angle = GetRandomValue(0, 359) * DEG2RAD;
        float random = GetRandomValue(0, 1000) / 1000.0f;
        float speed = settings.minEnemySpeed + (settings.maxEnemySpeed - settings.minEnemySpeed) * random;
        Vector3 position = {
            target->position.x + std::cos(angle) * 40.0f,
            target->position.y - 1.0f,
            target->position.z + std::sin(angle) * 40.0f
        };

        world.AddObject(new Enemy(position, speed));
        Logger::Log("Enemy spawned");
    }
}

void EnemySystem::Reset() {
    spawnTimer = 0.0f;
}