#pragma once
#include <string>

namespace Defaults {
    const float SpawnInterval = 1.5f;
    const float MinEnemySpeed = 5.0f;
    const float MaxEnemySpeed = 15.0f;
    const int MaxEnemies = 30;
    const float LogShowTime = 5.0f;
}

struct GameSettings {
    float gravity = 9.81f;
    float ballMass = 5;
    float pinMass = 1;
    float restitution = 0.3f;
    float drag = 0.18f;
    float shotImpulse = 90;
    int solverIterations = 6;
    int physicsHz = 120;
    float spawnInterval = Defaults::SpawnInterval;
    float minEnemySpeed = Defaults::MinEnemySpeed;
    float maxEnemySpeed = Defaults::MaxEnemySpeed;
    int maxEnemies = Defaults::MaxEnemies;
    float logShowTime = Defaults::LogShowTime;
};

class ConfigLoader {
private:
    static bool ReadValue(const std::string& name, const std::string& value, GameSettings& settings);
    static bool IsValid(const GameSettings& settings);
public:
    static bool Load(GameSettings& settings);
    static bool SetParameter(const std::string& name, const std::string& value, GameSettings& settings);
};
