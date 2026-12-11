#include "editor.h"
#include "raymath.h"
#include <cmath>
#include <cfloat>
#include <iterator>

const Editor::Tool Editor::tools[] = {
    { SmallCube, "Cube" }, { LargeCube, "Slab" },
    { PlayerSpawn, "Player spawn" }, { CameraSpawn, "Camera spawn" },
    { BowlingPin, "Pin" }, { BowlingBall, "Ball" },
    { Fountain, "Fountain" }, { SparkWire, "Spark wire" }
};

void Editor::Open(Camera3D sceneCamera) {
    camera = sceneCamera;
    camera.up = { 0, 1, 0 };
    hasPreview = false;

    Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    yaw = std::atan2(forward.z, forward.x);
    pitch = Clamp(std::asin(Clamp(forward.y, -1, 1)), -89 * DEG2RAD, 89 * DEG2RAD);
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
        BoundingBox bounds = object->GetBounds();
        // Opening the editor at the camera marker puts the ray inside that marker.
        if (object->type == CameraSpawn && CheckCollisionBoxes(bounds, { ray.position, ray.position }))
            continue;
        RayCollision hit = GetRayCollisionBox(ray, bounds);
        if (object->type == BowlingBall)
            hit = GetRayCollisionSphere(ray, object->position, object->size.x / 2);
        if (hit.hit && hit.distance >= 0 && hit.distance < collision.distance) {
            collision = hit;
            nearest = object;
        }
    }
    return nearest;
}

bool Editor::FindPosition(Ray ray, const GameWorld& world, Vector3& position) const {
    ObjectType selectedType = tools[selected].type;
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

    if (selectedType == BowlingBall || selectedType == BowlingPin ||
        selectedType == Fountain || selectedType == SparkWire) return true;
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

void Editor::Update(float deltaTime, GameWorld& world, float ballDiameter) {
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

    for (int i = 0; i < (int)std::size(tools); ++i) {
        if (IsKeyPressed(KEY_ONE + i)) selected = i;
    }
    ObjectType selectedType = tools[selected].type;
    previewSize = GameObject::Dimensions(selectedType, ballDiameter);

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
        if (object) world.RemoveObject(object);
    }

    hasPreview = FindPosition(ray, world, previewPosition);
    if (hasPreview && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        world.PlaceObject(selectedType, previewPosition, ballDiameter);
    }
}

Camera3D Editor::GetCamera() const {
    return camera;
}

void Editor::DrawPreview() const {
    if (!hasPreview) return;
    BeginMode3D(camera);
    if (tools[selected].type == BowlingBall)
        DrawSphereWires(previewPosition, previewSize.x / 2, 8, 12, YELLOW);
    else DrawCubeWiresV(previewPosition, previewSize, YELLOW);
    EndMode3D();
}

void Editor::DrawHelp() const {
    DrawText(TextFormat("EDITOR | %s | Paused | 1 Cube  2 Slab  3 Player  4 Camera  5 Pin  6 Ball  7 Fountain  8 Spark wire",
        tools[selected].label),
        15, GetScreenHeight() - 105, 18, YELLOW);
    if (tools[selected].type == CameraSpawn) {
        DrawText(TextFormat("Wheel: camera placement distance %.0f | Position: %.0f %.0f %.0f",
            placementDistance, previewPosition.x, previewPosition.y, previewPosition.z),
            15, GetScreenHeight() - 80, 18, YELLOW);
    }
    DrawText("LMB: place | RMB: delete | Hold MMB: look | WASD: fly | Q/E: height",
        15, GetScreenHeight() - 55, 18, RAYWHITE);
}
