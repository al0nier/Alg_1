#pragma once
#include "physics_body.h"

class StaticCube : public PhysicsBody {
public:
    StaticCube(ObjectType kind, Vector3 position);
    void Draw() const override;
};
