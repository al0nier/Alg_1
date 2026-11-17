#include "log.h"
#include "raylib.h"

std::list<LogEntry> Logger::entries;

void Logger::Log(const std::string& text) {
    entries.push_front({ text, 0.0f });
}

void Logger::Update(float deltaTime, float lifetime) {
    for (auto it = entries.begin(); it != entries.end();) {
        it->age += deltaTime;
        if (it->age >= lifetime) it = entries.erase(it);
        else ++it;
    }
}

void Logger::Draw() {
    const int x = GetScreenWidth() - 460;
    DrawRectangle(x, 12, 448, 36 + static_cast<int>(entries.size()) * 21, { 15, 22, 32, 210 });
    DrawText("Event Log", x + 12, 22, 18, SKYBLUE);
    int y = 49;
    for (const LogEntry& entry : entries) {
        DrawText(entry.text.c_str(), x + 12, y, 16, RAYWHITE);
        y += 21;
    }
}
