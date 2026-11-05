#pragma once
#include "raylib.h"

class Target {
private:
    Vector3 position;
public:
    Target(float x, float z);
    Vector3 GetPosition() const;
    void Draw() const;
};
