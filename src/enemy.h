#pragma once
#include "raylib.h"

class Enemy {
private:
    Vector3 position;
    float speed;
public:
    Enemy(float x, float z, float speed);
    void Update(float deltaTime, Vector3 targetPosition);
    bool HasReachedTarget(Vector3 targetPosition) const;
    void Draw() const;
};
