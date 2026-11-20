#include "game_object.h"

GameObject::~GameObject() {
}

BoundingBox GameObject::GetBounds() const {
    BoundingBox bounds;
    bounds.min = { position.x - size.x / 2, position.y - size.y / 2, position.z - size.z / 2 };
    bounds.max = { position.x + size.x / 2, position.y + size.y / 2, position.z + size.z / 2 };
    return bounds;
}