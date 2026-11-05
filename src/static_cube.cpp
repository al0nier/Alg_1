#include "static_cube.h"

StaticCube::StaticCube(float x, float z, Color color) {
    position = { x, -0.5f, z };
    this->color = color;
}

void StaticCube::Draw() const {
    DrawCube(position, 1.0f, 1.0f, 1.0f, color);
}
