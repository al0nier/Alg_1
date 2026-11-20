#include "player_camera.h"
#include "raymath.h"
#include <cmath>

PlayerCamera::PlayerCamera() {
    camera.position = { 0.0f, 115.0f, 115.0f };
    camera.target = { 0.0f, 1.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 55.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void PlayerCamera::SetPosition(Vector3 position) {
    camera.position = position;
}

void PlayerCamera::Update(float deltaTime, Vector3 targetPosition, bool allowMovement) {
    Vector3 direction{};
    if (allowMovement) {
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) direction.z -= 1.0f;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) direction.z += 1.0f;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) direction.x -= 1.0f;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) direction.x += 1.0f;
    }
    Vector3 movement = Vector3Scale(Vector3Normalize(direction), 40.0f * deltaTime);
    camera.position = Vector3Add(camera.position, movement);
    camera.target = targetPosition;

    if (Vector3Distance(camera.position, camera.target) < 0.01f)
        camera.position.z += 0.1f;
    camera.up = { 0.0f, 1.0f, 0.0f };
    if (std::fabs(camera.position.x - camera.target.x) < 0.001f &&
        std::fabs(camera.position.z - camera.target.z) < 0.001f)
        camera.up = { 0.0f, 0.0f, -1.0f };
}

Camera3D PlayerCamera::GetCamera() const {
    return camera;
}