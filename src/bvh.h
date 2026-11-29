#pragma once
#include "physics_body.h"
#include <vector>

class Bvh {
    struct Node {
        BoundingBox bounds{};
        int body = -1;
        int left = -1, right = -1;
    };
    std::vector<Node> nodes;
    int BuildRange(std::vector<int>& order, int first, int end,
        const std::vector<PhysicsBody*>& bodies);
public:
    void Build(const std::vector<PhysicsBody*>& bodies);
    void Refit(const std::vector<PhysicsBody*>& bodies);
    void Query(int node, BoundingBox box, std::vector<int>& hits) const;
    void Raycast(int node, Ray ray, const std::vector<PhysicsBody*>& bodies,
        int& nearest, float& distance) const;
};
