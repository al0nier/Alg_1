#include "spatial_grid.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>

SpatialGrid::Key SpatialGrid::CellAt(Vector3 p) {
    return { (int)std::floor(p.x / 10), (int)std::floor(p.z / 10) };
}

static void Expand(BoundingBox& box, BoundingBox other) {
    box.min = Vector3Min(box.min, other.min);
    box.max = Vector3Max(box.max, other.max);
}

void SpatialGrid::Add(GameObject* object) {
    GridCell& cell = cells[CellAt(object->position)];
    if (cell.objects.empty()) cell.bounds = object->GetBounds();
    else Expand(cell.bounds, object->GetBounds());
    cell.objects.push_back(object);
    if (object->type == CameraSpawn) ++cell.cameraCount;
}

void SpatialGrid::Remove(GameObject* object, Vector3 oldPosition) {
    auto it = cells.find(CellAt(oldPosition));

    if (it == cells.end())
        return;

    GridCell& cell = it->second;
    auto entry = std::find(cell.objects.begin(), cell.objects.end(), object);

    if (entry == cell.objects.end()) 
        return;

    cell.objects.erase(entry);
    if (object->type == CameraSpawn) --cell.cameraCount;
    if (cell.objects.empty()) cells.erase(it);
}

void SpatialGrid::Move(GameObject* object, Vector3 oldPosition) {
    if (CellAt(oldPosition) == CellAt(object->position)) {
        Expand(cells[CellAt(oldPosition)].bounds, object->GetBounds());
    } else {
        Remove(object, oldPosition);
        Add(object);
    }
}
