#include "frustum.h"
#include "raymath.h"
#include "rlgl.h"
#include <cmath>

void Frustum::SetPlane(int index, Vector3 normal, Vector3 point) {
    planes[index].normal = Vector3Normalize(normal);
    planes[index].distance = -Vector3DotProduct(planes[index].normal, point);
}

void Frustum::Update(Camera3D camera) {
    float aspect = static_cast<float>(GetScreenWidth()) / GetScreenHeight();
    float vertical = std::tan(camera.fovy * DEG2RAD / 2);
    float horizontal = vertical * aspect;

    Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, camera.up));
    Vector3 up = Vector3Normalize(Vector3CrossProduct(right, forward));

    float nearDistance = static_cast<float>(rlGetCullDistanceNear());
    float farDistance = static_cast<float>(rlGetCullDistanceFar());
    SetPlane(0, forward, Vector3Add(camera.position, Vector3Scale(forward, nearDistance)));
    SetPlane(1, Vector3Negate(forward), Vector3Add(camera.position, Vector3Scale(forward, farDistance)));
    SetPlane(2, Vector3Add(right, Vector3Scale(forward, horizontal)), camera.position);
    SetPlane(3, Vector3Add(Vector3Negate(right), Vector3Scale(forward, horizontal)), camera.position);
    SetPlane(4, Vector3Add(up, Vector3Scale(forward, vertical)), camera.position);
    SetPlane(5, Vector3Add(Vector3Negate(up), Vector3Scale(forward, vertical)), camera.position);
}

bool Frustum::IsVisible(BoundingBox bounds) const {
    Vector3 center = Vector3Scale(Vector3Add(bounds.min, bounds.max), 0.5f);
    Vector3 halfSize = Vector3Scale(Vector3Subtract(bounds.max, bounds.min), 0.5f);

    for (const Plane& plane : planes) {
        float distance = Vector3DotProduct(plane.normal, center) + plane.distance;
        float radius = std::fabs(plane.normal.x) * halfSize.x +
            std::fabs(plane.normal.y) * halfSize.y +
            std::fabs(plane.normal.z) * halfSize.z;

        if (distance + radius < -0.0f)
            return false;
    }
    return true;
}