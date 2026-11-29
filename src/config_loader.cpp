#include "config_loader.h"
#include <cmath>
#include <fstream>
#include <sstream>

bool ConfigLoader::ReadValue(const std::string& name, const std::string& value, GameSettings& settings) {
    std::istringstream stream(value);

    if (name == "spawn_interval") 
        stream >> settings.spawnInterval;
    else if (name == "min_enemy_speed")
        stream >> settings.minEnemySpeed;
    else if (name == "max_enemy_speed")
        stream >> settings.maxEnemySpeed;
    else if (name == "max_enemies") 
        stream >> settings.maxEnemies;
    else if (name == "log_show_time") 
        stream >> settings.logShowTime;
    else if (name == "gravity") 
        stream >> settings.gravity;
    else if (name == "ball_mass") 
        stream >> settings.ballMass;
    else if (name == "pin_mass") 
        stream >> settings.pinMass;
    else if (name == "restitution") 
        stream >> settings.restitution;
    else if (name == "drag") 
        stream >> settings.drag;
    else if (name == "shot_impulse") 
        stream >> settings.shotImpulse;
    else if (name == "solver_iterations") 
        stream >> settings.solverIterations;
    else if (name == "physics_hz") 
        stream >> settings.physicsHz;
    else return false;

    if (stream.fail()) 
        return false;

    std::string extra;
    if (stream >> extra) 
        return false;
    return true;
}

bool ConfigLoader::IsValid(const GameSettings& settings) {
    if (!std::isfinite(settings.spawnInterval) || !std::isfinite(settings.minEnemySpeed) ||
        !std::isfinite(settings.maxEnemySpeed) || !std::isfinite(settings.logShowTime))
        return false;

    if (settings.spawnInterval <= 0 || settings.minEnemySpeed <= 0 ||
        settings.maxEnemySpeed <= 0 || settings.maxEnemies <= 0 || settings.logShowTime <= 0)
        return false;

    if (!(settings.gravity >= 0 && settings.gravity <= 100 &&
        settings.ballMass >= 0.1f && settings.ballMass <= 100 &&
        settings.pinMass >= 0.1f && settings.pinMass <= 100 &&
        settings.restitution >= 0 && settings.restitution <= 1 &&
        settings.drag >= 0 && settings.drag <= 10 &&
        settings.shotImpulse > 0 && settings.shotImpulse <= 1000 &&
        settings.solverIterations >= 1 && settings.solverIterations <= 32 &&
        settings.physicsHz >= 60 && settings.physicsHz <= 480))
        return false;

    if (settings.minEnemySpeed > settings.maxEnemySpeed)
        return false;
    return true;
}

bool ConfigLoader::SetParameter(const std::string& name, const std::string& value, GameSettings& settings) {
    GameSettings newSettings = settings;
    if (!ReadValue(name, value, newSettings))
        return false;
    if (!IsValid(newSettings)) 
        return false;

    settings = newSettings;
    return true;
}

bool ConfigLoader::Load(GameSettings& settings) {
    std::ifstream file("config.txt");
    if (!file.is_open()) 
        return false;

    const std::string names[] = {
        "spawn_interval", "min_enemy_speed", "max_enemy_speed", "max_enemies", "log_show_time"
    };
    GameSettings newSettings = settings;
    std::string name, value;

    for (int i = 0; i < 5; ++i) {
        if (!(file >> name >> value))
            return false;
        if (name != names[i]) 
            return false;
        if (!ReadValue(name, value, newSettings))
            return false;
    }

    while (file >> name) {
        if (!(file >> value) || !ReadValue(name, value, newSettings)) return false;
    }
    if (!file.eof()) return false;
    if (!IsValid(newSettings)) 
        return false;

    settings = newSettings;
    return true;
}
