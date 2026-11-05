#include "console.h"
#include "log.h"
#include "raylib.h"
#include <sstream>

void Console::ReloadConfig(GameSettings& settings) {
    if (ConfigLoader::Load(settings)) {
        output = "Configuration reloaded";
    }
    else {
        output = "Config not loaded: check file and values";
    }
    Logger::Log(output);
}

void Console::ExecuteCommand(const std::string& command, GameSettings& settings) {
    std::istringstream stream(command);
    std::string name, value, extra;
    if (!(stream >> name)) return;
    stream >> value;

    if (stream >> extra) {
        output = "Enter one command at a time";
        return;
    }

    if (name == "help" && value.empty()) {
        output = "ReloadConfig - load config.txt\n"
            "spawn_interval <seconds>\n"
            "min_enemy_speed <number>\n"
            "max_enemy_speed <number>\n"
            "max_enemies <integer>\n"
            "log_show_time <seconds>\n"
            "Use positive values. Minimum speed must not exceed maximum.";
    }
    else if (name == "ReloadConfig" && value.empty()) {
        ReloadConfig(settings);
    }
    else if (ConfigLoader::SetParameter(name, value, settings)) {
        output = "Set " + name + " = " + value;
        Logger::Log(output);
    }
    else {
        output = "Unknown command or invalid value";
    }
}

void Console::Update(GameSettings& settings) {
    if (IsKeyPressed(KEY_GRAVE)) {
        open = !open;
        input.clear();
    }

    // Зчитуємо символи навіть при закритій консолі, щоб вони не накопичувалися.
    int character = GetCharPressed();
    while (character > 0) {
        if (open && character >= 32 && character <= 126 &&
            character != 96 && character != 126 && input.size() < 80) {
            input += static_cast<char>(character);
        }
        character = GetCharPressed();
    }

    if (!open) return;

    if (IsKeyPressed(KEY_BACKSPACE) && !input.empty()) {
        input.pop_back();
    }
    if (IsKeyPressed(KEY_ENTER)) {
        ExecuteCommand(input, settings);
        input.clear();
    }
}

void Console::Draw() const {
    if (!open) return;

    const int height = GetScreenHeight() / 2;
    DrawRectangle(0, 0, GetScreenWidth(), height, { 20, 20, 20, 240 });
    DrawText("CONSOLE", 15, 15, 20, SKYBLUE);
    DrawText(output.c_str(), 15, 50, 18, RAYWHITE);
    DrawText(("> " + input).c_str(), 15, height - 30, 20, GREEN);
}

bool Console::IsOpen() const {
    return open;
}
