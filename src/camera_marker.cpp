#include "camera_marker.h"

CameraMarker::CameraMarker(Vector3 position) {
    this->position = position;
    size = { 1.0f, 1.0f, 1.0f };
    type = CameraSpawn;
}

void CameraMarker::Draw() const {
    DrawCube(position, 1.0f, 1.0f, 1.0f, SKYBLUE);
    DrawCubeWires(position, 1.0f, 1.0f, 1.0f, BLUE);
}