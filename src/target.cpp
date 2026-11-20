#include "target.h"

Target::Target(Vector3 position) {
    this->position = position;
    size = { 1.0f, 2.0f, 1.0f };
    type = PlayerSpawn;
}

void Target::Draw() const {
    DrawCube(position, size.x, size.y, size.z, GREEN);
    DrawCubeWires(position, size.x, size.y, size.z, DARKGREEN);
}