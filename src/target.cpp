#include "target.h"

Target::Target(float x, float z) {
    position = { x, 1.0f, z };
}

Vector3 Target::GetPosition() const {
    return position;
}

void Target::Draw() const {
    DrawCube(position, 1.0f, 2.0f, 1.0f, GREEN);
    DrawCubeWires(position, 1.0f, 2.0f, 1.0f, DARKGREEN);
}
