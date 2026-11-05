#include "player_camera.h"
#include "raymath.h"

PlayerCamera::PlayerCamera() {
    Reset();
}

void PlayerCamera::Reset() {
    // Кут до підлоги 45 градусів; у стартовому вікні видно всю платформу.
    camera.position = { 0.0f, 115.0f, 115.0f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 55.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void PlayerCamera::Update(float deltaTime) {
    Vector3 direction{};
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) direction.z -= 1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) direction.z += 1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) direction.x -= 1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) direction.x += 1.0f;
    const Vector3 movement = Vector3Scale(Vector3Normalize(direction), 40.0f * deltaTime);
    camera.position = Vector3Add(camera.position, movement);
    camera.target = Vector3Add(camera.target, movement);
}

Camera3D PlayerCamera::GetCamera() const {
    return camera;
}
