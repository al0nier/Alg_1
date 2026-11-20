#pragma once
#include "frustum.h"
#include "game_object.h"
#include <vector>

class Renderer {
private:
    Frustum frustum;
    int visibleCount = 0;
    int culledCount = 0;
public:
    void Draw(const std::vector<GameObject*>& objects, Camera3D camera, bool inEditor);
    void DrawStatistics() const;
};