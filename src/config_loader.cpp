#include "config_loader.h"
#include <cmath>
#include <fstream>
#include <sstream>

bool ConfigLoader::ReadValue(const std::string& name, const std::string& value, GameSettings& settings) {
    std::istringstream stream(value);

    if (name == "spawn_interval") stream >> settings.spawnInterval;
    else if (name == "min_enemy_speed") stream >> settings.minEnemySpeed;
    else if (name == "max_enemy_speed") stream >> settings.maxEnemySpeed;
    else if (name == "max_enemies") stream >> settings.maxEnemies;
    else if (name == "log_show_time") stream >> settings.logShowTime;
    else return false;

    if (stream.fail()) return false;

    // Після числа не повинно бути інших символів: 10abc і 2.5 для int — помилки.
    std::string extra;
    if (stream >> extra) return false;
    return true;
}

bool ConfigLoader::IsValid(const GameSettings& settings) {
    if (!std::isfinite(settings.spawnInterval) || !std::isfinite(settings.minEnemySpeed) ||
        !std::isfinite(settings.maxEnemySpeed) || !std::isfinite(settings.logShowTime))
        return false;

    if (settings.spawnInterval <= 0 || settings.minEnemySpeed <= 0 ||
        settings.maxEnemySpeed <= 0 || settings.maxEnemies <= 0 || settings.logShowTime <= 0)
        return false;

    if (settings.minEnemySpeed > settings.maxEnemySpeed) return false;
    return true;
}

bool ConfigLoader::SetParameter(const std::string& name, const std::string& value, GameSettings& settings) {
    GameSettings newSettings = settings;
    if (!ReadValue(name, value, newSettings)) return false;
    if (!IsValid(newSettings)) return false;

    settings = newSettings;
    return true;
}

bool ConfigLoader::Load(GameSettings& settings) {
    std::ifstream file("config.txt");
    if (!file.is_open()) return false;

    const std::string names[] = {
        "spawn_interval", "min_enemy_speed", "max_enemy_speed", "max_enemies", "log_show_time"
    };
    GameSettings newSettings = settings;
    std::string name, value;

    // У файлі п'ять параметрів у визначеному порядку.
    for (int i = 0; i < 5; ++i) {
        if (!(file >> name >> value)) return false;
        if (name != names[i]) return false;
        if (!ReadValue(name, value, newSettings)) return false;
    }

    std::string extra;
    if (file >> extra) return false;
    if (file.bad() || !IsValid(newSettings)) return false;

    // Змінюємо налаштування лише після перевірки всіх п'яти значень.
    settings = newSettings;
    return true;
}