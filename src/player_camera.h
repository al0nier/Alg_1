#pragma once
#include "raylib.h"

class PlayerCamera {
private:
    Camera3D camera{};
public:
    PlayerCamera();
    void Reset();
    void Update(float deltaTime);
    Camera3D GetCamera() const;
};
