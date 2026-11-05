#include "enemy.h"
#include "raymath.h"

const float AttackDistance = 1.0f;

Enemy::Enemy(float x, float z, float speed) {
    position = { x, 0.5f, z };
    this->speed = speed;
}

void Enemy::Update(float deltaTime, Vector3 targetPosition) {
    targetPosition.y = position.y;
    Vector3 direction = Vector3Subtract(targetPosition, position);
    float distance = Vector3Length(direction);

    if (distance <= AttackDistance) return;

    // Крок не повинен переносити ворога за межу, на якій він зникає.
    float step = speed * deltaTime;
    float remainingDistance = distance - AttackDistance;
    if (step > remainingDistance) {
        step = remainingDistance;
    }

    direction = Vector3Normalize(direction);
    Vector3 movement = Vector3Scale(direction, step);
    position = Vector3Add(position, movement);
}

bool Enemy::HasReachedTarget(Vector3 targetPosition) const {
    targetPosition.y = position.y;
    return Vector3Distance(position, targetPosition) <= AttackDistance + 0.0001f;
}

void Enemy::Draw() const {
    DrawCube(position, 1.0f, 1.0f, 1.0f, ORANGE);
    DrawCubeWires(position, 1.0f, 1.0f, 1.0f, MAROON);
}