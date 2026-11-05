#pragma once
#include "raylib.h"

class StaticCube {
private:
    Vector3 position;
    Color color;
public:
    StaticCube(float x, float z, Color color);
    void Draw() const;
};
