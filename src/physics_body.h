#pragma once
#include "game_object.h"

enum class Shape { Sphere, Box };

class PhysicsBody : public GameObject {
public:
    Shape shape;
    float inverseMass = 0;
    float restitution = 0;
    Vector3 velocity{};
    Vector3 force{};

    PhysicsBody(ObjectType kind, Vector3 center, float ballDiameter = 1);
    void AddForce(Vector3 appliedForce);
    void AddImpulse(Vector3 impulse);
    void Draw() const override;
};
