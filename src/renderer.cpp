#include "renderer.h"

void Renderer::Draw(const std::vector<GameObject*>& objects, Camera3D camera, bool inEditor) {
    visibleCount = 0;
    culledCount = 0;
    frustum.Update(camera);

    BeginMode3D(camera);
    for (GameObject* object : objects) {
        if (!object->active) continue;
        if (object->type == CameraSpawn && !inEditor) continue;

        if (frustum.IsVisible(object->GetBounds())) {
            object->Draw();
            ++visibleCount;
        }
        else {
            ++culledCount;
        }
    }
    EndMode3D();
}

void Renderer::DrawStatistics() const {
    DrawText(TextFormat("Visible: %d   Culled: %d", visibleCount, culledCount),
        15, 170, 20, RAYWHITE);
}