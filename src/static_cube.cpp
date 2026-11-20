#include "static_cube.h"

StaticCube::StaticCube(Vector3 position, bool large) {
    this->position = position;
    size = { 1.0f, 1.0f, 1.0f };
    type = SmallCube;
    if (large) {
        size = { 10.0f, 1.0f, 10.0f };
        type = LargeCube;
    }
}

void StaticCube::Draw() const {
    DrawCube(position, size.x, size.y, size.z, GRAY);
    DrawCubeWires(position, size.x, size.y, size.z, DARKGRAY);
}
