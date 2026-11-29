#include "target.h"

Target::Target(Vector3 position) {
    this->position = position;
    type = PlayerSpawn;
    size = Dimensions(type);
}

void Target::Draw() const {
    DrawCube(position, size.x, size.y, size.z, GREEN);
    DrawCubeWires(position, size.x, size.y, size.z, DARKGREEN);
}