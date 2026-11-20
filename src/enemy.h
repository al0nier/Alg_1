#pragma once
#include "game_object.h"

class Enemy : public DynamicObject {
private:
    float speed;
    static Model model;
    static BoundingBox modelBounds;
    static float modelScale;
    static Vector3 modelOffset;
public:
    Enemy(Vector3 position, float speed);
    void Update(float deltaTime, Vector3 targetPosition) override;
    void Draw() const override;
    BoundingBox GetBounds() const override;

    static bool LoadResources();
    static void UnloadResources();
};