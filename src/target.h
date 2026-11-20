#pragma once
#include "game_object.h"

class Target : public GameObject {
public:
    Target(Vector3 position);
    void Draw() const override;
};