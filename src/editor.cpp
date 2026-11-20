#include "editor.h"
#include "static_cube.h"
#include "target.h"
#include "camera_marker.h"
#include "raymath.h"
#include <cmath>
#include <cfloat>

Editor::Editor() {
    camera.position = { 60.0f, 100.0f, 120.0f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 55.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    yaw = std::atan2(forward.z, forward.x);
    pitch = std::asin(forward.y);
}

Editor::~Editor() {
    StopMouseLook();
}

void Editor::StopMouseLook() {
    if (mouseLook) {
        EnableCursor();
        mouseLook = false;
    }
}

GameObject* Editor::PickObject(Ray ray, const GameWorld& world, RayCollision& collision) const {
    GameObject* nearest = nullptr;
    collision.distance = FLT_MAX;
    collision.hit = false;
    for (GameObject* object : world.GetObjects()) {
        if (!object->active) continue;
        RayCollision hit = GetRayCollisionBox(ray, object->GetBounds());
        if (hit.hit && hit.distance >= 0 && hit.distance < collision.distance) {
            collision = hit;
            nearest = object;
        }
    }
    return nearest;
}

bool Editor::FindPosition(Ray ray, const GameWorld& world, Vector3& position) const {
    if (selectedType == CameraSpawn) {
        position = Vector3Add(ray.position, Vector3Scale(ray.direction, placementDistance));
        position.x = std::round(position.x);
        position.y = std::round(position.y);
        position.z = std::round(position.z);
        return true;
    }

    RayCollision collision{};
    PickObject(ray, world, collision);
    if (!collision.hit) {
        if (std::fabs(ray.direction.y) < 0.0001f) return false;
        float distance = -ray.position.y / ray.direction.y;
        if (distance <= 0) return false;
        collision.point = Vector3Add(ray.position, Vector3Scale(ray.direction, distance));
        collision.normal = { 0.0f, 1.0f, 0.0f };
    }

    float offset = 
        std::fabs(collision.normal.x) * previewSize.x / 2 +
        std::fabs(collision.normal.y) * previewSize.y / 2 +
        std::fabs(collision.normal.z) * previewSize.z / 2;
    position = Vector3Add(collision.point, Vector3Scale(collision.normal, offset));

    if (selectedType == LargeCube) {
        position.x = std::round(position.x);
        position.z = std::round(position.z);
    }
    else {
        position.x = std::floor(position.x) + 0.5f;
        position.z = std::floor(position.z) + 0.5f;
    }
    position.y = std::floor(position.y) + 0.5f;
    if (selectedType == PlayerSpawn)
        position.y = std::round(collision.point.y + 1.0f);
    return true;
}

void Editor::Update(float deltaTime, GameWorld& world) {
    if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
        if (!mouseLook) {
            DisableCursor();
            mouseLook = true;
        }
        else {
            Vector2 mouse = GetMouseDelta();
            yaw += mouse.x * 0.003f;
            pitch -= mouse.y * 0.003f;
            pitch = Clamp(pitch, -89.0f * DEG2RAD, 89.0f * DEG2RAD);
        }
    }
    else {
        StopMouseLook();
    }

    Vector3 forward = {
        std::cos(pitch) * std::cos(yaw),
        std::sin(pitch),
        std::cos(pitch) * std::sin(yaw)
    };
    Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, camera.up));
    Vector3 direction{};
    if (IsKeyDown(KEY_W)) direction = Vector3Add(direction, forward);
    if (IsKeyDown(KEY_S)) direction = Vector3Subtract(direction, forward);
    if (IsKeyDown(KEY_A)) direction = Vector3Subtract(direction, right);
    if (IsKeyDown(KEY_D)) direction = Vector3Add(direction, right);
    if (IsKeyDown(KEY_Q)) direction.y -= 1.0f;
    if (IsKeyDown(KEY_E)) direction.y += 1.0f;

    Vector3 movement = Vector3Scale(Vector3Normalize(direction), 40.0f * deltaTime);
    camera.position = Vector3Add(camera.position, movement);
    camera.target = Vector3Add(camera.position, forward);

    if (IsKeyPressed(KEY_ONE)) selectedType = SmallCube;
    if (IsKeyPressed(KEY_TWO)) selectedType = LargeCube;
    if (IsKeyPressed(KEY_THREE)) selectedType = PlayerSpawn;
    if (IsKeyPressed(KEY_FOUR)) selectedType = CameraSpawn;
    previewSize = { 1.0f, 1.0f, 1.0f };
    if (selectedType == LargeCube) previewSize = { 10.0f, 1.0f, 10.0f };
    if (selectedType == PlayerSpawn) previewSize = { 1.0f, 2.0f, 1.0f };

    if (mouseLook) {
        hasPreview = false;
        return;
    }
    if (selectedType == CameraSpawn) {
        placementDistance += GetMouseWheelMove() * 2.0f;
        placementDistance = Clamp(placementDistance, 2.0f, 500.0f);
    }

    Ray ray = GetScreenToWorldRay(GetMousePosition(), camera);
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        RayCollision collision{};
        GameObject* object = PickObject(ray, world, collision);
        if (object != nullptr) world.RemoveObject(object);
    }

    hasPreview = FindPosition(ray, world, previewPosition);
    if (hasPreview && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (selectedType == SmallCube)
            world.AddObject(new StaticCube(previewPosition));
        else if (selectedType == LargeCube)
            world.AddObject(new StaticCube(previewPosition, true));
        else if (selectedType == PlayerSpawn)
            world.AddObject(new Target(previewPosition));
        else if (selectedType == CameraSpawn)
            world.AddObject(new CameraMarker(previewPosition));
    }
}

Camera3D Editor::GetCamera() const {
    return camera;
}

void Editor::DrawPreview() const {
    if (!hasPreview) return;
    BeginMode3D(camera);
    DrawCubeWires(previewPosition, previewSize.x, previewSize.y,
        previewSize.z, YELLOW);
    EndMode3D();
}

void Editor::DrawHelp() const {
    const char* names[] = { "Cube 1x1x1", "Slab 10x10x1", "Player spawn", "Camera spawn" };
    DrawText(TextFormat("EDITOR | Selected %d: %s | Simulation paused", selectedType, names[selectedType - 1]),
        15, GetScreenHeight() - 105, 18, YELLOW);
    if (selectedType == CameraSpawn) {
        DrawText(TextFormat("Wheel: camera placement distance %.0f | Position: %.0f %.0f %.0f",
            placementDistance, previewPosition.x, previewPosition.y, previewPosition.z),
            15, GetScreenHeight() - 80, 18, YELLOW);
    }
    DrawText("1-4: select | LMB: add | RMB: delete | Hold MMB: look | WASD: fly | Q/E: height",
        15, GetScreenHeight() - 55, 18, RAYWHITE);
}