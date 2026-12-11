#include "game_object.h"

GameObject::~GameObject() {
}

Vector3 GameObject::Dimensions(ObjectType kind, float ballDiameter) {
    switch (kind) {
    case SmallCube:
    case CameraSpawn: return { 1, 1, 1 };
    case LargeCube:   return { 10, 1, 10 };
    case PlayerSpawn: return { 1, 2, 1 };
    case BowlingPin:  return { 0.7f, 1.8f, 0.7f };
    case BowlingBall: return { ballDiameter, ballDiameter, ballDiameter };
    case Fountain:    return { 1.4f, 0.6f, 1.4f };
    case SparkWire:   return { 1.8f, 0.32f, 0.32f };
    default:          return {};
    }
}

BoundingBox GameObject::GetBounds() const {
    BoundingBox bounds;
    bounds.min = { position.x - size.x / 2, position.y - size.y / 2, position.z - size.z / 2 };
    bounds.max = { position.x + size.x / 2, position.y + size.y / 2, position.z + size.z / 2 };
    return bounds;
}
