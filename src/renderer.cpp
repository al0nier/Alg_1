#include "renderer.h"

void Renderer::Draw(const SpatialGrid& grid, Camera3D camera, bool inEditor) {
    visibleCount = 0;
    culledCount = 0;
    frustum.Update(camera);

    BeginMode3D(camera);
    for (const auto& entry : grid.cells) {
        const GridCell& cell = entry.second;
        if (!frustum.IsVisible(cell.bounds)) {
            culledCount += (int)cell.objects.size();
            if (!inEditor) culledCount -= cell.cameraCount;
            continue;
        }
        for (GameObject* object : cell.objects) {
            if (!object->active || (object->type == CameraSpawn && !inEditor)) continue;
            if (frustum.IsVisible(object->GetBounds())) {
                object->Draw();
                ++visibleCount;
            } else ++culledCount;
        }
    }
    EndMode3D();
}

void Renderer::DrawStatistics() const {
    DrawText(TextFormat("Visible: %d   Culled: %d", visibleCount, culledCount),
        15, GetScreenHeight() - 140, 20, RAYWHITE);
}
