#pragma once
#include "raylib.h"

class PlayerCamera {
private:
    Camera3D camera{};
public:
    PlayerCamera();
    void SetPosition(Vector3 position);
    void Update(float deltaTime, Vector3 targetPosition, bool allowMovement);
    Camera3D GetCamera() const;
};