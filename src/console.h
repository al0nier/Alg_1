#pragma once
#include "config_loader.h"
#include <string>

class Console {
private:
    bool open = false;
    std::string input;
    std::string output = "Type help for commands.";
    void ExecuteCommand(const std::string& command, GameSettings& settings);
public:
    void Update(GameSettings& settings);
    void Draw() const;
    bool IsOpen() const;
    void ReloadConfig(GameSettings& settings);
};