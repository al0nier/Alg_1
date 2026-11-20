#pragma once
#include "game_object.h"

class StaticCube : public GameObject {
public:
    StaticCube(Vector3 position, bool large = false);
    void Draw() const override;
};