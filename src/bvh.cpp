#include "bvh.h"
#include "raymath.h"
#include <algorithm>
#include <numeric>

static BoundingBox Union(BoundingBox a, BoundingBox b) {
    return { Vector3Min(a.min, b.min), Vector3Max(a.max, b.max) };
}

static float Coordinate(const Vector3& position, const Vector3& span) {
    if (span.x >= span.y && span.x >= span.z) return position.x;
    if (span.y >= span.z) return position.y;
    return position.z;
}

struct CompareCenters {
    const std::vector<PhysicsBody*>& bodies;
    Vector3 span;

    bool operator()(int a, int b) const {
        return Coordinate(bodies[a]->position, span) < Coordinate(bodies[b]->position, span);
    }
};

int Bvh::BuildRange(std::vector<int>& order, int first, int end,
    const std::vector<PhysicsBody*>& bodies) {
    int index = (int)nodes.size();
    nodes.push_back({});
    BoundingBox bounds = bodies[order[first]]->GetBounds();
    for (int i = first + 1; i < end; ++i)
        bounds = Union(bounds, bodies[order[i]]->GetBounds());
    nodes[index].bounds = bounds;
    if (end - first == 1) {
        nodes[index].body = order[first];
        return index;
    }
    Vector3 span = Vector3Subtract(bounds.max, bounds.min);
    int middle = (first + end) / 2;
    std::sort(order.begin() + first, order.begin() + end, CompareCenters{ bodies, span });
    nodes[index].left = BuildRange(order, first, middle, bodies);
    nodes[index].right = BuildRange(order, middle, end, bodies);
    return index;
}

void Bvh::Build(const std::vector<PhysicsBody*>& bodies) {
    nodes.clear();
    std::vector<int> order(bodies.size());
    std::iota(order.begin(), order.end(), 0);
    if (!order.empty()) BuildRange(order, 0, (int)order.size(), bodies);
}

void Bvh::Refit(const std::vector<PhysicsBody*>& bodies) {
    for (int i = (int)nodes.size() - 1; i >= 0; --i) {
        Node& n = nodes[i];
        if (n.body >= 0) n.bounds = bodies[n.body]->GetBounds();
        else n.bounds = Union(nodes[n.left].bounds, nodes[n.right].bounds);
    }
}

void Bvh::Query(int index, BoundingBox box, std::vector<int>& hits) const {
    if (nodes.empty()) 
        return;
    const Node& n = nodes[index];
    if (!CheckCollisionBoxes(box, n.bounds)) 
        return;
    if (n.body >= 0) hits.push_back(n.body);
    else {
        Query(n.left, box, hits);
        Query(n.right, box, hits);
    }
}

void Bvh::Raycast(int index, Ray ray, const std::vector<PhysicsBody*>& bodies,
    int& nearest, float& distance) const {
    if (nodes.empty()) 
        return;
    const Node& n = nodes[index];
    RayCollision hit = GetRayCollisionBox(ray, n.bounds);
    if (!hit.hit) 
        return;
    if (n.body >= 0) {
        PhysicsBody* b = bodies[n.body];
        if (!b->active) 
            return;
        if (b->shape == Shape::Sphere)
            hit = GetRayCollisionSphere(ray, b->position, b->size.x / 2);
        if (hit.hit && hit.distance >= 0 && hit.distance < distance) {
            distance = hit.distance;
            nearest = n.body;
        }
    } else {
        Raycast(n.left, ray, bodies, nearest, distance);
        Raycast(n.right, ray, bodies, nearest, distance);
    }
}
