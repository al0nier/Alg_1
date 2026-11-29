#include "physics_body.h"
#include "raymath.h"

PhysicsBody::PhysicsBody(ObjectType kind, Vector3 center, float ballDiameter) {
    type = kind;
    position = center;
    size = Dimensions(kind, ballDiameter);
    shape = kind == BowlingBall ? Shape::Sphere : Shape::Box;
}

void PhysicsBody::AddForce(Vector3 appliedForce) {
    force = Vector3Add(force, appliedForce);
}

void PhysicsBody::AddImpulse(Vector3 impulse) {
    velocity = Vector3Add(velocity, Vector3Scale(impulse, inverseMass));
}

void PhysicsBody::Draw() const {
    if (shape == Shape::Sphere) {
        DrawSphere(position, size.x / 2, MAROON);
        DrawSphereWires(position, size.x / 2, 8, 12, RED);
    } else {
        Color color = GRAY;
        if (type == BowlingLane) color = BROWN;
        if (type == BowlingPin) color = RAYWHITE;
        DrawCubeV(position, size, color);
        DrawCubeWiresV(position, size, DARKBROWN);
    }
}
