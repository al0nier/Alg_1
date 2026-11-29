#pragma once
#include "frustum.h"
#include "spatial_grid.h"
#include <vector>

class Renderer {
private:
    Frustum frustum;
    int visibleCount = 0;
    int culledCount = 0;
public:
    void Draw(const SpatialGrid& grid, Camera3D camera, bool inEditor);
    void DrawStatistics() const;
};
