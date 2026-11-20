#pragma once
#include "raylib.h"

struct Plane {
    Vector3 normal;
    float distance;
};

class Frustum {
private:
    Plane planes[6]{};
    void SetPlane(int index, Vector3 normal, Vector3 point);
public:
    void Update(Camera3D camera);
    bool IsVisible(BoundingBox bounds) const;
};