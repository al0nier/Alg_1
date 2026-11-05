#include "enemy_system.h"
#include "log.h"
#include <cmath>

void EnemySystem::Update(float deltaTime, Vector3 targetPosition, const GameSettings& settings) {
    // Якщо ліміт зменшили, одразу прибираємо зайвих ворогів.
    while (GetCount() > settings.maxEnemies) {
        enemies.pop_back();
    }

    for (auto it = enemies.begin(); it != enemies.end();) {
        it->Update(deltaTime, targetPosition);
        if (it->HasReachedTarget(targetPosition)) {
            it = enemies.erase(it);
            Logger::Log("Enemy reached target");
        }
        else {
            ++it;
        }
    }

    spawnTimer += deltaTime;
    while (spawnTimer >= settings.spawnInterval) {
        if (GetCount() >= settings.maxEnemies) {
            spawnTimer = 0.0;
            break;
        }
        spawnTimer -= settings.spawnInterval;

        float angle = GetRandomValue(0, 359) * DEG2RAD;
        float random = GetRandomValue(0, 1000) / 1000.0f;
        float speed = settings.minEnemySpeed +
            (settings.maxEnemySpeed - settings.minEnemySpeed) * random;
        float x = targetPosition.x + std::cos(angle) * 40.0f;
        float z = targetPosition.z + std::sin(angle) * 40.0f;

        enemies.push_back(Enemy(x, z, speed));
        Logger::Log("Enemy spawned");
    }
}

void EnemySystem::Draw() const {
    for (const Enemy& enemy : enemies) {
        enemy.Draw();
    }
}

int EnemySystem::GetCount() const {
    return static_cast<int>(enemies.size());
}