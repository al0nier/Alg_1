#include "static_cube.h"

StaticCube::StaticCube(ObjectType kind, Vector3 position) : PhysicsBody(kind, position) {
}

void StaticCube::Draw() const {
    DrawCube(position, size.x, size.y, size.z, GRAY);
    DrawCubeWires(position, size.x, size.y, size.z, DARKGRAY);
}
