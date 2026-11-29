#include "contact.h"
#include "raymath.h"
#include <cmath>

static void NearestFace(Vector3 delta, Vector3 overlap, Contact& c) {
    if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
        c.normal = { delta.x < 0 ? -1.f : 1.f, 0, 0 };
        c.depth = overlap.x;
    } else if (overlap.y <= overlap.z) {
        c.normal = { 0, delta.y < 0 ? -1.f : 1.f, 0 };
        c.depth = overlap.y;
    } else {
        c.normal = { 0, 0, delta.z < 0 ? -1.f : 1.f };
        c.depth = overlap.z;
    }
}

static bool SphereBox(const PhysicsBody& sphere, const PhysicsBody& box, Contact& c) {
    BoundingBox bounds = box.GetBounds();
    Vector3 closest = Vector3Clamp(sphere.position, bounds.min, bounds.max);
    Vector3 delta = Vector3Subtract(closest, sphere.position);
    float distance = Vector3Length(delta);
    float radius = sphere.size.x / 2;
    if (distance > radius) 
        return false;
    if (distance > 0) {
        c.normal = Vector3Scale(delta, 1 / distance);
        c.depth = radius - distance;
    } else {
        delta = Vector3Subtract(box.position, sphere.position);
        NearestFace(delta, { box.size.x / 2 - std::fabs(delta.x),
            box.size.y / 2 - std::fabs(delta.y), box.size.z / 2 - std::fabs(delta.z) }, c);
        c.depth += radius;
    }
    return true;
}

bool FindContact(const PhysicsBody& a, const PhysicsBody& b, Contact& c) {
    Vector3 delta = Vector3Subtract(b.position, a.position);
    if (a.shape == Shape::Box && b.shape == Shape::Box) {
        Vector3 half = Vector3Scale(Vector3Add(a.size, b.size), 0.5f);
        Vector3 overlap = { half.x - std::fabs(delta.x), half.y - std::fabs(delta.y),
            half.z - std::fabs(delta.z) };
        if (overlap.x < 0 || overlap.y < 0 || overlap.z < 0) return false;
        NearestFace(delta, overlap, c);
        return true;
    }
    if (a.shape == Shape::Sphere && b.shape == Shape::Sphere) {
        float distance = Vector3Length(delta);
        c.depth = (a.size.x + b.size.x) / 2 - distance;
        if (c.depth < 0) return false;
        c.normal = distance > 0 ? Vector3Scale(delta, 1 / distance) : Vector3{ 1, 0, 0 };
        return true;
    }
    if (a.shape == Shape::Sphere) return SphereBox(a, b, c);
    if (!SphereBox(b, a, c)) return false;
    c.normal = Vector3Negate(c.normal);
    return true;
}
