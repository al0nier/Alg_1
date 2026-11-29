#pragma once
#include "physics_body.h"

struct Contact {
    Vector3 normal{};
    float depth = 0;
    float bounceSpeed = 0;
    float impulse = 0;
};

bool FindContact(const PhysicsBody& a, const PhysicsBody& b, Contact& contact);
