#pragma once
#include "game_object.h"
#include <map>
#include <vector>

struct GridCell {
    std::vector<GameObject*> objects;
    BoundingBox bounds{};
    int cameraCount = 0;
};

class SpatialGrid {
    using Key = std::pair<int, int>;
    static Key CellAt(Vector3 position);
public:
    std::map<Key, GridCell> cells;
    void Add(GameObject* object);
    void Remove(GameObject* object, Vector3 oldPosition);
    void Move(GameObject* object, Vector3 oldPosition);
};
