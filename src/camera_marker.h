#pragma once
#include "game_object.h"

class CameraMarker : public GameObject {
public:
    CameraMarker(Vector3 position);
    void Draw() const override;
};