#include "camera_marker.h"

CameraMarker::CameraMarker(Vector3 position) {
    this->position = position;
    type = CameraSpawn;
    size = Dimensions(type);
}

void CameraMarker::Draw() const {
    DrawCube(position, size.x, size.y, size.z, SKYBLUE);
    DrawCubeWires(position, size.x, size.y, size.z, BLUE);
}