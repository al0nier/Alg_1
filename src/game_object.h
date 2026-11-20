#pragma once
#include "raylib.h"

enum ObjectType {
    SmallCube = 1,
    LargeCube = 2,
    PlayerSpawn = 3,
    CameraSpawn = 4,
    EnemyObject = 5
};

class GameObject {
public:
    Vector3 position{};
    Vector3 size{};
    ObjectType type = SmallCube;
    bool active = true;

    virtual ~GameObject();
    virtual void Draw() const = 0;
    virtual BoundingBox GetBounds() const;
};

class DynamicObject : public GameObject {
public:
    virtual void Update(float deltaTime, Vector3 targetPosition) = 0;
};