#pragma once
#include "game_world.h"

class Editor {
private:
    Camera3D camera{};
    float yaw = 0.0f;
    float pitch = 0.0f;
    bool mouseLook = false;
    float placementDistance = 20.0f;
    struct Tool {
        ObjectType type;
        const char* label;
    };
    static const Tool tools[6];
    int selected = 0;
    Vector3 previewPosition{};
    Vector3 previewSize{ 1.0f, 1.0f, 1.0f };
    bool hasPreview = false;

    GameObject* PickObject(Ray ray, const GameWorld& world, RayCollision& collision) const;
    bool FindPosition(Ray ray, const GameWorld& world, Vector3& position) const;
public:
    void Open(Camera3D sceneCamera);
    ~Editor();
    void Update(float deltaTime, GameWorld& world, float ballDiameter = 1);
    void StopMouseLook();
    Camera3D GetCamera() const;
    void DrawPreview() const;
    void DrawHelp() const;
};
