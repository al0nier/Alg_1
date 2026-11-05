#pragma once
#include <list>
#include <string>

struct LogEntry {
    std::string text;
    float age = 0.0f;
};

class Logger {
private:
    static std::list<LogEntry> entries;
public:
    static void Log(const std::string& text);
    static void Update(float deltaTime, float lifetime);
    static void Draw();
};
